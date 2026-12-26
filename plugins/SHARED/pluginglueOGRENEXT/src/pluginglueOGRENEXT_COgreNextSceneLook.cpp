/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include "OgreBitwise.h"
#include "OgreCamera.h"
#include "OgreDepthBuffer.h"
#include "OgreGpuProgramParams.h"
#include "OgreHlmsManager.h"
#include "OgreLight.h"
#include "OgrePass.h"
#include "OgrePixelFormatGpuUtils.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreTechnique.h"
#include "OgreTextureBox.h"
#include "OgreTextureGpuManager.h"
#include "OgreTextureUnitState.h"
#include "Compositor/OgreCompositorManager2.h"
#include "Compositor/OgreCompositorNodeDef.h"
#include "Compositor/OgreCompositorShadowNode.h"
#include "Compositor/OgreCompositorWorkspace.h"
#include "Compositor/OgreCompositorWorkspaceDef.h"
#include "Compositor/Pass/OgreCompositorPass.h"
#include "Compositor/Pass/PassClear/OgreCompositorPassClearDef.h"
#include "Compositor/Pass/PassScene/OgreCompositorPassScene.h"
#include "Compositor/Pass/PassScene/OgreCompositorPassSceneDef.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_MATERIAL_CEXPOSUREMATH_H
#include "gucefMATERIAL_CExposureMath.h"
#define GUCEF_MATERIAL_CEXPOSUREMATH_H
#endif /* GUCEF_MATERIAL_CEXPOSUREMATH_H ? */

#ifndef GUCEF_MATERIAL_CATMOSPHEREMODEL_H
#include "gucefMATERIAL_CAtmosphereModel.h"
#define GUCEF_MATERIAL_CATMOSPHEREMODEL_H
#endif /* GUCEF_MATERIAL_CATMOSPHEREMODEL_H ? */

#include "pluginglueOGRENEXT_COgreNextGraphPassData.h"
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#include "pluginglueOGRENEXT_COgreNextHlmsUnlit.h"
#include "pluginglueOGRENEXT_COgreNextQuadPass.h"
#include "pluginglueOGRENEXT_COgreNextSceneLook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const TargetName = "LookTarget";
const char* const HistoryName = "LookExposureHistory";
const char* const FinishedName = "LookFinished";

const char* const FinishTextureNames[] = { "pictureTex", "sceneDepthTex", "outlineDepthTex" };

const UInt32 UnexposedPassIdentifier = 0x47554345;
const UInt32 DepthPassIdentifier = 0x47554346;
const UInt32 OpaquePassIdentifier = 0x47554347;
const UInt32 SubsurfacePassIdentifier = 0x47554348;
const UInt32 AfterOpaquePassIdentifier = 0x47554349;
const UInt32 SurfacePassIdentifier = 0x4755434A;

const UInt32 NoChangeCount = 0xFFFFFFFF;

// the depth, its three quads, the picture, the light below the surfaces with its blur, the fog, the copies, the second part, the lens and the two passes of the outline
const UInt32 MaxSceneTargetPasses = 26;

/*-------------------------------------------------------------------------*/

/** The EV100 whose exposure scale is 1 */
Float32
GetUnitScaleEv100( void )
{GUCEF_TRACE;

    return -log2f( 1.2f );
}

/*-------------------------------------------------------------------------*/

COgreNextHlmsPbs*
FindHlmsPbs( void )
{GUCEF_TRACE;

    return dynamic_cast< COgreNextHlmsPbs* >( Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_PBS ) );
}

/*-------------------------------------------------------------------------*/

/** The ambient light of the scene manager that a white surface shows as 1: the PBS divides an ambient light of one colour by pi, that of a hemisphere not */
Float32
GetAmbientFactor( void )
{GUCEF_TRACE;

    Ogre::HlmsPbs* hlms = static_cast< Ogre::HlmsPbs* >( Ogre::Root::getSingleton().getHlmsManager()->getHlms( Ogre::HLMS_PBS ) );
    const Ogre::HlmsPbs::AmbientLightMode mode = GUCEF_NULL != hlms ? hlms->getAmbientLightMode() : Ogre::HlmsPbs::AmbientFixed;
    return Ogre::HlmsPbs::AmbientHemisphereNormal == mode || Ogre::HlmsPbs::AmbientHemisphereInverted == mode ? 1.0f : Ogre::Math::PI;
}

/*-------------------------------------------------------------------------*/

/** The first light at a node or below it, NULL without one */
Ogre::Light*
FindLight( Ogre::SceneNode& node )
{GUCEF_TRACE;

    for ( size_t i=0; i<node.numAttachedObjects(); ++i )
    {
        Ogre::Light* light = dynamic_cast< Ogre::Light* >( node.getAttachedObject( i ) );
        if ( GUCEF_NULL != light )
            return light;
    }
    for ( size_t i=0; i<node.numChildren(); ++i )
    {
        Ogre::Light* light = FindLight( *static_cast< Ogre::SceneNode* >( node.getChild( i ) ) );
        if ( GUCEF_NULL != light )
            return light;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
LogWhatIsNotDrawn( const MATERIAL::CSceneLookDefinition& definition )
{GUCEF_TRACE;

    CORE::CString parts;
    if ( MATERIAL::CSceneLookDefinition::FOGMODE_NONE != definition.fog.mode && GUCEF_NULL == FindHlmsPbs() )
        parts += " fog";
    if ( !definition.sky.kind.IsNULLOrEmpty() && MATERIAL::CSkyConstants::KIND_NONE == MATERIAL::CSkyConstants::GetKind( definition.sky ) )
        parts += " sky:" + definition.sky.kind;
    if ( GUCEF_NULL == FindHlmsPbs() && ( definition.screenSpace.IsAmbientOcclusionOn() || definition.screenSpace.IsReflectionOn() ) )
        parts += " screenSpace";
    if ( !parts.IsNULLOrEmpty() )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the look is drawn without these parts of its definition:" << parts );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextSceneLook::COgreNextSceneLook( void )
    : Ogre::CompositorWorkspaceListener()
    , m_sceneManager( GUCEF_NULL )
    , m_target( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_workspace( GUCEF_NULL )
    , m_name()
    , m_resourceGroup()
    , m_shadowNode()
    , m_disabledShadowNode( GUCEF_NULL )
    , m_background( 0.0f, 0.0f, 0.0f, 1.0f )
    , m_unexposedQueue( 254 )
    , m_definition()
    , m_volumeNodes()
    , m_settings()
    , m_bakedSettings()
    , m_isGradingBaked( false )
    , m_sourceLutTexture()
    , m_gradingLut()
    , m_gradingImage()
    , m_gradingTexture( GUCEF_NULL )
    , m_material()
    , m_bloom()
    , m_meter()
    , m_fog()
    , m_atmosphere()
    , m_sky()
    , m_skyLightSource()
    , m_skyLight()
    , m_cloudShadow()
    , m_aerialPerspective()
    , m_screenSpace()
    , m_volumetricFog()
    , m_subsurface()
    , m_outline()
    , m_screenWarp()
    , m_antialiasingStrength( 1.0f )
    , m_indirectLight()
    , m_failedIndirectLight( COgreNextIndirectLight::KIND_NONE )
    , m_hasBakedLight( false )
    , m_materialChangeCount( NoChangeCount )
    , m_hasSceneReaders( false )
    , m_hasSurfaceReaders( false )
    , m_skySeconds( 0.0f )
    , m_isSkyLightWithClouds( true )
    , m_sun( GUCEF_NULL )
    , m_sunDirection( Ogre::Vector3::UNIT_Y )
    , m_hasExposureOverride( false )
    , m_exposureOverride( 0.0f )
    , m_ev100( GetUnitScaleEv100() )
    , m_exposureScale( 1.0f )
    , m_undrawnSeconds( 0.0f )
    , m_builtParts( 0 )
    , m_buildCount( 0 )
    , m_isAmbientSet( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<FEATURE_COUNT; ++i )
        m_features[ i ] = true;
}

/*-------------------------------------------------------------------------*/

COgreNextSceneLook::~COgreNextSceneLook()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::SetShadowNode( const CORE::CString& name )
{GUCEF_TRACE;

    m_shadowNode = name;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::SetBackground( const Ogre::ColourValue& colour )
{GUCEF_TRACE;

    m_background = colour;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::SetUnexposedQueue( UInt8 queue )
{GUCEF_TRACE;

    m_unexposedQueue = queue;
}

/*-------------------------------------------------------------------------*/

UInt8
COgreNextSceneLook::GetUnexposedQueue( void ) const
{GUCEF_TRACE;

    return m_unexposedQueue;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::SetBakedLight( bool hasBakedLight )
{GUCEF_TRACE;

    m_hasBakedLight = hasBakedLight;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::InvalidateIndirectLight( void )
{GUCEF_TRACE;

    m_indirectLight.Invalidate();
}

/*-------------------------------------------------------------------------*/

COgreNextIndirectLight&
COgreNextSceneLook::GetIndirectLight( void )
{GUCEF_TRACE;

    return m_indirectLight;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::SetAntialiasingStrength( Float32 strength )
{GUCEF_TRACE;

    m_antialiasingStrength = MATH::Clamp( strength, 0.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextSceneLook::GetAntialiasingStrength( void ) const
{GUCEF_TRACE;

    return m_antialiasingStrength;
}

/*-------------------------------------------------------------------------*/

COgreNextOutline&
COgreNextSceneLook::GetOutline( void )
{GUCEF_TRACE;

    return m_outline;
}

/*-------------------------------------------------------------------------*/

COgreNextScreenWarp&
COgreNextSceneLook::GetScreenWarp( void )
{GUCEF_TRACE;

    return m_screenWarp;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::Create( Ogre::SceneManager* sceneManager, Ogre::TextureGpu* target, Ogre::Camera* camera, const MATERIAL::CSceneLookDefinition& definition,
                            const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( GUCEF_NULL == sceneManager || GUCEF_NULL == target || GUCEF_NULL == camera )
    {
        problem = "there is no scene manager, target or camera";
        return false;
    }
    if ( !definition.Validate( problem ) )
        return false;

    static UInt32 counter = 0;
    m_name = "GucefSceneLook" + CORE::ToString( ++counter );
    m_sceneManager = sceneManager;
    m_target = target;
    m_camera = camera;
    m_definition = definition;
    m_resourceGroup = resourceGroup;
    LogWhatIsNotDrawn( definition );
    try
    {
        for ( size_t i=0; i<m_definition.volumes.size(); ++i )
        {
            const Ogre::SceneManager::SceneNodeList nodes = sceneManager->findSceneNodes( m_definition.volumes[ i ].node.STL_String() );
            m_volumeNodes.push_back( nodes.empty() ? GUCEF_NULL : nodes.front() );
            if ( nodes.empty() )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the scene has no node " << m_definition.volumes[ i ].node << " for a volume of the look" );
        }

        m_material = COgreNextQuadPass::MakeMaterial( m_name + "/Tonemap", "GucefTonemap", 4, problem );
        const UInt32 size = MATERIAL::CColourGradingLut::LutSize;
        m_gradingImage.createEmptyImage( size, size, size, Ogre::TextureTypes::Type3D, Ogre::PFG_RGBA16_FLOAT );
        m_gradingTexture = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->createTexture( ( m_name + "/Grading" ).STL_String(), Ogre::GpuPageOutStrategy::Discard,
                                                                                                                Ogre::TextureFlags::ManualTexture, Ogre::TextureTypes::Type3D );
        m_gradingTexture->setResolution( size, size, size );
        m_gradingTexture->setPixelFormat( Ogre::PFG_RGBA16_FLOAT );
        m_gradingTexture->_transitionTo( Ogre::GpuResidency::Resident, GUCEF_NULL );
        m_gradingTexture->_setNextResidencyStatus( Ogre::GpuResidency::Resident );

        if ( !m_definition.sunNode.IsNULLOrEmpty() )
        {
            const Ogre::SceneManager::SceneNodeList nodes = sceneManager->findSceneNodes( m_definition.sunNode.STL_String() );
            m_sun = nodes.empty() ? GUCEF_NULL : FindLight( *nodes.front() );
            if ( GUCEF_NULL == m_sun )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the sun node " << m_definition.sunNode << " has no light" );
            }
            else
            {
                m_sunColours[ 0 ] = m_sun->getDiffuseColour();
                m_sunColours[ 1 ] = m_sun->getSpecularColour();
            }
        }
        CreateSky();
        COgreNextHlmsPbs* hlms = FindHlmsPbs();
        if ( GUCEF_NULL != hlms )
        {
            SetFeaturesActive( false );
            hlms->GetListener().AddFeature( m_fog );
            hlms->GetListener().AddFeature( m_skyLight );
            hlms->GetListener().AddFeature( m_cloudShadow );
            hlms->GetListener().AddFeature( m_aerialPerspective );
            hlms->GetListener().AddFeature( m_volumetricFog );
            hlms->GetListener().AddFeature( m_screenSpace );
            hlms->GetListener().AddFeature( m_subsurface );
            hlms->GetListener().AddFeature( m_indirectLight );
            COgreNextHlmsUnlit* unlit = COgreNextHlmsUnlit::Get( Ogre::Root::getSingleton().getHlmsManager() );
            if ( GUCEF_NULL != unlit )
            {
                unlit->GetListener().AddFeature( m_fog );
                unlit->GetListener().AddFeature( m_cloudShadow );
                unlit->GetListener().AddFeature( m_aerialPerspective );
                unlit->GetListener().AddFeature( m_volumetricFog );
            }
        }

        BlendVolumes();
        if ( m_material && UpdateGradingTable( problem ) )
        {
            m_material->getTechnique( 0 )->getPass( 0 )->getTextureUnitState( 3 )->setTexture( m_gradingTexture );
            if ( Build( problem ) )
            {
                Update( 0.0f );
                return true;
            }
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = e.getFullDescription();
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::Destroy( void )
{GUCEF_TRACE;

    if ( !IsCreated() )
        return;
    RemoveWorkspace();
    COgreNextHlmsPbs* hlms = FindHlmsPbs();
    if ( GUCEF_NULL != hlms )
    {
        hlms->GetListener().RemoveFeature( m_fog );
        hlms->GetListener().RemoveFeature( m_skyLight );
        hlms->GetListener().RemoveFeature( m_cloudShadow );
        hlms->GetListener().RemoveFeature( m_aerialPerspective );
        hlms->GetListener().RemoveFeature( m_volumetricFog );
        hlms->GetListener().RemoveFeature( m_screenSpace );
        hlms->GetListener().RemoveFeature( m_subsurface );
        hlms->GetListener().RemoveFeature( m_indirectLight );
        COgreNextHlmsUnlit* unlit = COgreNextHlmsUnlit::Get( Ogre::Root::getSingleton().getHlmsManager() );
        if ( GUCEF_NULL != unlit )
        {
            unlit->GetListener().RemoveFeature( m_fog );
            unlit->GetListener().RemoveFeature( m_cloudShadow );
            unlit->GetListener().RemoveFeature( m_aerialPerspective );
            unlit->GetListener().RemoveFeature( m_volumetricFog );
        }
    }
    m_indirectLight.Destroy();
    m_failedIndirectLight = COgreNextIndirectLight::KIND_NONE;
    DestroySky();
    m_sun = GUCEF_NULL;
    m_bloom.Release();
    m_meter.Release();
    m_screenSpace.Release();
    m_volumetricFog.Release();
    m_subsurface.Release();
    m_outline.Reset();
    for ( UInt32 i=0; i<2; ++i )
    {
        if ( m_finishMaterials[ i ] )
            COgreNextQuadPass::RemoveMaterial( GetFinishMaterialName( 1 == i ) );
        m_finishMaterials[ i ].reset();
    }
    m_materialChangeCount = NoChangeCount;
    m_hasSceneReaders = m_hasSurfaceReaders = false;
    m_builtParts = 0;
    m_material.reset();
    COgreNextQuadPass::RemoveMaterial( m_name + "/Tonemap" );
    if ( GUCEF_NULL != m_gradingTexture )
        Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->destroyTexture( m_gradingTexture );
    m_gradingTexture = GUCEF_NULL;
    if ( m_isAmbientSet )
        m_sceneManager->setAmbientLight( m_previousAmbient[ 0 ], m_previousAmbient[ 1 ], m_sceneManager->getAmbientLightHemisphereDir() );
    m_isAmbientSet = false;
    m_volumeNodes.clear();
    m_gradingLut.ClearSourceLut();
    m_sourceLutTexture.Clear();
    m_isGradingBaked = false;
    m_undrawnSeconds = 0.0f;
    m_buildCount = 0;
    m_name.Clear();
    m_sceneManager = GUCEF_NULL;
    m_target = GUCEF_NULL;
    m_camera = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::IsCreated( void ) const
{GUCEF_TRACE;

    return !m_name.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( !IsCreated() )
        return;
    m_undrawnSeconds += deltaSeconds > 0.0f ? deltaSeconds : 0.0f;
    CORE::CString problem;
    try
    {
        BlendVolumes();
        if ( !UpdateGradingTable( problem ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the grading table keeps its values: " << problem );
        if ( GetWantedParts() != m_builtParts && !Build( problem ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the workspace cannot be made again: " << problem );
        UpdateExposure();
        UpdateSun();
        UpdateSky( deltaSeconds );
        UpdateIndirectLight( deltaSeconds );
        UpdateAmbient();
        UpdateConstants();
        m_screenWarp.Update( *m_camera, (Float32) m_target->getWidth() / (Float32) m_target->getHeight(), deltaSeconds );
        UpdateFinishConstants();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: " << e.getFullDescription() );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::SetExposureOverride( Float32 ev100 )
{GUCEF_TRACE;

    m_hasExposureOverride = true;
    m_exposureOverride = ev100;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::ClearExposureOverride( void )
{GUCEF_TRACE;

    m_hasExposureOverride = false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::Enable( EFeature feature, bool enabled )
{GUCEF_TRACE;

    if ( feature < FEATURE_COUNT )
        m_features[ feature ] = enabled;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::IsEnabled( EFeature feature ) const
{GUCEF_TRACE;

    return feature < FEATURE_COUNT && m_features[ feature ];
}

/*-------------------------------------------------------------------------*/

const MATERIAL::CLookSettings&
COgreNextSceneLook::GetCurrentSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextSceneLook::GetCurrentEv100( void ) const
{GUCEF_TRACE;

    return m_ev100;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextSceneLook::GetCurrentExposureScale( void ) const
{GUCEF_TRACE;

    return m_exposureScale;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::GetMeteredSceneLuminance( Float32& luminance ) const
{GUCEF_TRACE;

    return IsBuiltWith( PART_METER ) && m_meter.GetSceneLuminance( luminance );
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorWorkspace*
COgreNextSceneLook::GetWorkspace( void ) const
{GUCEF_TRACE;

    return m_workspace;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSceneLook::GetBuildCount( void ) const
{GUCEF_TRACE;

    return m_buildCount;
}

/*-------------------------------------------------------------------------*/

const COgreNextSky&
COgreNextSceneLook::GetSky( void ) const
{GUCEF_TRACE;

    return m_sky;
}

/*-------------------------------------------------------------------------*/

const COgreNextSkyAtmosphere&
COgreNextSceneLook::GetSkyAtmosphere( void ) const
{GUCEF_TRACE;

    return m_atmosphere;
}

/*-------------------------------------------------------------------------*/

const COgreNextSkyLight&
COgreNextSceneLook::GetSkyLight( void ) const
{GUCEF_TRACE;

    return m_skyLight;
}

/*-------------------------------------------------------------------------*/

const COgreNextCloudShadow&
COgreNextSceneLook::GetCloudShadow( void ) const
{GUCEF_TRACE;

    return m_cloudShadow;
}

/*-------------------------------------------------------------------------*/

const COgreNextVolumetricFog*
COgreNextSceneLook::GetVolumetricFog( void ) const
{GUCEF_TRACE;

    return IsBuiltWith( PART_FOG ) ? &m_volumetricFog : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::IsSceneSplit( void ) const
{GUCEF_TRACE;

    return IsBuiltWith( PARTS_WITH_DEPTH );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::IsBuiltWith( UInt32 part ) const
{GUCEF_TRACE;

    return 0 != ( m_builtParts & part );
}

/*-------------------------------------------------------------------------*/

const Ogre::Vector3&
COgreNextSceneLook::GetSunDirection( void ) const
{GUCEF_TRACE;

    return m_sunDirection;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::workspacePreUpdate( Ogre::CompositorWorkspace* )
{GUCEF_TRACE;

    SetFeaturesActive( true );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::passEarlyPreExecute( Ogre::CompositorPass* pass )
{GUCEF_TRACE;

    if ( COgreNextVolumetricFog::PassIdentifier == pass->getDefinition()->mIdentifier )
        m_volumetricFog.UpdateLights( *m_sceneManager, *m_camera, m_shadowNode.IsNULLOrEmpty() ? GUCEF_NULL : m_workspace->findShadowNode( Ogre::IdString( m_shadowNode.STL_String() ) ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::passPreExecute( Ogre::CompositorPass* pass )
{GUCEF_TRACE;

    // the passes of a shadow node come here too, between this call for a pass of the scene and the drawing of that pass
    const UInt32 occlusion = IsBuiltWith( PART_OCCLUSION ) ? COgreNextScreenSpace::PART_OCCLUSION : 0;
    switch ( pass->getDefinition()->mIdentifier )
    {
        case UnexposedPassIdentifier :
        case DepthPassIdentifier :
            SetFeaturesActive( false );
            break;
        case SurfacePassIdentifier :
            SetFeaturesActive( false );
            m_screenSpace.SetIsDrawingSurfaces( true );
            break;
        case OpaquePassIdentifier :
            SetFeaturesActive( true );
            m_screenSpace.SetPart( occlusion | ( IsBuiltWith( PART_REFLECTION ) ? COgreNextScreenSpace::PART_DEPTH | COgreNextScreenSpace::PART_REFLECTION : 0 ) );
            break;
        case SubsurfacePassIdentifier :
            SetFeaturesActive( true );
            m_screenSpace.SetPart( occlusion );
            m_subsurface.SetActive( true );
            break;
        case AfterOpaquePassIdentifier :
            SetFeaturesActive( true );
            m_screenSpace.SetPart( COgreNextScreenSpace::PART_DEPTH | ( IsBuiltWith( PART_SCENEREADERS ) ? COgreNextScreenSpace::PART_COLOUR : 0 ) |
                                   ( IsBuiltWith( PART_SURFACEREADERS ) ? COgreNextScreenSpace::PART_SURFACE : 0 ) );
            m_volumetricFog.SetActive( IsBuiltWith( PART_FOG ) );
            break;
        default :
            break;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::passSceneAfterShadowMaps( Ogre::CompositorPassScene* pass )
{GUCEF_TRACE;

    // without a light that casts a shadow the materials need no shadow maps, and their variant without them is cheaper
    Ogre::CompositorShadowNode* shadowNode = pass->getShadowNode();
    if ( GUCEF_NULL == shadowNode )
        return;
    const Ogre::LightClosestArray& lights = shadowNode->getShadowCastingLights();
    for ( size_t i=0; i<lights.size(); ++i )
    {
        if ( GUCEF_NULL != lights[ i ].light )
            return;
    }
    shadowNode->setEnabled( false );
    m_sceneManager->_setCurrentShadowNode( GUCEF_NULL );
    m_disabledShadowNode = shadowNode;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::passPosExecute( Ogre::CompositorPass* )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_disabledShadowNode )
        m_disabledShadowNode->setEnabled( true );
    m_disabledShadowNode = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::workspacePosUpdate( Ogre::CompositorWorkspace* )
{GUCEF_TRACE;

    SetFeaturesActive( false );
    m_undrawnSeconds = 0.0f;
    m_screenSpace.NoteDrawn( IsBuiltWith( PART_REFLECTION ) );
    if ( IsBuiltWith( PART_METER ) )
        m_meter.NoteDrawn();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::BlendVolumes( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_volumeNodes.size(); ++i )
    {
        if ( GUCEF_NULL == m_volumeNodes[ i ] )
            continue;
        const Ogre::Vector3 position = m_volumeNodes[ i ]->_getDerivedPositionUpdated();
        const Ogre::Quaternion orientation = m_volumeNodes[ i ]->_getDerivedOrientationUpdated();
        const Float32 p[ 3 ] = { position.x, position.y, position.z };
        const Float32 q[ 4 ] = { orientation.x, orientation.y, orientation.z, orientation.w };
        m_definition.SetVolumeTransform( (UInt32) i, p, q );
    }
    const Ogre::Vector3 eye = m_camera->getDerivedPosition();
    const Float32 place[ 3 ] = { eye.x, eye.y, eye.z };
    MATERIAL::CLookSettings blended;
    CORE::CString problem;
    if ( m_definition.Blend( place, blended, problem ) )
        m_settings = blended;
    else
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the volumes cannot be blended: " << problem );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::IsBloomOn( void ) const
{GUCEF_TRACE;

    return m_features[ FEATURE_BLOOM ] && m_settings.m_bloomIntensity > 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::IsMetering( void ) const
{GUCEF_TRACE;

    return m_features[ FEATURE_EXPOSURE ] && !m_hasExposureOverride && MATERIAL::CLookSettings::EXPOSUREMODE_FIXED != m_settings.m_exposureMode;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::UpdateExposure( void )
{GUCEF_TRACE;

    if ( IsBuiltWith( PART_METER ) )
    {
        m_meter.Update( m_settings, m_undrawnSeconds );
        if ( m_meter.GetEv100( m_ev100 ) )
            m_exposureScale = MATERIAL::CExposureMath::ExposureScale( m_ev100, m_settings.m_exposureCompensation );
    }
    else
    if ( m_features[ FEATURE_EXPOSURE ] && ( m_hasExposureOverride || m_definition.IsPhysical() ) )
    {
        m_ev100 = m_hasExposureOverride ? m_exposureOverride : m_settings.m_exposureEv100;
        m_exposureScale = MATERIAL::CExposureMath::ExposureScale( m_ev100, m_hasExposureOverride ? 0.0f : m_settings.m_exposureCompensation );
    }
    else
    {
        // the light of a scene in relative units is as bright as it is authored
        m_ev100 = GetUnitScaleEv100();
        m_exposureScale = m_features[ FEATURE_EXPOSURE ] ? powf( 2.0f, m_settings.m_exposureCompensation ) : 1.0f;
    }
    COgreNextHlmsPbs* hlms = FindHlmsPbs();
    if ( GUCEF_NULL != hlms )
        hlms->GetGraphPassData().SetExposure( m_exposureScale );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::UpdateSun( void )
{GUCEF_TRACE;

    m_fog.SetFog( m_definition.fog );
    Ogre::Vector3 illuminance = Ogre::Vector3::UNIT_SCALE;
    if ( GUCEF_NULL != m_sun )
    {
        m_sunDirection = -m_sun->getDerivedDirectionUpdated();
        if ( m_atmosphere.IsCreated() )
        {
            // the light of the sun reaches the ground through the atmosphere
            const Float32 elevation = asinf( m_sunDirection.y < -1.0f ? -1.0f : ( m_sunDirection.y > 1.0f ? 1.0f : m_sunDirection.y ) );
            for ( UInt32 i=0; i<2; ++i )
            {
                const Float32 above[ 3 ] = { m_sunColours[ i ].r, m_sunColours[ i ].g, m_sunColours[ i ].b };
                Float32 below[ 3 ];
                CORE::CString problem;
                if ( !MATERIAL::CAtmosphereModel::SunColour( m_atmosphere.GetAtmosphere(), m_camera->getDerivedPosition().y, elevation, above, below, problem ) )
                    continue;
                if ( 0 == i )
                    m_sun->setDiffuseColour( below[ 0 ], below[ 1 ], below[ 2 ] );
                else
                    m_sun->setSpecularColour( below[ 0 ], below[ 1 ], below[ 2 ] );
            }
        }
        const Ogre::ColourValue light = m_sun->getDiffuseColour() * m_sun->getPowerScale();
        illuminance = Ogre::Vector3( light.r, light.g, light.b );
    }
    else
    {
        const Float32 elevation = m_definition.sky.sunElevation, azimuth = m_definition.sky.sunAzimuth;
        m_sunDirection = Ogre::Vector3( -cosf( elevation ) * sinf( azimuth ), sinf( elevation ), cosf( elevation ) * cosf( azimuth ) );
    }
    COgreNextHlmsPbs* hlms = FindHlmsPbs();
    if ( GUCEF_NULL != hlms )
        hlms->GetGraphPassData().SetSun( m_sunDirection, illuminance );
    COgreNextHlmsUnlit* unlit = COgreNextHlmsUnlit::Get( Ogre::Root::getSingleton().getHlmsManager() );
    if ( GUCEF_NULL != unlit )
        unlit->GetGraphPassData().SetSun( m_sunDirection, illuminance );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::SetFeaturesActive( bool isActive )
{GUCEF_TRACE;

    m_fog.SetActive( isActive && m_features[ FEATURE_FOG ] );
    m_skyLight.SetActive( isActive && m_features[ FEATURE_SKY_LIGHT ] );
    m_cloudShadow.SetActive( isActive && m_features[ FEATURE_CLOUDS ] );
    m_aerialPerspective.SetActive( isActive && m_features[ FEATURE_AERIAL_PERSPECTIVE ] );
    m_indirectLight.SetActive( isActive && m_features[ FEATURE_INDIRECT_LIGHT ] );
    // those that belong to some of the passes: passPreExecute() switches them on
    m_screenSpace.SetPart( 0 );
    m_screenSpace.SetIsDrawingSurfaces( false );
    m_volumetricFog.SetActive( false );
    m_subsurface.SetActive( false );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::HasSkyLight( void ) const
{GUCEF_TRACE;

    return m_features[ FEATURE_SKY_LIGHT ] && m_skyLight.IsCreated() && 0 < m_skyLight.GetCaptureCount();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::CreateSky( void )
{GUCEF_TRACE;

    CORE::CString problem;
    const MATERIAL::CSceneLookDefinition::SSky& sky = m_definition.sky;
    m_skySeconds = 0.0f;
    if ( MATERIAL::CSkyConstants::NeedsAtmosphere( sky ) && !m_atmosphere.Create( m_sceneManager, sky, problem ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the look has no atmosphere: " << problem );
    m_aerialPerspective.SetAtmosphere( m_atmosphere.IsCreated() ? &m_atmosphere : GUCEF_NULL );
    if ( MATERIAL::CSkyConstants::KIND_NONE != MATERIAL::CSkyConstants::GetKind( sky ) && !m_sky.Create( m_sceneManager, m_resourceGroup, sky, &m_atmosphere, true, problem ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the look has no sky: " << problem );
    if ( m_sky.IsCreated() && sky.clouds.castsShadows && GUCEF_NULL != m_sky.GetCloudShapeVolume() && !m_cloudShadow.Create( m_sceneManager, m_sky, problem ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the clouds cast no shadow: " << problem );

    const bool hasCube = !sky.skyLightCubemap.IsNULLOrEmpty();
    if ( GUCEF_NULL == FindHlmsPbs() || !( sky.ambientFromSky || m_definition.ambient.fromSky || hasCube ) )
        return;
    if ( hasCube )
    {
        // the cube as a sky of its own, with the rotation and the lower hemisphere that the light of the sky has
        MATERIAL::CSceneLookDefinition::SSky source;
        source.kind = "cubemap";
        source.texture = sky.skyLightCubemap;
        source.textureRotation = sky.skyLightCubemapAngle;
        source.textureIntensity = 1.0f;
        source.intensity = 1.0f;
        source.starsBrightness = 0.0f;
        source.sunDiscLuminanceScale = 0.0f;
        source.lowerHemisphereBlack = sky.lowerHemisphereBlack;
        for ( UInt32 c=0; c<3; ++c )
            source.lowerHemisphereColour[ c ] = sky.lowerHemisphereColour[ c ];
        if ( !m_skyLightSource.Create( m_sceneManager, m_resourceGroup, source, GUCEF_NULL, false, problem ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the look has no light of the sky: " << problem );
            return;
        }
    }
    const COgreNextSky& source = hasCube ? m_skyLightSource : m_sky;
    if ( !source.IsCreated() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the look has no light of the sky: there is no sky that is drawn" );
        return;
    }
    if ( !m_skyLight.Create( m_sceneManager, source, problem ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the look has no light of the sky: " << problem );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::DestroySky( void )
{GUCEF_TRACE;

    m_skyLight.Destroy();
    m_skyLightSource.Destroy();
    m_cloudShadow.Destroy();
    m_sky.Destroy();
    m_aerialPerspective.Release();
    if ( GUCEF_NULL != m_sun && m_atmosphere.IsCreated() )
    {
        m_sun->setDiffuseColour( m_sunColours[ 0 ] );
        m_sun->setSpecularColour( m_sunColours[ 1 ] );
    }
    m_atmosphere.Destroy();
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::UpdateSky( Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( !m_atmosphere.IsCreated() && !m_sky.IsCreated() && !m_skyLight.IsCreated() )
        return;
    const Ogre::Vector3 eye = m_camera->getDerivedPosition();
    const Float32 camera[ 3 ] = { eye.x, eye.y, eye.z };
    const Float32 sun[ 3 ] = { m_sunDirection.x, m_sunDirection.y, m_sunDirection.z };
    Float32 illuminance[ 3 ] = { 1.0f, 1.0f, 1.0f };
    if ( GUCEF_NULL != m_sun )
    {
        const Ogre::ColourValue above = m_sunColours[ 0 ] * m_sun->getPowerScale();
        illuminance[ 0 ] = above.r;
        illuminance[ 1 ] = above.g;
        illuminance[ 2 ] = above.b;
    }
    CORE::CString problem;
    if ( m_atmosphere.IsCreated() && !m_atmosphere.Update( sun, camera[ 1 ], problem ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the tables of the atmosphere cannot be drawn: " << problem );

    Float32 cloudTransmittance = 1.0f;
    m_skySeconds += deltaSeconds > 0.0f ? deltaSeconds : 0.0f;
    if ( m_sky.IsCreated() )
    {
        m_sky.SetVisible( m_features[ FEATURE_SKY ] );
        m_sky.SetCloudsEnabled( m_features[ FEATURE_CLOUDS ] );
        m_sky.SetSun( sun, illuminance );
        m_sky.GetClouds().SetTime( m_skySeconds );
        m_sky.GetClouds().SetCameraPosition( camera );
        m_sky.Update();
        if ( m_sky.HasClouds() )
            cloudTransmittance = m_sky.GetClouds().GetTransmittance( camera, sun );
    }
    if ( m_cloudShadow.IsCreated() && m_features[ FEATURE_CLOUDS ] && !m_cloudShadow.Update( sun, m_sun, problem ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the shadow of the clouds cannot be drawn: " << problem );
    m_fog.SetSunTransmittance( cloudTransmittance );
    m_aerialPerspective.SetSunIlluminance( illuminance, cloudTransmittance );

    if ( m_skyLight.IsCreated() && m_features[ FEATURE_SKY_LIGHT ] )
    {
        if ( m_isSkyLightWithClouds != m_features[ FEATURE_CLOUDS ] )
            m_skyLight.Invalidate();
        m_isSkyLightWithClouds = m_features[ FEATURE_CLOUDS ];
        Float32 diffuse[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
            diffuse[ c ] = m_definition.sky.skyLightIntensity * m_settings.m_indirectDiffuseColour[ c ] * m_settings.m_indirectDiffuseIntensity;
        m_skyLight.SetIntensity( diffuse, m_definition.sky.skyLightIntensity * m_settings.m_reflectionIntensity );
        // a cube of the definition is the same wherever the sun is
        const Float32 up[ 3 ] = { 0.0f, 1.0f, 0.0f };
        if ( !m_skyLight.Update( m_skyLightSource.IsCreated() ? up : sun, deltaSeconds, problem ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the light of the sky cannot be made: " << problem );
    }
}

/*-------------------------------------------------------------------------*/

COgreNextIndirectLight::EKind
COgreNextSceneLook::GetWantedIndirectLight( void ) const
{GUCEF_TRACE;

    typedef MATERIAL::CSceneLookDefinition TDefinition;
    if ( !m_features[ FEATURE_INDIRECT_LIGHT ] || GUCEF_NULL == FindHlmsPbs() )
        return COgreNextIndirectLight::KIND_NONE;
    switch ( m_definition.indirectLighting )
    {
        case TDefinition::INDIRECTLIGHTING_VOXEL : return COgreNextIndirectLight::KIND_VOXEL;
        case TDefinition::INDIRECTLIGHTING_FIELD : return COgreNextIndirectLight::KIND_FIELD;
        case TDefinition::INDIRECTLIGHTING_AUTOMATIC :
            return !m_hasBakedLight && COgreNextIndirectLight::IsSupported() ? COgreNextIndirectLight::KIND_FIELD : COgreNextIndirectLight::KIND_NONE;
        default : return COgreNextIndirectLight::KIND_NONE;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::UpdateIndirectLight( Float32 deltaSeconds )
{GUCEF_TRACE;

    CORE::CString problem;
    const COgreNextIndirectLight::EKind wanted = GetWantedIndirectLight();
    if ( wanted == m_failedIndirectLight && COgreNextIndirectLight::KIND_NONE != wanted )
        return;
    m_failedIndirectLight = COgreNextIndirectLight::KIND_NONE;
    bool isUpdated = wanted == m_indirectLight.GetKind();
    if ( !isUpdated )
    {
        m_indirectLight.Destroy();
        isUpdated = COgreNextIndirectLight::KIND_NONE == wanted || m_indirectLight.Create( *FindHlmsPbs(), *m_sceneManager, wanted, problem );
    }
    if ( isUpdated && COgreNextIndirectLight::KIND_NONE != wanted )
    {
        Float32 intensity[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
            intensity[ c ] = m_settings.m_indirectDiffuseColour[ c ] * m_settings.m_indirectDiffuseIntensity;
        m_indirectLight.SetIntensity( intensity );
        const bool hasAmbient = !HasSkyLight() && m_definition.ambient.hasAmbient && !m_definition.ambient.fromSky;
        const Float32* colour = m_definition.ambient.colour;
        m_indirectLight.SetAmbient( hasAmbient ? Ogre::ColourValue( colour[ 0 ], colour[ 1 ], colour[ 2 ] ) : Ogre::ColourValue::Black );
        isUpdated = m_indirectLight.Update( m_camera->getDerivedPosition(), deltaSeconds, problem );
    }
    if ( !isUpdated )
    {
        m_indirectLight.Destroy();
        m_failedIndirectLight = wanted;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: the look has no light between the surfaces: " << problem );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::UpdateAmbient( void )
{GUCEF_TRACE;

    const bool hasSkyLight = HasSkyLight();
    const bool hasColour = !hasSkyLight && m_definition.ambient.hasAmbient && !m_definition.ambient.fromSky;
    if ( !hasSkyLight && !hasColour )
    {
        if ( m_isAmbientSet )
            m_sceneManager->setAmbientLight( m_previousAmbient[ 0 ], m_previousAmbient[ 1 ], m_sceneManager->getAmbientLightHemisphereDir() );
        m_isAmbientSet = false;
        return;
    }
    if ( !m_isAmbientSet )
    {
        m_previousAmbient[ 0 ] = m_sceneManager->getAmbientLightUpperHemisphere();
        m_previousAmbient[ 1 ] = m_sceneManager->getAmbientLightLowerHemisphere();
        m_isAmbientSet = true;
    }
    const Float32* colour = m_definition.ambient.colour;
    // the cones through the voxels end in the ambient light, which the materials do not add a second time then
    const bool isInVoxels = COgreNextIndirectLight::KIND_VOXEL == m_indirectLight.GetKind() && m_indirectLight.IsReady();
    const Float32 factor = hasSkyLight || isInVoxels ? 0.0f : GetAmbientFactor();
    const Ogre::ColourValue ambient( colour[ 0 ] * factor, colour[ 1 ] * factor, colour[ 2 ] * factor );
    m_sceneManager->setAmbientLight( ambient, ambient, m_sceneManager->getAmbientLightHemisphereDir() );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::LoadSourceLut( const CORE::CString& textureName, CORE::CString& problem )
{GUCEF_TRACE;

    m_gradingLut.ClearSourceLut();
    if ( textureName.IsNULLOrEmpty() )
        return true;
    Ogre::Image2 image;
    try
    {
        image.load( textureName.STL_String(), m_resourceGroup.STL_String() );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the grading table " + textureName + " cannot be read: " + CORE::CString( e.getDescription() );
        return false;
    }
    const UInt32 size = image.getHeight();
    if ( size < 2 || image.getWidth() != size * size )
    {
        problem = "the grading table " + textureName + " is not a strip of N slices of N x N texels: " + CORE::ToString( (UInt32) image.getWidth() ) + " x " + CORE::ToString( size );
        return false;
    }
    MATERIAL::CColourGradingLut::TFloatVector texels( (size_t) size * size * size * 3 );
    size_t index = 0;
    for ( UInt32 b=0; b<size; ++b )
    {
        for ( UInt32 g=0; g<size; ++g )
        {
            for ( UInt32 r=0; r<size; ++r )
            {
                const Ogre::ColourValue colour = image.getColourAt( b * size + r, g, 0 );
                texels[ index++ ] = colour.r;
                texels[ index++ ] = colour.g;
                texels[ index++ ] = colour.b;
            }
        }
    }
    return m_gradingLut.SetSourceLut( texels, size, problem );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::UpdateGradingTable( CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_isGradingBaked && m_settings.HasSameGrading( m_bakedSettings ) )
        return true;
    if ( m_settings.m_gradingLutTexture != m_sourceLutTexture )
    {
        // without the table of the source when it cannot be read
        m_sourceLutTexture = m_settings.m_gradingLutTexture;
        if ( !LoadSourceLut( m_sourceLutTexture, problem ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSceneLook: " << problem );
    }
    if ( !m_gradingLut.Bake( m_settings, problem ) )
        return false;

    // the colour of the display, sRGB encoded, for the filter between the texels
    const UInt32 size = MATERIAL::CColourGradingLut::LutSize;
    const MATERIAL::CColourGradingLut::TFloatVector& texels = m_gradingLut.GetTexels();
    const Ogre::TextureBox box = m_gradingImage.getData( 0 );
    size_t index = 0;
    for ( UInt32 b=0; b<size; ++b )
    {
        for ( UInt32 g=0; g<size; ++g )
        {
            UInt16* texel = static_cast< UInt16* >( box.at( 0, g, b ) );
            for ( UInt32 r=0; r<size; ++r, texel+=4 )
            {
                for ( UInt32 c=0; c<3; ++c )
                    texel[ c ] = Ogre::Bitwise::floatToHalf( MATH::LinearToSrgb< Float32 >( MATH::Clamp01< Float32 >( texels[ index++ ] ) ) );
                texel[ 3 ] = Ogre::Bitwise::floatToHalf( 1.0f );
            }
        }
    }
    m_gradingImage.uploadTo( m_gradingTexture, 0, 0 );
    m_bakedSettings = m_settings;
    m_isGradingBaked = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::UpdateConstants( void )
{GUCEF_TRACE;

    // the texture of the meter has the exposure of an automatic mode, the compensation is on top of it
    const Float32 factor = IsBuiltWith( PART_METER ) ? powf( 2.0f, m_settings.m_exposureCompensation ) : m_exposureScale;
    if ( IsBuiltWith( PART_BLOOM ) )
    {
        m_bloom.SetExposureEv( log2f( factor > 1e-30f ? factor : 1e-30f ) );
        m_bloom.SetThreshold( m_settings.m_bloomThreshold );
        m_bloom.SetScatter( m_settings.m_bloomScatter );
        m_bloom.Update();
    }
    if ( IsBuiltWith( PARTS_WITH_DEPTH ) )
    {
        const UInt32 width = m_target->getWidth(), height = m_target->getHeight();
        m_screenSpace.Update( *m_camera, GetScreenSpaceSettings(), width, height );
        if ( IsBuiltWith( PART_FOG ) )
            m_volumetricFog.Update( *m_camera, m_definition.volumetricFog, width, height );
        if ( IsBuiltWith( PART_SUBSURFACE ) )
            m_subsurface.Update( *m_camera, *FindHlmsPbs(), width, height );
    }
    Ogre::GpuProgramParametersSharedPtr parameters = COgreNextQuadPass::GetParameters( m_material );
    const Float32 intensity = IsBuiltWith( PART_BLOOM ) ? m_settings.m_bloomIntensity : 0.0f;
    parameters->setNamedConstant( "bloomTint", Ogre::Vector4( m_settings.m_bloomTint[ 0 ] * intensity, m_settings.m_bloomTint[ 1 ] * intensity, m_settings.m_bloomTint[ 2 ] * intensity, 0.0f ) );
    parameters->setNamedConstant( "exposureParams", Ogre::Vector4( factor, IsBuiltWith( PART_METER ) ? 1.0f : 0.0f, 0.0f, 0.0f ) );
    parameters->setNamedConstant( "lutParams", Ogre::Vector4( (Ogre::Real) MATERIAL::CColourGradingLut::LutSize, MATERIAL::CColourGradingLut::ShaperMinEv, MATERIAL::CColourGradingLut::ShaperMaxEv, m_features[ FEATURE_TONEMAP ] ? 1.0f : 0.0f ) );
    // the scales of the intensity and of the smoothness are those of the tone mapping of CSceneLook
    const bool hasVignette = m_features[ FEATURE_VIGNETTE ] && m_settings.m_vignetteIntensity > 0.0f;
    parameters->setNamedConstant( "vignetteParams", Ogre::Vector4( hasVignette ? m_settings.m_vignetteIntensity * 3.0f : 0.0f, m_settings.m_vignetteSmoothness * 5.0f, 0.0f, 0.0f ) );
    parameters->setNamedConstant( "vignetteColour", Ogre::Vector4( m_settings.m_vignetteColour[ 0 ], m_settings.m_vignetteColour[ 1 ], m_settings.m_vignetteColour[ 2 ],
                                                                   Ogre::PixelFormatGpuUtils::isSRgb( m_target->getPixelFormat() ) ? 1.0f : 0.0f ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::UpdateFinishConstants( void )
{GUCEF_TRACE;

    if ( !IsBuiltWith( PART_FINISH ) )
        return;
    const bool withOutline = IsBuiltWith( PART_OUTLINE );
    const Ogre::Real width = (Ogre::Real) m_target->getWidth(), height = (Ogre::Real) m_target->getHeight();
    Ogre::GpuProgramParametersSharedPtr parameters = COgreNextQuadPass::GetParameters( m_finishMaterials[ withOutline ? 1 : 0 ] );
    parameters->setNamedConstant( "texSize", Ogre::Vector4( width, height, 1.0f / width, 1.0f / height ) );
    parameters->setNamedConstant( "options", Ogre::Vector4( IsAntialiasingOn() ? m_antialiasingStrength : 0.0f, Ogre::PixelFormatGpuUtils::isSRgb( m_target->getPixelFormat() ) ? 1.0f : 0.0f, 0.0f, 0.0f ) );
    m_screenWarp.SetParameters( *parameters, m_features[ FEATURE_SCREEN_WARP ] && m_screenWarp.IsWarpOn(), m_features[ FEATURE_COLOUR_FILTER ] && m_screenWarp.IsFilterOn() );
    if ( withOutline )
        m_outline.SetParameters( *parameters, *m_camera, true );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::IsAntialiasingOn( void ) const
{GUCEF_TRACE;

    return m_features[ FEATURE_ANTIALIASING ] && m_antialiasingStrength > 0.0f && !m_target->isMultisample();
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextSceneLook::GetFinishMaterialName( bool withOutline ) const
{GUCEF_TRACE;

    return m_name + ( withOutline ? "/FinishWithOutline" : "/Finish" );
}

/*-------------------------------------------------------------------------*/

MATERIAL::CScreenSpaceSettings
COgreNextSceneLook::GetScreenSpaceSettings( void ) const
{GUCEF_TRACE;

    MATERIAL::CScreenSpaceSettings settings = m_definition.screenSpace;
    const bool hasHlms = GUCEF_NULL != FindHlmsPbs();
    if ( !hasHlms || !m_features[ FEATURE_AMBIENT_OCCLUSION ] )
        settings.m_aoIntensity = 0.0f;
    if ( !hasHlms || !m_features[ FEATURE_REFLECTIONS ] )
        settings.m_ssrIntensity = 0.0f;
    if ( !m_features[ FEATURE_DEPTH_OF_FIELD ] )
        settings.m_dofFocalLength = 0.0f;
    if ( !m_features[ FEATURE_MOTION_BLUR ] )
        settings.m_motionBlurShutter = 0.0f;
    return settings;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSceneLook::GetWantedParts( void )
{GUCEF_TRACE;

    const MATERIAL::CScreenSpaceSettings screenSpace = GetScreenSpaceSettings();
    UInt32 parts = 0;
    parts |= IsBloomOn() ? PART_BLOOM : 0;
    parts |= IsMetering() ? PART_METER : 0;
    parts |= screenSpace.IsAmbientOcclusionOn() ? PART_OCCLUSION : 0;
    parts |= screenSpace.IsReflectionOn() ? PART_REFLECTION : 0;
    parts |= screenSpace.IsDepthOfFieldOn() || screenSpace.IsMotionBlurOn() ? PART_LENS : 0;
    parts |= m_features[ FEATURE_VOLUMETRIC_FOG ] && m_definition.volumetricFog.IsOn() ? PART_FOG : 0;
    if ( m_features[ FEATURE_OUTLINE ] && m_outline.UpdateObjects( *m_sceneManager ) )
        parts |= PART_OUTLINE | PART_FINISH;
    if ( IsAntialiasingOn() || ( m_features[ FEATURE_SCREEN_WARP ] && m_screenWarp.IsWarpOn() ) || ( m_features[ FEATURE_COLOUR_FILTER ] && m_screenWarp.IsFilterOn() ) )
        parts |= PART_FINISH;
    const COgreNextHlmsPbs* hlms = FindHlmsPbs();
    if ( GUCEF_NULL != hlms )
    {
        if ( m_features[ FEATURE_SUBSURFACE ] && m_subsurface.UpdateObjects( *hlms ) )
            parts |= PART_SUBSURFACE;
        if ( m_materialChangeCount != hlms->GetExtensionChangeCount() )
        {
            COgreNextHlmsPbs::TDatablockNameVector names;
            hlms->GetDatablocksWithProperty( "gucef_graph_reads_scene", 1, names );
            m_hasSceneReaders = !names.empty();
            hlms->GetDatablocksWithProperty( "gucef_graph_reads_surface", 1, names );
            m_hasSurfaceReaders = !names.empty();
            m_materialChangeCount = hlms->GetExtensionChangeCount();
        }
        parts |= m_hasSceneReaders ? PART_SCENEREADERS : 0;
        parts |= m_hasSurfaceReaders ? PART_SURFACEREADERS : 0;
    }
    return parts;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::PrepareParts( UInt32 parts, CORE::CString& problem )
{GUCEF_TRACE;

    if ( 0 != ( parts & PART_METER ) && !m_meter.IsCreated() && !m_meter.Create( m_name + "/Meter", problem ) )
        return false;
    if ( 0 != ( parts & PART_METER ) && !IsBuiltWith( PART_METER ) )
        m_meter.Reset();
    m_bloom.SetExposureTexture( 0 != ( parts & PART_METER ) ? COgreNextExposureMeter::ExposureTextureName : "" );
    if ( 0 != ( parts & PART_BLOOM ) && !m_bloom.IsPrepared() && !m_bloom.Prepare( m_name + "/Bloom", problem ) )
        return false;
    if ( 0 != ( parts & PARTS_WITH_DEPTH ) && !m_screenSpace.IsCreated() && !m_screenSpace.Create( m_name + "/ScreenSpace", problem ) )
        return false;
    if ( 0 != ( parts & PART_FOG ) && !m_volumetricFog.IsCreated() && !m_volumetricFog.Create( m_name + "/VolumetricFog", problem ) )
        return false;
    // both, so that the first hidden object does not wait for a shader
    for ( UInt32 i=0; i<2 && 0 != ( parts & PART_FINISH ); ++i )
    {
        if ( m_finishMaterials[ i ] )
            continue;
        m_finishMaterials[ i ] = COgreNextQuadPass::MakeMaterial( GetFinishMaterialName( 1 == i ), "GucefFinish", FinishTextureNames, 1 == i ? 3 : 1,
                                                                  1 == i ? "GUCEF_FINISH_OUTLINE=1" : "GUCEF_FINISH_OUTLINE=0", "GucefBloom", problem );
        if ( !m_finishMaterials[ i ] )
            return false;
    }
    return 0 == ( parts & PART_SUBSURFACE ) || m_subsurface.IsCreated() || m_subsurface.Create( m_name + "/Subsurface", problem );
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorPassSceneDef*
COgreNextSceneLook::AddScenePass( Ogre::CompositorNodeDef& node, const CORE::CString& target, UInt8 firstQueue, UInt8 endQueue, UInt32 identifier, bool isFirst ) const
{GUCEF_TRACE;

    Ogre::CompositorTargetDef* targetPass = node.addTargetPass( target.STL_String() );
    targetPass->setNumPasses( 1 );
    Ogre::CompositorPassSceneDef* pass = static_cast< Ogre::CompositorPassSceneDef* >( targetPass->addPass( Ogre::PASS_SCENE ) );
    pass->setAllLoadActions( isFirst ? Ogre::LoadAction::Clear : Ogre::LoadAction::Load );
    pass->setAllClearColours( m_background );
    pass->mFirstRQ = firstQueue;
    pass->mLastRQ = endQueue;
    pass->mIdentifier = identifier;
    pass->mIncludeOverlays = false;
    pass->mUpdateLodLists = isFirst;
    if ( !m_shadowNode.IsNULLOrEmpty() && DepthPassIdentifier != identifier && SurfacePassIdentifier != identifier )
        pass->mShadowNode = Ogre::IdString( m_shadowNode.STL_String() );
    return pass;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::AddScenePasses( Ogre::CompositorNodeDef& node, UInt32 parts )
{GUCEF_TRACE;

    const char* const scene = COgreNextBloom::SceneTextureName;
    if ( 0 == ( parts & PARTS_WITH_DEPTH ) )
    {
        AddScenePass( node, scene, 0, m_unexposedQueue, OpaquePassIdentifier, true );
        return;
    }

    typedef COgreNextScreenSpace TScreen;
    const MATERIAL::CScreenSpaceSettings settings = GetScreenSpaceSettings();
    const UInt8 split = m_unexposedQueue < AfterOpaqueQueue ? m_unexposedQueue : (UInt8) AfterOpaqueQueue;
    m_screenSpace.AddTextures( node, settings, 0 != ( parts & PART_SCENEREADERS ), 0 != ( parts & PART_SURFACEREADERS ) );
    if ( 0 != ( parts & PART_REFLECTION ) )
    {
        // before the first frame there is nothing to reflect
        Ogre::CompositorTargetDef* history = node.addTargetPass( TScreen::HistoryTextureName );
        history->setNumPasses( 1 );
        Ogre::CompositorPassDef* clear = history->addPass( Ogre::PASS_CLEAR );
        clear->setAllLoadActions( Ogre::LoadAction::Clear );
        clear->setAllClearColours( Ogre::ColourValue::Black );
        clear->mNumInitialPasses = 1;
    }
    // the sky, which is in the last queues of the opaque scene, has no depth
    Ogre::CompositorPassSceneDef* pass = AddScenePass( node, TScreen::DepthTextureName, 0, split < 200 ? split : 200, DepthPassIdentifier, true );
    pass->mEnableForwardPlus = false;
    m_screenSpace.AddDepthPasses( node, settings );
    if ( 0 != ( parts & PART_OUTLINE ) )
    {
        COgreNextOutline::AddTexture( node );
        const UInt8 queues[ 2 ] = { COgreNextOutline::V2Queue, COgreNextOutline::V1Queue };
        for ( UInt32 i=0; i<2; ++i )
        {
            pass = AddScenePass( node, COgreNextOutline::DepthTextureName, queues[ i ], (UInt8) ( queues[ i ] + 1 ), DepthPassIdentifier, 0 == i );
            pass->mUpdateLodLists = false;
            pass->mEnableForwardPlus = false;
        }
    }
    if ( 0 != ( parts & PART_SURFACEREADERS ) )
    {
        // on the depth that is there already
        pass = AddScenePass( node, TScreen::SurfaceTextureName, 0, split < 200 ? split : 200, SurfacePassIdentifier, false );
        pass->mLoadActionColour[ 0 ] = Ogre::LoadAction::Clear;
        pass->mClearColour[ 0 ] = TScreen::GetEmptySurface();
        pass->mEnableForwardPlus = false;
    }

    pass = AddScenePass( node, scene, 0, split, OpaquePassIdentifier, true );
    pass->mUpdateLodLists = false;
    if ( 0 != ( parts & PART_OCCLUSION ) )
        pass->mExposedTextures.push_back( TScreen::OcclusionTextureName );
    if ( 0 != ( parts & PART_REFLECTION ) )
    {
        pass->mExposedTextures.push_back( TScreen::ViewDepthTextureName );
        pass->mExposedTextures.push_back( TScreen::HistoryTextureName );
    }
    if ( 0 != ( parts & PART_SUBSURFACE ) )
    {
        COgreNextSubsurface::AddTextures( node, TScreen::DepthTextureName );
        COgreNextSubsurface::AddScenePasses( node, SubsurfacePassIdentifier, m_shadowNode, 0 != ( parts & PART_OCCLUSION ) ? TScreen::OcclusionTextureName : GUCEF_NULL );
        m_subsurface.AddBlurPasses( node, TScreen::ViewDepthTextureName, scene );
    }
    if ( 0 != ( parts & PART_FOG ) )
    {
        COgreNextVolumetricFog::AddTextures( node, m_definition.volumetricFog );
        m_volumetricFog.AddPasses( node, scene, TScreen::ViewDepthTextureName, TScreen::TemporaryTextureName );
        m_screenSpace.AddCopy( node, scene, TScreen::TemporaryTextureName );
    }
    if ( 0 != ( parts & PART_SCENEREADERS ) )
        m_screenSpace.AddCopy( node, TScreen::ColourTextureName, scene );
    if ( split < m_unexposedQueue )
    {
        pass = AddScenePass( node, scene, split, m_unexposedQueue, AfterOpaquePassIdentifier, false );
        pass->mExposedTextures.push_back( TScreen::ViewDepthTextureName );
        if ( 0 != ( parts & PART_SCENEREADERS ) )
            pass->mExposedTextures.push_back( TScreen::ColourTextureName );
        if ( 0 != ( parts & PART_SURFACEREADERS ) )
            pass->mExposedTextures.push_back( TScreen::SurfaceTextureName );
        for ( UInt32 i=0; i<COgreNextVolumetricFog::TableCount && 0 != ( parts & PART_FOG ); ++i )
            pass->mExposedTextures.push_back( COgreNextVolumetricFog::GetTableNames()[ i ] );
    }
    m_screenSpace.AddLensPasses( node, settings, scene );
    if ( 0 != ( parts & PART_REFLECTION ) )
        m_screenSpace.AddCopy( node, TScreen::HistoryTextureName, scene );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextSceneLook::Build( CORE::CString& problem )
{GUCEF_TRACE;

    RemoveWorkspace();
    const UInt32 parts = GetWantedParts();
    const bool withBloom = 0 != ( parts & PART_BLOOM ), withMeter = 0 != ( parts & PART_METER );
    if ( !PrepareParts( parts, problem ) )
        return false;
    Ogre::CompositorManager2* compositor = Ogre::Root::getSingleton().getCompositorManager2();
    Ogre::CompositorNodeDef* node = compositor->addNodeDefinition( ( m_name + "/Node" ).STL_String() );
    node->addTextureSourceName( TargetName, 0, Ogre::TextureDefinitionBase::TEXTURE_INPUT );
    if ( withMeter )
        node->addTextureSourceName( HistoryName, 1, Ogre::TextureDefinitionBase::TEXTURE_INPUT );
    m_bloom.AddTextures( *node, withBloom );
    if ( withMeter )
        m_meter.AddTextures( *node );
    node->setNumTargetPass( MaxSceneTargetPasses + 2 + ( withMeter ? COgreNextExposureMeter::GetTargetPassCount() : 0 ) + ( withBloom ? COgreNextBloom::GetTargetPassCount() - 1 : 0 ) + 1 );
    AddScenePasses( *node, parts );
    const bool withFinish = 0 != ( parts & PART_FINISH ), withOutline = 0 != ( parts & PART_OUTLINE );
    if ( withFinish )
        COgreNextQuadPass::AddTexture( *node, FinishedName, m_target->getPixelFormat() );

    if ( withMeter )
        m_meter.AddPasses( *node, COgreNextBloom::SceneTextureName, HistoryName );
    if ( withBloom )
        m_bloom.AddPyramidPasses( *node );
    COgreNextQuadPass::Add( *node, withFinish ? FinishedName : TargetName, m_name + "/Tonemap", COgreNextBloom::SceneTextureName, withBloom ? COgreNextBloom::BloomTextureName : COgreNextBloom::SceneTextureName,
                            withMeter ? COgreNextExposureMeter::ExposureTextureName : COgreNextBloom::SceneTextureName );

    if ( withFinish )
        COgreNextQuadPass::Add( *node, TargetName, GetFinishMaterialName( withOutline ), FinishedName, withOutline ? COgreNextScreenSpace::DepthTextureName : GUCEF_NULL,
                                withOutline ? COgreNextOutline::DepthTextureName : GUCEF_NULL );

    Ogre::CompositorTargetDef* finished = node->addTargetPass( TargetName );
    finished->setNumPasses( 1 );
    Ogre::CompositorPassSceneDef* pass = static_cast< Ogre::CompositorPassSceneDef* >( finished->addPass( Ogre::PASS_SCENE ) );
    pass->setAllLoadActions( Ogre::LoadAction::Load );
    pass->mLoadActionDepth = Ogre::LoadAction::Clear;
    pass->mLoadActionStencil = Ogre::LoadAction::Clear;
    pass->mFirstRQ = m_unexposedQueue;
    pass->mIdentifier = UnexposedPassIdentifier;
    pass->mUpdateLodLists = false;

    Ogre::CompositorWorkspaceDef* definition = compositor->addWorkspaceDefinition( m_name.STL_String() );
    definition->connectExternal( 0, node->getName(), 0 );
    Ogre::CompositorChannelVec channels;
    channels.push_back( m_target );
    if ( withMeter )
    {
        definition->connectExternal( 1, node->getName(), 1 );
        channels.push_back( m_meter.GetHistoryTexture() );
    }
    m_builtParts = parts;
    m_workspace = compositor->addWorkspace( m_sceneManager, channels, m_camera, m_name.STL_String(), true );
    m_workspace->addListener( this );
    Ogre::CompositorNode* made = m_workspace->findNode( node->getName() );
    m_screenSpace.SetTextures( made );
    m_screenSpace.ForgetHistory();
    m_volumetricFog.SetTextures( made, COgreNextQuadPass::FindTexture( made, COgreNextScreenSpace::ViewDepthTextureName ) );
    ++m_buildCount;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextSceneLook::RemoveWorkspace( void )
{GUCEF_TRACE;

    Ogre::CompositorManager2* compositor = Ogre::Root::getSingleton().getCompositorManager2();
    if ( GUCEF_NULL != m_workspace )
    {
        m_workspace->removeListener( this );
        compositor->removeWorkspace( m_workspace );
        m_workspace = GUCEF_NULL;
        m_screenSpace.SetTextures( GUCEF_NULL );
        m_volumetricFog.SetTextures( GUCEF_NULL, GUCEF_NULL );
    }
    if ( compositor->hasWorkspaceDefinition( m_name.STL_String() ) )
        compositor->removeWorkspaceDefinition( m_name.STL_String() );
    if ( compositor->hasNodeDefinition( ( m_name + "/Node" ).STL_String() ) )
        compositor->removeNodeDefinition( ( m_name + "/Node" ).STL_String() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
