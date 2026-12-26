/*
 *  pluginglueOGRE: the look of a scene on screen: exposure, tonemapping, grading, fog, sky and sun for one scene manager and viewport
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

#include "OgreCamera.h"
#include "OgreCompositor.h"
#include "OgreCompositorChain.h"
#include "OgreCompositorManager.h"
#include "OgreCompositionTechnique.h"
#include "OgreCompositionTargetPass.h"
#include "OgreException.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreImage.h"
#include "OgreLight.h"
#include "OgreMaterial.h"
#include "OgrePass.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreRenderTexture.h"
#include "OgreRoot.h"
#include "OgreSceneNode.h"
#include "OgreShaderGenerator.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"
#include "OgreViewport.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#include "pluginglueOGRE_CHeightFogSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#include "pluginglueOGRE_CCloudShadowSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H
#include "pluginglueOGRE_CGupTerrainMaterialGenerator.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENETEXTURECOMPOSITOR_H
#include "pluginglueOGRE_CSceneTextureCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENETEXTURECOMPOSITOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENETEXTURECOMPOSITOR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyAmbientSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyReflectionSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H
#include "pluginglueOGRE_CSubsurfaceSchemeSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#include "pluginglueOGRE_COgreShaderTechniqueResolver.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADERTECHNIQUERESOLVER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H
#include "pluginglueOGRE_UserDataFunctions.h"
#define GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CSceneLook::SchemeName = "GucefSceneLook";
const char* const CSceneLook::CompositorName = "GucefSceneLook/Hdr";
const char* const CSceneLook::BloomCompositorName = "GucefSceneLook/Bloom";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Makes the terrains make their materials again (CGupTerrainMaterialGenerator), so they take up the look schemes and the cloud shadow map */
void
MarkTerrainMaterialsChanged( void )
{GUCEF_TRACE;

    CGupTerrainMaterialGenerator* generator = CGupTerrainMaterialGenerator::GetDefault();
    if ( GUCEF_NULL != generator )
        generator->_markChanged();
}

/*-------------------------------------------------------------------------*/

const Ogre::uint32 TonemapPassId = 1;          /**< the identifier of the tonemap pass in GucefSceneLook.compositor */
const Ogre::uint32 LuminancePassId = 2;        /**< the identifier of the first luminance pass */
const char* const AverageLuminanceTexture = "luminance1";
const char* const LuminanceTexture = "luminance64";
const char* const SceneTexture = "scene";

/** The range and the resolution of the histogram of the metering, in log2 of the exposed luminance (as GucefLuminance_ps.glsl clamps it) */
const Float32 HistogramMinLog2 = -24.0f;
const Float32 HistogramMaxLog2 = 16.0f;
const UInt32 HistogramBinsPerEv = 16;

/*-------------------------------------------------------------------------*/

Float32
Power2( Float32 value )
{GUCEF_TRACE;

    return (Float32) ::pow( 2.0, (Float64) value );
}

/*-------------------------------------------------------------------------*/

/** The EV100 whose exposure scale is 1: 1 / ( 1.2 x 2^EV100 ) = 1, so -log2( 1.2 ) */
Float32
UnitScaleEv100( void )
{GUCEF_TRACE;

    return (Float32) ( -::log( 1.2 ) / ::log( 2.0 ) );
}

/*-------------------------------------------------------------------------*/

/** The first light attached to the node or to a node under it, depth first */
Ogre::Light*
FindLight( Ogre::SceneNode& node )
{GUCEF_TRACE;

    const Ogre::SceneNode::ObjectMap& objects = node.getAttachedObjects();
    for ( size_t i=0; i<objects.size(); ++i )
    {
        if ( objects[ i ]->getMovableType() == Ogre::MOT_LIGHT )
            return static_cast< Ogre::Light* >( objects[ i ] );
    }
    const Ogre::Node::ChildNodeMap& children = node.getChildren();
    for ( size_t i=0; i<children.size(); ++i )
    {
        Ogre::SceneNode* child = dynamic_cast< Ogre::SceneNode* >( children[ i ] );
        if ( GUCEF_NULL == child )
            continue;
        Ogre::Light* light = FindLight( *child );
        if ( GUCEF_NULL != light )
            return light;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/**
 *  The direction towards the sun for an elevation and an azimuth (from north, clockwise seen from above) with the scene
 *  north at 'northAzimuth' radians from +Z, turning right handed about +Y (up). East is then -X for a north of +Z.
 */
void
DirectionFromSolarAngles( Float32 elevation, Float32 azimuth, Float32 northAzimuth, Float32 direction[ 3 ] )
{GUCEF_TRACE;

    const Float64 angle = (Float64) northAzimuth - (Float64) azimuth;
    const Float64 horizontal = ::cos( (Float64) elevation );
    direction[ 0 ] = (Float32) ( horizontal * ::sin( angle ) );
    direction[ 1 ] = (Float32) ::sin( (Float64) elevation );
    direction[ 2 ] = (Float32) ( horizontal * ::cos( angle ) );
}

/*-------------------------------------------------------------------------*/

Ogre::GpuProgramParametersSharedPtr
GetFragmentParameters( Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    if ( !material || 0 == material->getNumTechniques() || 0 == material->getTechnique( 0 )->getNumPasses() )
        return Ogre::GpuProgramParametersSharedPtr();
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    if ( !pass->hasFragmentProgram() )
        return Ogre::GpuProgramParametersSharedPtr();
    Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
    parameters->setIgnoreMissingParams( true );
    return parameters;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSceneLook::CSceneLook( void )
    : Ogre::SceneManager::Listener()
    , Ogre::CompositorInstance::Listener()
    , m_sceneManager( GUCEF_NULL )
    , m_viewport( GUCEF_NULL )
    , m_sceneTarget( GUCEF_NULL )
    , m_resourceGroup()
    , m_schemeName()
    , m_previousScheme()
    , m_attachedSchemes()
    , m_definition()
    , m_currentSettings()
    , m_bakedSettings()
    , m_sourceLutTexture()
    , m_gradingLut()
    , m_atmosphereLuts()
    , m_sky( GUCEF_NULL )
    , m_cloudShadowMap()
    , m_skyLight()
    , m_skyLightSource( GUCEF_NULL )
    , m_compositor( GUCEF_NULL )
    , m_bloomCompositor( GUCEF_NULL )
    , m_subsurface()
    , m_screenSpace()
    , m_volumetricFog()
    , m_subsurfaceScheme()
    , m_lutTexture()
    , m_sun( GUCEF_NULL )
    , m_volumeNodes()
    , m_readback()
    , m_currentEv100( 0.0f )
    , m_exposureScale( 1.0f )
    , m_drawnExposureScale( 1.0f )
    , m_autoEv100( 0.0f )
    , m_meteredSceneLuminance( 0.0f )
    , m_exposureOverrideEv100( 0.0f )
    , m_hasExposureOverride( false )
    , m_hasAutoEv100( false )
    , m_hasDrawnFrame( false )
    , m_hasMeteredLuminance( false )
    , m_isGradingBaked( false )
    , m_isSrgbTarget( false )
    , m_previousAmbient( Ogre::ColourValue::Black )
    , m_skyMeshNodes()
    , m_skyMeshOffsets()
    , m_skyMeshEntities()
    , m_skyMeshQueues()
    , m_sunSourcePower( 1.0f )
    , m_isSunColourChanged( false )
    , m_skyTime( 0.0f )
    , m_cloudTransmittance( 1.0f )
    , m_isAmbientSet( false )
    , m_created( false )
{GUCEF_TRACE;

    m_sunDirection[ 0 ] = 0.0f;
    m_sunDirection[ 1 ] = 1.0f;
    m_sunDirection[ 2 ] = 0.0f;
    for ( UInt32 i=0; i<3; ++i )
    {
        m_sunIlluminance[ i ] = 1.0f;
        m_sunSourceDiffuse[ i ] = 1.0f;
        m_sunSourceSpecular[ i ] = 1.0f;
    }
    for ( UInt32 i=0; i<FEATURE_COUNT; ++i )
        m_features[ i ] = true;
}

/*-------------------------------------------------------------------------*/

CSceneLook::~CSceneLook()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::GetSchemeSubRenderStates( GUCEF::vector< Ogre::String >& types ) const
{GUCEF_TRACE;

    types.clear();
    // the height fog state also applies the aerial perspective of the atmosphere
    const bool hasFog = m_features[ FEATURE_FOG ] && MATERIAL::CSceneLookDefinition::FOGMODE_NONE != m_definition.fog.mode;
    const bool hasAerialPerspective = m_atmosphereLuts.IsCreated() && 0.0f < m_definition.sky.aerialPerspectiveScale;
    if ( hasFog || hasAerialPerspective )
        types.push_back( CHeightFogSubRenderState::GetTypeName() );
    // the sky light in the place of the ambient light of the scene: the specular layer for the metal roughness lighting
    // and the diffuse light per normal for every lit pass
    if ( IsSkyLightActive() )
    {
        types.push_back( CSkyReflectionSubRenderState::GetTypeName() );
        types.push_back( CSkyAmbientSubRenderState::GetTypeName() );
    }
    // the shadow of the clouds on the sun light of the lit passes
    if ( IsCloudShadowActive() )
        types.push_back( CCloudShadowSubRenderState::GetTypeName() );
    // always there: it makes the programs draw linear colours into the high dynamic range target; switching the
    // exposure off sets its value to 1
    types.push_back( CExposureSubRenderState::GetTypeName() );
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::Create( Ogre::SceneManager* sceneManager, Ogre::Viewport* viewport, const MATERIAL::CSceneLookDefinition& definition,
                    const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( GUCEF_NULL == sceneManager || GUCEF_NULL == viewport )
    {
        problem = "CSceneLook::Create: a scene manager and a viewport are needed";
        return false;
    }
    if ( !definition.Validate( problem ) )
        return false;
    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    COgreShaderTechniqueResolver* resolver = COgreGlobal::Instance()->GetRootSetup().GetShaderTechniqueResolver();
    if ( GUCEF_NULL == generator || GUCEF_NULL == resolver )
    {
        problem = "CSceneLook::Create: the run time shader system of COgreRootSetup is not started (StartShaderGenerator)";
        return false;
    }
    Ogre::CompositorManager& compositors = Ogre::CompositorManager::getSingleton();
    if ( !compositors.getByName( CompositorName ) )
    {
        problem = CORE::CString( "CSceneLook::Create: the compositor " ) + CompositorName + " is not loaded (the data of pluginglueOGRE is not mounted)";
        return false;
    }

    try
    {
        m_sceneManager = sceneManager;
        m_viewport = viewport;
        m_resourceGroup = resourceGroup;
        m_definition = definition;
        m_skyTime = 0.0f;
        m_cloudTransmittance = 1.0f;
        m_currentSettings = definition.look;
        m_isSrgbTarget = GUCEF_NULL != viewport->getTarget() && viewport->getTarget()->isHardwareGammaEnabled();

        // the grading table exists before the compositor compiles, which hands it to the tonemap pass
        const Ogre::RenderSystemCapabilities* capabilities = Ogre::Root::getSingleton().getRenderSystem()->getCapabilities();
        const Ogre::PixelFormat lutFormat = capabilities->hasCapability( Ogre::RSC_TEXTURE_FLOAT ) ? Ogre::PF_FLOAT16_RGBA : Ogre::PF_BYTE_RGBA;
        const UInt32 lutSize = MATERIAL::CColourGradingLut::LutSize;
        static UInt32 lutCounter = 0;
        const CORE::CString lutName = "GucefSceneLook/GradingTable" + CORE::ToString( ++lutCounter );
        m_lutTexture = Ogre::TextureManager::getSingleton().createManual( lutName, resourceGroup, Ogre::TEX_TYPE_2D,
                                                                          lutSize * lutSize, lutSize, 0, lutFormat );
        if ( !UpdateGradingTable( problem ) )
        {
            Destroy();
            return false;
        }

        // the sun and the nodes of the volumes
        if ( !definition.sunNode.IsNULLOrEmpty() && sceneManager->hasSceneNode( definition.sunNode ) )
            m_sun = FindLight( *sceneManager->getSceneNode( definition.sunNode ) );
        if ( GUCEF_NULL != m_sun )
        {
            const Ogre::Vector3 towardsSun = -m_sun->getDerivedDirection();
            m_sunDirection[ 0 ] = towardsSun.x;
            m_sunDirection[ 1 ] = towardsSun.y;
            m_sunDirection[ 2 ] = towardsSun.z;
            // the colours of the light are those above the atmosphere; Destroy() puts them back
            const Ogre::ColourValue& diffuse = m_sun->getDiffuseColour();
            const Ogre::ColourValue& specular = m_sun->getSpecularColour();
            m_sunSourceDiffuse[ 0 ] = diffuse.r;
            m_sunSourceDiffuse[ 1 ] = diffuse.g;
            m_sunSourceDiffuse[ 2 ] = diffuse.b;
            m_sunSourceSpecular[ 0 ] = specular.r;
            m_sunSourceSpecular[ 1 ] = specular.g;
            m_sunSourceSpecular[ 2 ] = specular.b;
            m_sunSourcePower = m_sun->getPowerScale();
        }
        else
        {
            if ( !definition.sunNode.IsNULLOrEmpty() )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The sun node \"" << definition.sunNode << "\" has no light" );
            DirectionFromSolarAngles( definition.sky.sunElevation, definition.sky.sunAzimuth, 0.0f, m_sunDirection );
        }
        m_volumeNodes.clear();
        for ( size_t i=0; i<definition.volumes.size(); ++i )
        {
            const CORE::CString& nodeName = definition.volumes[ i ].node;
            Ogre::SceneNode* node = GUCEF_NULL;
            if ( !nodeName.IsNULLOrEmpty() && sceneManager->hasSceneNode( nodeName ) )
                node = sceneManager->getSceneNode( nodeName );
            else
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The node \"" << nodeName << "\" of look volume " << (UInt32) i << " is not in the scene: it stays where the definition puts it" );
            m_volumeNodes.push_back( node );
        }

        // the sky; a part that cannot be made leaves the scene without it
        if ( !definition.sky.kind.IsNULLOrEmpty() && m_features[ FEATURE_SKY ] )
        {
            CORE::CString skyProblem;
            if ( CSkyRenderable::NeedsAtmosphere( definition.sky ) && !( m_atmosphereLuts.Create( sceneManager, resourceGroup, skyProblem ) &&
                                                                         m_atmosphereLuts.SetAtmosphere( definition.sky, skyProblem ) ) )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The atmosphere is not drawn: " << skyProblem );
                m_atmosphereLuts.Destroy();
            }
            if ( m_atmosphereLuts.IsCreated() )
            {
                const Float32 altitude = viewport->getCamera() != GUCEF_NULL ? (Float32) viewport->getCamera()->getDerivedPosition().y : 0.0f;
                if ( !m_atmosphereLuts.Update( m_sunDirection, altitude, 0.0f, skyProblem ) )
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The atmosphere tables are not drawn: " << skyProblem );
            }
            static UInt32 skyCounter = 0;
            m_sky = OGRE_NEW CSkyRenderable( "GucefSceneLook/Sky" + CORE::ToString( ++skyCounter ) );
            m_sky->SetSunDirection( m_sunDirection );
            if ( m_sky->Create( resourceGroup, skyProblem ) &&
                 m_sky->SetSky( GetDrawnSky(), m_atmosphereLuts.IsCreated() ? &m_atmosphereLuts : GUCEF_NULL, skyProblem ) )
            {
                sceneManager->getRootSceneNode()->attachObject( m_sky );
            }
            else
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The sky is not drawn: " << skyProblem );
                OGRE_DELETE m_sky;
                m_sky = GUCEF_NULL;
            }
        }
        // the cloud shadow map of the clouds of the sky, one per process for the sub render states
        if ( GUCEF_NULL != m_sky && MATERIAL::CSceneLookDefinition::CLOUDS_NONE != definition.sky.clouds.kind )
        {
            CORE::CString cloudProblem;
            if ( m_cloudShadowMap.Create( sceneManager, resourceGroup, cloudProblem ) )
            {
                CCloudShadowSubRenderState::SetSharedTexture( m_cloudShadowMap.GetTexture() );
                MarkTerrainMaterialsChanged();
            }
            else
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The clouds cast no shadow: " << cloudProblem );
            }
        }
        CollectSkyMeshes();
        CORE::CString skyLightProblem;
        if ( m_features[ FEATURE_SKY_LIGHT ] && !CreateSkyLight( skyLightProblem ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The sky light is not captured: " << skyLightProblem );

        // the ambient light of the scene: given, or black while the sky light (Update) stands in for it
        m_previousAmbient = sceneManager->getAmbientLight();
        m_isAmbientSet = false;
        ApplySceneAmbient();

        // the material scheme with the look sub render states
        CORE::CString schemeName = SchemeName;
        for ( UInt32 n=2; resolver->HasSchemeSubRenderStates( schemeName ); ++n )
            schemeName = CORE::CString( SchemeName ) + CORE::ToString( n );
        if ( !generator->hasRenderState( schemeName ) )
            generator->createScheme( schemeName );
        GUCEF::vector< Ogre::String > types;
        GetSchemeSubRenderStates( types );
        m_schemeName = schemeName;
        SetSchemeTextures( schemeName );
        resolver->SetSchemeSubRenderStates( schemeName, types );
        MarkTerrainMaterialsChanged();
        m_previousScheme = viewport->getMaterialScheme();
        viewport->setMaterialScheme( schemeName );

        sceneManager->addListener( this );

        // the subsurface scattering pass is the first compositor of the chain: the scene is drawn into its target
        if ( m_features[ FEATURE_SUBSURFACE ] )
        {
            CORE::CString subsurfaceProblem;
            if ( !CreateSubsurface( subsurfaceProblem ) )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The subsurface scattering pass is not in the chain: " << subsurfaceProblem );
        }

        // the bloom of the bloom work goes before the high dynamic range compositor: its output is the scene texture
        if ( compositors.getByName( BloomCompositorName ) )
        {
            m_bloomCompositor = compositors.addCompositor( viewport, BloomCompositorName );
            if ( GUCEF_NULL != m_bloomCompositor )
            {
                m_bloomCompositor->setEnabled( m_features[ FEATURE_BLOOM ] && 0.0f < m_currentSettings.m_bloomIntensity );
                m_bloom.Attach( m_bloomCompositor, &m_currentSettings );
            }
        }
        m_compositor = compositors.addCompositor( viewport, CompositorName );
        if ( GUCEF_NULL == m_compositor || GUCEF_NULL == m_compositor->getTechnique() )
        {
            problem = CORE::CString( "CSceneLook::Create: the compositor " ) + CompositorName + " is not supported by the render system (16 and 32 bit float targets)";
            Destroy();
            return false;
        }
        m_compositor->addListener( this );
        m_compositor->setEnabled( true );
        if ( IsScreenSpaceFeatureOn() )
            CreateScreenSpace();

        // the chain draws the scene texture before it takes the scheme of the viewport into its original scene pass:
        // without this the first frame draws the scene in the default scheme of the render system, without the look
        Ogre::CompositorChain* chain = compositors.getCompositorChain( viewport );
        Ogre::CompositorInstance* originalScene = chain->_getOriginalSceneCompositor();
        if ( GUCEF_NULL != originalScene && GUCEF_NULL != originalScene->getTechnique() )
        {
            originalScene->getTechnique()->getOutputTargetPass()->setMaterialScheme( schemeName );
            chain->_markDirty();
        }

        Ogre::TexturePtr sceneTexture = m_compositor->getTextureInstance( SceneTexture, 0 );
        if ( sceneTexture )
            m_sceneTarget = sceneTexture->getBuffer()->getRenderTarget();

        m_created = true;
        UpdateExposure( 0.0f );
        CExposureSubRenderState::SetSharedExposure( m_exposureScale );
        UpdateSun( 0.0f );
        WriteSharedParameters();
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CSceneLook: Created the look in the material scheme " << m_schemeName
            << ", exposure EV100 " << m_currentEv100 );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CSceneLook::Create: " + CORE::CString( e.getFullDescription() );
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::LoadSourceLut( const CORE::CString& textureName, CORE::CString& problem )
{GUCEF_TRACE;

    if ( textureName.IsNULLOrEmpty() )
    {
        m_gradingLut.ClearSourceLut();
        return true;
    }
    Ogre::Image image;
    try
    {
        image.load( textureName, m_resourceGroup );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CSceneLook: The grading table " + textureName + " cannot be read: " + CORE::CString( e.getDescription() );
        return false;
    }
    const UInt32 size = (UInt32) image.getHeight();
    if ( size < 2 || (UInt32) image.getWidth() != size * size )
    {
        problem = "CSceneLook: The grading table " + textureName + " is not a strip of N slices of N x N texels: " +
                  CORE::ToString( (UInt32) image.getWidth() ) + " x " + CORE::ToString( size );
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
CSceneLook::UpdateGradingTable( CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_lutTexture )
        return false;

    MATERIAL::CLookSettings settings = m_currentSettings;
    if ( !m_features[ FEATURE_TONEMAP ] )
    {
        // the identity: the scene colour clamped to [ 0, 1 ]
        settings = MATERIAL::CLookSettings();
        settings.m_tonemapper = MATERIAL::CLookSettings::TONEMAPPER_NONE;
    }
    if ( m_isGradingBaked && settings.HasSameGrading( m_bakedSettings ) )
        return true;

    if ( settings.m_gradingLutTexture != m_sourceLutTexture || !m_isGradingBaked )
    {
        if ( !LoadSourceLut( settings.m_gradingLutTexture, problem ) )
        {
            // the look without the table of the source
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, problem );
            m_gradingLut.ClearSourceLut();
        }
        m_sourceLutTexture = settings.m_gradingLutTexture;
    }
    if ( !m_gradingLut.Bake( settings, problem ) )
        return false;

    // the display colour, sRGB encoded, as a strip of slices: texel ( b x size + r, g )
    const UInt32 size = MATERIAL::CColourGradingLut::LutSize;
    const MATERIAL::CColourGradingLut::TFloatVector& texels = m_gradingLut.GetTexels();
    TFloatVector strip( (size_t) size * size * size * 4 );
    size_t index = 0;
    for ( UInt32 b=0; b<size; ++b )
    {
        for ( UInt32 g=0; g<size; ++g )
        {
            for ( UInt32 r=0; r<size; ++r )
            {
                const size_t target = ( (size_t) g * size * size + (size_t) b * size + r ) * 4;
                for ( UInt32 c=0; c<3; ++c )
                    strip[ target + c ] = MATH::LinearToSrgb< Float32 >( MATH::Clamp01< Float32 >( texels[ index++ ] ) );
                strip[ target + 3 ] = 1.0f;
            }
        }
    }
    try
    {
        m_lutTexture->getBuffer()->blitFromMemory( Ogre::PixelBox( size * size, size, 1, Ogre::PF_FLOAT32_RGBA, &strip[ 0 ] ) );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CSceneLook: The grading table cannot be uploaded: " + CORE::CString( e.getDescription() );
        return false;
    }
    m_bakedSettings = settings;
    m_isGradingBaked = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::ReadMeteredLog2Luminance( Float32& log2Luminance )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_compositor || !m_hasDrawnFrame )
        return false;
    const bool histogram = MATERIAL::CLookSettings::EXPOSUREMODE_AUTO_HISTOGRAM == m_currentSettings.m_exposureMode;
    Ogre::TexturePtr texture = m_compositor->getTextureInstance( histogram ? LuminanceTexture : AverageLuminanceTexture, 0 );
    if ( !texture )
        return false;
    const UInt32 width = (UInt32) texture->getWidth();
    const UInt32 height = (UInt32) texture->getHeight();
    m_readback.resize( (size_t) width * height * 4 );
    try
    {
        texture->getBuffer()->blitToMemory( Ogre::PixelBox( width, height, 1, Ogre::PF_FLOAT32_RGBA, &m_readback[ 0 ] ) );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The luminance cannot be read back: " << e.getDescription() );
        return false;
    }

    if ( !histogram )
    {
        // red: the weighted sum of log2 luminance, green: the weight, both as means
        if ( !( m_readback[ 1 ] > 0.0f ) )
            return false;
        log2Luminance = m_readback[ 0 ] / m_readback[ 1 ];
        return true;
    }

    // the histogram of the texels, each with its weight; the mean of the log2 luminance between the percentiles
    const UInt32 binCount = (UInt32) ( ( HistogramMaxLog2 - HistogramMinLog2 ) * HistogramBinsPerEv );
    TFloatVector binWeight( binCount, 0.0f );
    TFloatVector binLogSum( binCount, 0.0f );
    Float64 totalWeight = 0.0;
    for ( size_t i=0; i<(size_t) width * height; ++i )
    {
        const Float32 weight = m_readback[ i * 4 + 1 ];
        if ( !( weight > 0.0f ) )
            continue;
        const Float32 value = MATH::Clamp< Float32 >( m_readback[ i * 4 ] / weight, HistogramMinLog2, HistogramMaxLog2 );
        const UInt32 bin = MATH::Clamp< UInt32 >( (UInt32) ( ( value - HistogramMinLog2 ) * HistogramBinsPerEv ), 0, binCount - 1 );
        binWeight[ bin ] += weight;
        binLogSum[ bin ] += weight * value;
        totalWeight += weight;
    }
    if ( !( totalWeight > 0.0 ) )
        return false;
    const Float64 lowPercent = MATH::Clamp< Float64 >( m_currentSettings.m_histogramLowPercent, 0.0, 100.0 );
    const Float64 highPercent = MATH::Clamp< Float64 >( m_currentSettings.m_histogramHighPercent, lowPercent, 100.0 );
    const Float64 low = totalWeight * lowPercent / 100.0;
    const Float64 high = totalWeight * highPercent / 100.0;
    Float64 cumulative = 0.0;
    Float64 sum = 0.0;
    Float64 sumWeight = 0.0;
    Float64 atLow = 0.0;
    bool hasAtLow = false;
    for ( UInt32 bin=0; bin<binCount; ++bin )
    {
        const Float64 weight = binWeight[ bin ];
        if ( !( weight > 0.0 ) )
            continue;
        const Float64 mean = binLogSum[ bin ] / weight;
        if ( !hasAtLow && cumulative + weight >= low )
        {
            atLow = mean;
            hasAtLow = true;
        }
        const Float64 from = cumulative > low ? cumulative : low;
        const Float64 to = cumulative + weight < high ? cumulative + weight : high;
        if ( to > from )
        {
            sum += ( to - from ) * mean;
            sumWeight += to - from;
        }
        cumulative += weight;
    }
    log2Luminance = (Float32) ( sumWeight > 0.0 ? sum / sumWeight : atLow );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::UpdateExposure( Float32 deltaSeconds )
{GUCEF_TRACE;

    const MATERIAL::CLookSettings& settings = m_currentSettings;
    Float32 ev100 = settings.m_exposureEv100;
    Float32 compensation = settings.m_exposureCompensation;

    if ( !m_features[ FEATURE_EXPOSURE ] )
    {
        m_exposureScale = 1.0f;
        m_currentEv100 = UnitScaleEv100();
        return;
    }
    if ( m_hasExposureOverride )
    {
        ev100 = m_exposureOverrideEv100;
        compensation = 0.0f;
    }
    else
    if ( MATERIAL::CLookSettings::EXPOSUREMODE_FIXED == settings.m_exposureMode )
    {
        if ( !m_definition.IsPhysical() )
        {
            // relative units: the colours are exposed by the compensation only (Unity URP and built in post exposure)
            m_exposureScale = Power2( compensation );
            m_currentEv100 = UnitScaleEv100();
            return;
        }
    }
    else
    {
        const Float32 minEv100 = settings.m_exposureMinEv100;
        const Float32 maxEv100 = settings.m_exposureMaxEv100 < minEv100 ? minEv100 : settings.m_exposureMaxEv100;
        if ( !m_hasAutoEv100 )
        {
            m_autoEv100 = MATH::Clamp< Float32 >( settings.m_exposureEv100, minEv100, maxEv100 );
            m_hasAutoEv100 = true;
        }
        Float32 log2Luminance = 0.0f;
        if ( ReadMeteredLog2Luminance( log2Luminance ) && m_drawnExposureScale > 0.0f )
        {
            m_meteredSceneLuminance = Power2( log2Luminance ) / m_drawnExposureScale;
            m_hasMeteredLuminance = true;
            const Float32 target = MATERIAL::CExposureMath::TargetEv100( m_meteredSceneLuminance, minEv100, maxEv100 );
            m_autoEv100 = MATERIAL::CExposureMath::AdaptEv100( m_autoEv100, target, settings.m_adaptationSpeedUp, settings.m_adaptationSpeedDown, deltaSeconds );
        }
        ev100 = m_autoEv100;
    }
    m_currentEv100 = ev100;
    m_exposureScale = MATERIAL::CExposureMath::ExposureScale( ev100, compensation );
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::UpdateVolumeTransforms( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_volumeNodes.size(); ++i )
    {
        if ( GUCEF_NULL == m_volumeNodes[ i ] )
            continue;
        const Ogre::Vector3& position = m_volumeNodes[ i ]->_getDerivedPosition();
        const Ogre::Quaternion& orientation = m_volumeNodes[ i ]->_getDerivedOrientation();
        const Float32 p[ 3 ] = { position.x, position.y, position.z };
        const Float32 q[ 4 ] = { orientation.x, orientation.y, orientation.z, orientation.w };
        m_definition.SetVolumeTransform( (UInt32) i, p, q );
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::Update( Float32 deltaSeconds, Ogre::Camera* camera )
{GUCEF_TRACE;

    if ( !m_created )
        return;

    Float32 cameraPosition[ 3 ] = { 0.0f, 0.0f, 0.0f };
    if ( GUCEF_NULL != camera )
    {
        const Ogre::Vector3& position = camera->getDerivedPosition();
        cameraPosition[ 0 ] = position.x;
        cameraPosition[ 1 ] = position.y;
        cameraPosition[ 2 ] = position.z;
    }

    // WS21c: volume blend, grading table, exposure
    UpdateVolumeTransforms();
    CORE::CString problem;
    MATERIAL::CLookSettings blended;
    if ( m_definition.Blend( cameraPosition, blended, problem ) )
        m_currentSettings = blended;
    else
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The volumes cannot be blended: " << problem );
    if ( !UpdateGradingTable( problem ) )
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The grading table cannot be baked: " << problem );
    UpdateExposure( deltaSeconds );
    CExposureSubRenderState::SetSharedExposure( m_exposureScale );
    // the indirect light scale (1 1 1 1 unless the look overrides it): baked diffuse light, sky light and reflections
    Float32 indirect[ 3 ];
    for ( UInt32 c=0; c<3; ++c )
        indirect[ c ] = m_currentSettings.m_indirectDiffuseColour[ c ] * m_currentSettings.m_indirectDiffuseIntensity;
    CSkyAmbientSubRenderState::SetSharedIndirectScale( indirect, m_currentSettings.m_reflectionIntensity );
    if ( GUCEF_NULL != m_bloomCompositor )
        m_bloomCompositor->setEnabled( m_features[ FEATURE_BLOOM ] && 0.0f < m_currentSettings.m_bloomIntensity );
    m_subsurface.Update();
    m_screenSpace.NoteCamera( camera );
    m_volumetricFog.SetExposureScale( m_exposureScale );
    UpdateScreenSpace();

    // the sun follows its light unless SetSunDirection() turned it
    if ( GUCEF_NULL != m_sun )
    {
        const Ogre::Vector3 towardsSun = -m_sun->getDerivedDirection();
        m_sunDirection[ 0 ] = towardsSun.x;
        m_sunDirection[ 1 ] = towardsSun.y;
        m_sunDirection[ 2 ] = towardsSun.z;
    }

    // the sun colour through the atmosphere, the atmosphere tables, the sky with the wind of its clouds and its light
    m_skyTime += deltaSeconds;
    UpdateSun( cameraPosition[ 1 ] );
    m_cloudTransmittance = 1.0f;
    if ( GUCEF_NULL != m_sky )
    {
        m_sky->SetTime( m_skyTime );
        m_sky->SetCameraPosition( cameraPosition );
        m_cloudTransmittance = m_sky->GetCloudTransmittance( cameraPosition, m_sunDirection );
    }
    if ( IsCloudShadowActive() )
    {
        if ( !m_cloudShadowMap.Update( m_sky, m_sunDirection, problem ) )
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The cloud shadow map is not drawn: " << problem );
    }
    else
    if ( m_cloudShadowMap.IsCreated() )
    {
        m_cloudShadowMap.SwitchOff();
    }
    if ( m_atmosphereLuts.IsCreated() && !m_atmosphereLuts.Update( m_sunDirection, cameraPosition[ 1 ], 0.0f, problem ) )
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The atmosphere tables are not drawn: " << problem );
    UpdateSkyLight( deltaSeconds, cameraPosition );

    // the sky meshes keep their offset from the camera
    for ( size_t i=0; i<m_skyMeshNodes.size(); ++i )
        m_skyMeshNodes[ i ]->_setDerivedPosition( m_skyMeshOffsets[ i ] + Ogre::Vector3( cameraPosition[ 0 ], cameraPosition[ 1 ], cameraPosition[ 2 ] ) );
    WriteSharedParameters();
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::UpdateSun( Float32 cameraAltitude )
{GUCEF_TRACE;

    // the illuminance above the atmosphere: the light colour times its power scale, or white
    Float32 illuminance[ 3 ] = { 1.0f, 1.0f, 1.0f };
    if ( GUCEF_NULL != m_sun )
    {
        for ( UInt32 i=0; i<3; ++i )
            illuminance[ i ] = m_sunSourceDiffuse[ i ] * m_sunSourcePower;
    }
    for ( UInt32 i=0; i<3; ++i )
        m_sunIlluminance[ i ] = illuminance[ i ];
    if ( GUCEF_NULL != m_sky )
    {
        m_sky->SetSunDirection( m_sunDirection );
        m_sky->SetSunIlluminance( m_sunIlluminance );
    }

    // the light of the sun reaches the ground through the atmosphere
    if ( GUCEF_NULL == m_sun || !m_atmosphereLuts.IsCreated() )
        return;
    const Float32 elevation = (Float32) asin( m_sunDirection[ 1 ] < -1.0f ? -1.0f : ( m_sunDirection[ 1 ] > 1.0f ? 1.0f : m_sunDirection[ 1 ] ) );
    Float32 diffuse[ 3 ];
    Float32 specular[ 3 ];
    CORE::CString problem;
    if ( MATERIAL::CAtmosphereModel::SunColour( m_atmosphereLuts.GetAtmosphere(), cameraAltitude, elevation, m_sunSourceDiffuse, diffuse, problem ) &&
         MATERIAL::CAtmosphereModel::SunColour( m_atmosphereLuts.GetAtmosphere(), cameraAltitude, elevation, m_sunSourceSpecular, specular, problem ) )
    {
        m_sun->setDiffuseColour( diffuse[ 0 ], diffuse[ 1 ], diffuse[ 2 ] );
        m_sun->setSpecularColour( specular[ 0 ], specular[ 1 ], specular[ 2 ] );
        m_isSunColourChanged = true;
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::WriteSharedParameters( void )
{GUCEF_TRACE;

    MATERIAL::CSceneLookDefinition::SFog fog = m_definition.fog;
    if ( !m_features[ FEATURE_FOG ] || IsVolumetricFogActive() )
        fog.mode = MATERIAL::CSceneLookDefinition::FOGMODE_NONE;
    CHeightFogSubRenderState::SetSharedFog( fog );
    CHeightFogSubRenderState::SetSharedSun( m_sunDirection, m_sunIlluminance, m_cloudTransmittance );
    const bool hasAerialPerspective = m_atmosphereLuts.IsCreated() && 0.0f < m_definition.sky.aerialPerspectiveScale;
    CHeightFogSubRenderState::SetSharedAerialPerspective( hasAerialPerspective, m_atmosphereLuts.GetAerialPerspectiveDistance(),
                                                          m_definition.sky.aerialPerspectiveStart, m_definition.sky.aerialPerspectiveScale );
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::CollectSkyMeshes( void )
{GUCEF_TRACE;

    m_skyMeshNodes.clear();
    m_skyMeshOffsets.clear();
    m_skyMeshEntities.clear();
    m_skyMeshQueues.clear();
    if ( GUCEF_NULL == m_sceneManager )
        return;
    TSceneNodeVector pending;
    pending.push_back( m_sceneManager->getRootSceneNode() );
    while ( !pending.empty() )
    {
        Ogre::SceneNode* node = pending.back();
        pending.pop_back();
        const Ogre::Node::ChildNodeMap& children = node->getChildren();
        for ( size_t c=0; c<children.size(); ++c )
            pending.push_back( static_cast< Ogre::SceneNode* >( children[ c ] ) );
        if ( !GetUserDataFlag( node->getUserObjectBindings(), "skyMesh", false ) )
            continue;
        m_skyMeshNodes.push_back( node );
        m_skyMeshOffsets.push_back( node->_getDerivedPosition() );
        const Ogre::SceneNode::ObjectMap& objects = node->getAttachedObjects();
        for ( size_t o=0; o<objects.size(); ++o )
        {
            if ( objects[ o ]->getMovableType() != "Entity" )
                continue;
            m_skyMeshEntities.push_back( objects[ o ] );
            m_skyMeshQueues.push_back( objects[ o ]->getRenderQueueGroup() );
            objects[ o ]->setRenderQueueGroup( (Ogre::uint8) Ogre::RENDER_QUEUE_SKIES_EARLY );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::AttachToScheme( const CORE::CString& schemeName, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_created )
    {
        problem = "CSceneLook::AttachToScheme: the look is not created";
        return false;
    }
    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    COgreShaderTechniqueResolver* resolver = COgreGlobal::Instance()->GetRootSetup().GetShaderTechniqueResolver();
    if ( GUCEF_NULL == generator || GUCEF_NULL == resolver )
    {
        problem = "CSceneLook::AttachToScheme: the run time shader system is not started";
        return false;
    }
    if ( schemeName.IsNULLOrEmpty() || schemeName == m_schemeName )
    {
        problem = "CSceneLook::AttachToScheme: the scheme \"" + schemeName + "\" is empty or the scheme of the look itself";
        return false;
    }
    try
    {
        if ( !generator->hasRenderState( schemeName ) )
            generator->createScheme( schemeName );
        GUCEF::vector< Ogre::String > types;
        GetSchemeSubRenderStates( types );
        SetSchemeTextures( schemeName );
        resolver->SetSchemeSubRenderStates( schemeName, types );
        MarkTerrainMaterialsChanged();
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CSceneLook::AttachToScheme: " + CORE::CString( e.getFullDescription() );
        return false;
    }
    for ( size_t i=0; i<m_attachedSchemes.size(); ++i )
    {
        if ( m_attachedSchemes[ i ] == schemeName )
            return true;
    }
    m_attachedSchemes.push_back( schemeName );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::SetExposureOverride( Float32 ev100 )
{GUCEF_TRACE;

    m_exposureOverrideEv100 = ev100;
    m_hasExposureOverride = true;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::ClearExposureOverride( void )
{GUCEF_TRACE;

    m_hasExposureOverride = false;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::TurnSun( const Float32 direction[ 3 ] )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sun || GUCEF_NULL == m_sun->getParentSceneNode() )
        return;
    // the light shines along the -Z axis of its node: turn that axis to point away from the sun
    const Ogre::Vector3 shining( -direction[ 0 ], -direction[ 1 ], -direction[ 2 ] );
    const Ogre::Quaternion orientation = Ogre::Vector3::NEGATIVE_UNIT_Z.getRotationTo( shining, Ogre::Vector3::UNIT_Y );
    m_sun->getParentSceneNode()->_setDerivedOrientation( orientation );
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::SetSunDirection( const Float32 direction[ 3 ] )
{GUCEF_TRACE;

    const MATH::TFloat64Vector3D given( direction[ 0 ], direction[ 1 ], direction[ 2 ] );
    MATH::TFloat64Vector3D unit;
    if ( !given.TryNormalize( unit, 0.0 ) )
        return;
    m_sunDirection[ 0 ] = (Float32) unit.x;
    m_sunDirection[ 1 ] = (Float32) unit.y;
    m_sunDirection[ 2 ] = (Float32) unit.z;
    TurnSun( m_sunDirection );
    if ( GUCEF_NULL != m_sky )
        m_sky->SetSunDirection( m_sunDirection );
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::SetTimeOfDay( Float32 hours, Float32 latitudeDegrees, UInt32 dayOfYear, Float32 northAzimuth, CORE::CString& problem )
{GUCEF_TRACE;

    Float32 elevation = 0.0f;
    Float32 azimuth = 0.0f;
    if ( !MATERIAL::CAtmosphereModel::SolarPosition( hours, latitudeDegrees, dayOfYear, elevation, azimuth, problem ) )
        return false;
    Float32 direction[ 3 ];
    DirectionFromSolarAngles( elevation, azimuth, northAzimuth, direction );
    SetSunDirection( direction );
    return true;
}

/*-------------------------------------------------------------------------*/

MATERIAL::CSceneLookDefinition::SSky
CSceneLook::GetDrawnSky( void ) const
{GUCEF_TRACE;

    MATERIAL::CSceneLookDefinition::SSky sky = m_definition.sky;
    if ( !m_features[ FEATURE_CLOUDS ] )
        sky.clouds.kind = MATERIAL::CSceneLookDefinition::CLOUDS_NONE;
    return sky;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::Enable( EFeature feature, bool enabled )
{GUCEF_TRACE;

    if ( (UInt32) feature >= (UInt32) FEATURE_COUNT || m_features[ feature ] == enabled )
        return;
    m_features[ feature ] = enabled;

    if ( FEATURE_CLOUDS == feature && m_created && GUCEF_NULL != m_sky )
    {
        CORE::CString problem;
        if ( !m_sky->SetSky( GetDrawnSky(), m_atmosphereLuts.IsCreated() ? &m_atmosphereLuts : GUCEF_NULL, problem ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The clouds cannot be switched: " << problem );
    }

    if ( FEATURE_SKY_LIGHT == feature && m_created )
    {
        CORE::CString problem;
        if ( enabled && !m_skyLight.IsCreated() && !CreateSkyLight( problem ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The sky light is not captured: " << problem );
        ApplySceneAmbient();
    }

    if ( FEATURE_CLOUDS == feature && m_created && m_cloudShadowMap.IsCreated() )
    {
        if ( !enabled )
            m_cloudShadowMap.SwitchOff();
        MarkTerrainMaterialsChanged();
    }

    if ( FEATURE_SUBSURFACE == feature && m_created )
    {
        CORE::CString problem;
        if ( enabled && !m_subsurface.IsCreated() && !CreateSubsurface( problem ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The subsurface scattering pass is not in the chain: " << problem );
        m_subsurface.SetEnabled( enabled );
        if ( !m_screenSpace.MoveCaptureToFront( problem ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The capture of the screen space effects is not first in the chain: " << problem );
    }

    if ( ( FEATURE_AMBIENT_OCCLUSION == feature || FEATURE_REFLECTIONS == feature || FEATURE_DEPTH_OF_FIELD == feature ||
           FEATURE_MOTION_BLUR == feature || FEATURE_VOLUMETRIC_FOG == feature ) && m_created )
    {
        if ( enabled && IsScreenSpaceFeatureOn() )
            CreateScreenSpace();
        UpdateScreenSpace();
        WriteSharedParameters();
    }

    if ( ( FEATURE_FOG == feature || FEATURE_SKY_LIGHT == feature || FEATURE_CLOUDS == feature ) && m_created )
    {
        // the fog or sky light sub render states go in or out of the materials of the look schemes
        ApplySchemeSubRenderStates();
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::SetSchemeTextures( const Ogre::String& schemeName )
{GUCEF_TRACE;

    CHeightFogSubRenderState::SetAerialPerspectiveTexture( schemeName, m_atmosphereLuts.IsCreated() ? m_atmosphereLuts.GetAerialPerspectiveAtlas() : Ogre::TexturePtr() );
    CSkyReflectionSubRenderState::SetEnvironmentTexture( schemeName, IsSkyLightActive() ? m_skyLight.GetCubeTexture() : Ogre::TexturePtr() );
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::ApplySchemeSubRenderStates( void )
{GUCEF_TRACE;

    COgreShaderTechniqueResolver* resolver = COgreGlobal::Instance()->GetRootSetup().GetShaderTechniqueResolver();
    if ( GUCEF_NULL == resolver || m_schemeName.IsNULLOrEmpty() )
        return;
    GUCEF::vector< Ogre::String > types;
    GetSchemeSubRenderStates( types );
    SetSchemeTextures( m_schemeName );
    resolver->SetSchemeSubRenderStates( m_schemeName, types );
    for ( size_t i=0; i<m_attachedSchemes.size(); ++i )
    {
        SetSchemeTextures( m_attachedSchemes[ i ] );
        resolver->SetSchemeSubRenderStates( m_attachedSchemes[ i ], types );
    }
    if ( m_subsurface.IsCreated() )
        ApplySubsurfaceScheme();
    // the terrain materials have the techniques of the look schemes in them (CGupTerrainMaterialGenerator)
    MarkTerrainMaterialsChanged();
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::CreateSubsurface( CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_subsurface.IsCreated() )
        return true;
    if ( !CSubsurfaceCompositor::IsSupported() )
    {
        problem = "the render system has no float textures with two colour outputs, or the data of the subsurface pass is not loaded";
        return false;
    }
    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    COgreShaderTechniqueResolver* resolver = COgreGlobal::Instance()->GetRootSetup().GetShaderTechniqueResolver();
    if ( GUCEF_NULL == generator || GUCEF_NULL == resolver || GUCEF_NULL == m_viewport )
    {
        problem = "the run time shader system is not started";
        return false;
    }
    try
    {
        m_subsurfaceScheme = m_schemeName + "/Subsurface";
        if ( !generator->hasRenderState( m_subsurfaceScheme ) )
            generator->createScheme( m_subsurfaceScheme );
        ApplySubsurfaceScheme();
        if ( m_subsurface.Create( m_viewport, m_resourceGroup, m_subsurfaceScheme, problem ) )
            return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = CORE::CString( e.getFullDescription() );
    }
    resolver->ClearSchemeSubRenderStates( m_subsurfaceScheme );
    m_subsurfaceScheme.Clear();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::ApplySubsurfaceScheme( void )
{GUCEF_TRACE;

    COgreShaderTechniqueResolver* resolver = COgreGlobal::Instance()->GetRootSetup().GetShaderTechniqueResolver();
    if ( GUCEF_NULL == resolver || m_subsurfaceScheme.IsNULLOrEmpty() )
        return;
    GUCEF::vector< Ogre::String > types;
    GetSchemeSubRenderStates( types );
    types.push_back( CSubsurfaceSchemeSubRenderState::GetTypeName() );
    SetSchemeTextures( m_subsurfaceScheme );
    resolver->SetSchemeSubRenderStates( m_subsurfaceScheme, types );
    MarkTerrainMaterialsChanged();
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::IsScreenSpaceFeatureOn( void ) const
{GUCEF_TRACE;

    const MATERIAL::CScreenSpaceSettings& values = m_definition.screenSpace;
    return ( m_features[ FEATURE_AMBIENT_OCCLUSION ] && values.IsAmbientOcclusionOn() ) || ( m_features[ FEATURE_REFLECTIONS ] && values.IsReflectionOn() ) ||
           ( m_features[ FEATURE_DEPTH_OF_FIELD ] && values.IsDepthOfFieldOn() ) || ( m_features[ FEATURE_MOTION_BLUR ] && values.IsMotionBlurOn() ) ||
           ( m_features[ FEATURE_VOLUMETRIC_FOG ] && m_definition.volumetricFog.IsOn() );
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::CreateScreenSpace( void )
{GUCEF_TRACE;

    if ( m_screenSpace.IsCreated() )
        return;
    CORE::CString problem;
    // the effects go in front of the bloom compositor, else in front of the high dynamic range compositor
    const CORE::CString before = GUCEF_NULL != m_bloomCompositor ? CORE::CString( BloomCompositorName ) : CORE::CString( CompositorName );
    if ( !CScreenSpaceCompositor::IsSupported() )
    {
        if ( m_definition.screenSpace.IsAmbientOcclusionOn() || m_definition.screenSpace.IsReflectionOn() || m_definition.screenSpace.IsDepthOfFieldOn() ||
             m_definition.screenSpace.IsMotionBlurOn() || m_definition.volumetricFog.IsOn() )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The screen space effects and the volumetric fog are not in the chain: the render system has no depth texture next to a float colour texture, or the data is not loaded" );
        return;
    }
    if ( !m_screenSpace.Create( m_viewport, m_resourceGroup, before, problem ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The screen space effects are not in the chain: " << problem );
        return;
    }
    if ( !m_screenSpace.MoveCaptureToFront( problem ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The capture of the screen space effects is not first in the chain: " << problem );
    if ( !m_volumetricFog.Create( m_viewport, m_definition.volumetricFog, &m_screenSpace, CScreenSpaceCompositor::GetEffectCompositorName( CScreenSpaceCompositor::EFFECT_DEPTH_OF_FIELD ), problem ) )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The volumetric fog is not in the chain: " << problem );
    m_screenSpace.SetSettings( m_definition.screenSpace );
    UpdateScreenSpace();
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::UpdateScreenSpace( void )
{GUCEF_TRACE;

    m_screenSpace.SetEnabled( CScreenSpaceCompositor::EFFECT_AMBIENT_OCCLUSION, m_features[ FEATURE_AMBIENT_OCCLUSION ] );
    m_screenSpace.SetEnabled( CScreenSpaceCompositor::EFFECT_REFLECTIONS, m_features[ FEATURE_REFLECTIONS ] );
    m_screenSpace.SetEnabled( CScreenSpaceCompositor::EFFECT_DEPTH_OF_FIELD, m_features[ FEATURE_DEPTH_OF_FIELD ] );
    m_screenSpace.SetEnabled( CScreenSpaceCompositor::EFFECT_MOTION_BLUR, m_features[ FEATURE_MOTION_BLUR ] );
    m_volumetricFog.SetEnabled( m_features[ FEATURE_VOLUMETRIC_FOG ] );

    // the surfaces that read the occlusion of the scene behind them
    const MATERIAL::CScreenSpaceSettings& settings = m_definition.screenSpace;
    CSceneTextureCompositor::SetSharedOcclusion( settings.m_aoRadius, settings.m_aoFalloffRange, settings.m_aoFinalPower,
                                                 m_features[ FEATURE_AMBIENT_OCCLUSION ] && m_screenSpace.IsCreated() ? settings.m_aoIntensity : 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::SetScreenSpaceSettings( const MATERIAL::CScreenSpaceSettings& screenSpace, const MATERIAL::CVolumetricFogSettings& volumetricFog, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !screenSpace.Validate( problem ) || !volumetricFog.Validate( problem ) )
        return false;
    m_definition.screenSpace = screenSpace;
    m_definition.volumetricFog = volumetricFog;
    if ( m_created && IsScreenSpaceFeatureOn() )
        CreateScreenSpace();
    if ( !m_created || !m_screenSpace.IsCreated() )
        return true;
    m_screenSpace.SetSettings( screenSpace );
    if ( m_volumetricFog.IsCreated() )
    {
        if ( !m_volumetricFog.SetSettings( volumetricFog, problem ) )
            return false;
    }
    else if ( volumetricFog.IsOn() && !m_volumetricFog.Create( m_viewport, volumetricFog, &m_screenSpace, CScreenSpaceCompositor::GetEffectCompositorName( CScreenSpaceCompositor::EFFECT_DEPTH_OF_FIELD ), problem ) )
        return false;
    UpdateScreenSpace();
    WriteSharedParameters();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::IsScreenSpaceEffectActive( CScreenSpaceCompositor::EEffect effect ) const
{GUCEF_TRACE;

    return m_created && m_screenSpace.IsRunning( effect );
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::IsVolumetricFogActive( void ) const
{GUCEF_TRACE;

    return m_created && m_volumetricFog.IsRunning();
}

/*-------------------------------------------------------------------------*/

const CScreenSpaceCompositor&
CSceneLook::GetScreenSpaceCompositor( void ) const
{GUCEF_TRACE;

    return m_screenSpace;
}

/*-------------------------------------------------------------------------*/

const CVolumetricFogCompositor&
CSceneLook::GetVolumetricFogCompositor( void ) const
{GUCEF_TRACE;

    return m_volumetricFog;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::IsSubsurfaceActive( void ) const
{GUCEF_TRACE;

    return m_created && m_features[ FEATURE_SUBSURFACE ] && m_subsurface.IsCreated() && m_subsurface.IsEnabled();
}

/*-------------------------------------------------------------------------*/

const CSubsurfaceCompositor&
CSceneLook::GetSubsurfaceCompositor( void ) const
{GUCEF_TRACE;

    return m_subsurface;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::GetSubsurfaceRefusals( CSubsurfaceCompositor::TRefusedMaterialVector& refused ) const
{GUCEF_TRACE;

    CSubsurfaceCompositor::GetRefusedMaterials( refused );
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::IsSkyLightActive( void ) const
{GUCEF_TRACE;

    return m_features[ FEATURE_SKY_LIGHT ] && m_skyLight.IsCreated();
}

/*-------------------------------------------------------------------------*/

const CSkyRenderable*
CSceneLook::GetSky( void ) const
{GUCEF_TRACE;

    return m_sky;
}

/*-------------------------------------------------------------------------*/

const CCloudShadowMap&
CSceneLook::GetCloudShadowMap( void ) const
{GUCEF_TRACE;

    return m_cloudShadowMap;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::IsCloudShadowActive( void ) const
{GUCEF_TRACE;

    return m_features[ FEATURE_CLOUDS ] && m_cloudShadowMap.IsCreated() && GUCEF_NULL != m_sky;
}

/*-------------------------------------------------------------------------*/

const CSkyLightCapture&
CSceneLook::GetSkyLightCapture( void ) const
{GUCEF_TRACE;

    return m_skyLight;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::ApplySceneAmbient( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return;
    // Ogre's lighting adds the ambient light of the scene; the sky light states add the sky instead of it
    if ( IsSkyLightActive() )
    {
        m_sceneManager->setAmbientLight( Ogre::ColourValue::Black );
        m_isAmbientSet = true;
        return;
    }
    const MATERIAL::CSceneLookDefinition::SAmbient& ambient = m_definition.ambient;
    if ( ambient.hasAmbient && !ambient.fromSky )
    {
        m_sceneManager->setAmbientLight( Ogre::ColourValue( ambient.colour[ 0 ], ambient.colour[ 1 ], ambient.colour[ 2 ] ) );
        m_isAmbientSet = true;
        return;
    }
    if ( m_isAmbientSet )
    {
        m_sceneManager->setAmbientLight( m_previousAmbient );
        m_isAmbientSet = false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::CreateSkyLight( CORE::CString& problem )
{GUCEF_TRACE;

    const MATERIAL::CSceneLookDefinition::SSky& sky = m_definition.sky;
    const bool hasCube = !sky.skyLightCubemap.IsNULLOrEmpty();
    if ( !sky.ambientFromSky && !m_definition.ambient.fromSky && !hasCube )
        return true;
    if ( !hasCube && ( GUCEF_NULL == m_sky || !m_sky->IsDrawn() ) )
    {
        problem = "the sky light comes from the sky as drawn and there is no sky";
        return false;
    }
    if ( hasCube && GUCEF_NULL == m_skyLightSource )
    {
        // the cube drawn as a cube sky: the rotation and the orientation of the faces are those of a cube sky
        MATERIAL::CSceneLookDefinition::SSky cubeSky;
        cubeSky.kind = "cubemap";
        cubeSky.texture = sky.skyLightCubemap;
        cubeSky.textureRotation = sky.skyLightCubemapAngle;
        cubeSky.textureIntensity = 1.0f;
        cubeSky.intensity = 1.0f;
        cubeSky.starsBrightness = 0.0f;
        cubeSky.sunDiscLuminanceScale = 0.0f;
        cubeSky.lowerHemisphereBlack = sky.lowerHemisphereBlack;
        for ( UInt32 c=0; c<3; ++c )
            cubeSky.lowerHemisphereColour[ c ] = sky.lowerHemisphereColour[ c ];
        static UInt32 sourceCounter = 0;
        m_skyLightSource = OGRE_NEW CSkyRenderable( "GucefSceneLook/SkyLightCube" + CORE::ToString( ++sourceCounter ) );
        if ( !m_skyLightSource->Create( m_resourceGroup, problem ) || !m_skyLightSource->SetSky( cubeSky, GUCEF_NULL, problem ) )
        {
            m_skyLightSource->Destroy();
            OGRE_DELETE m_skyLightSource;
            m_skyLightSource = GUCEF_NULL;
            return false;
        }
    }
    if ( !m_skyLight.Create( m_sceneManager, m_resourceGroup, problem ) )
        return false;
    m_skyLight.SetRecaptureThresholds( sky.skyLightRecaptureAngle, sky.skyLightRecaptureInterval );
    CSkyAmbientSubRenderState::ClearSharedSkyLight();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::UpdateSkyLight( Float32 deltaSeconds, const Float32 cameraPosition[ 3 ] )
{GUCEF_TRACE;

    if ( !m_skyLight.IsCreated() )
        return;
    CSkyRenderable* source = GUCEF_NULL != m_skyLightSource ? m_skyLightSource : m_sky;
    if ( GUCEF_NULL == source )
        return;
    // a sky light cube does not change with the sun
    const Float32 up[ 3 ] = { 0.0f, 1.0f, 0.0f };
    const Float32* sunDirection = GUCEF_NULL != m_skyLightSource ? up : m_sunDirection;
    const UInt32 revision = GUCEF_NULL != m_skyLightSource ? 0 : m_atmosphereLuts.GetRevision();
    m_skyLight.AdvanceTime( deltaSeconds );
    if ( !m_skyLight.NeedsCapture( sunDirection, revision ) )
        return;
    CORE::CString problem;
    MATH::CSphericalHarmonicsL2 harmonics;
    if ( !m_skyLight.Capture( *source, cameraPosition, sunDirection, revision, problem ) || !m_skyLight.GetRadianceHarmonics( harmonics ) )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The sky light is not captured: " << problem );
        return;
    }
    const Float32 intensity = m_definition.sky.skyLightIntensity;
    CSkyAmbientSubRenderState::SetSharedSkyLight( harmonics, intensity, intensity );
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::IsEnabled( EFeature feature ) const
{GUCEF_TRACE;

    if ( (UInt32) feature < (UInt32) FEATURE_COUNT )
        return m_features[ feature ];
    return false;
}

/*-------------------------------------------------------------------------*/

Float32
CSceneLook::GetCurrentEv100( void ) const
{GUCEF_TRACE;

    return m_currentEv100;
}

/*-------------------------------------------------------------------------*/

Float32
CSceneLook::GetCurrentExposureScale( void ) const
{GUCEF_TRACE;

    return m_exposureScale;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::GetMeteredSceneLuminance( Float32& luminance ) const
{GUCEF_TRACE;

    if ( !m_hasMeteredLuminance )
        return false;
    luminance = m_meteredSceneLuminance;
    return true;
}

/*-------------------------------------------------------------------------*/

const MATERIAL::CLookSettings&
CSceneLook::GetCurrentSettings( void ) const
{GUCEF_TRACE;

    return m_currentSettings;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSceneLook::GetSchemeName( void ) const
{GUCEF_TRACE;

    return m_schemeName;
}

/*-------------------------------------------------------------------------*/

Ogre::Light*
CSceneLook::GetSunLight( void ) const
{GUCEF_TRACE;

    return m_sun;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::preFindVisibleObjects( Ogre::SceneManager* source                       ,
                                   Ogre::SceneManager::IlluminationRenderStage irs  ,
                                   Ogre::Viewport* viewport                         )
{GUCEF_TRACE;

    if ( !m_created || GUCEF_NULL == viewport )
        return;
    // the scene of this look: the viewport itself, or the scene target of its compositor
    if ( viewport != m_viewport && ( GUCEF_NULL == m_sceneTarget || viewport->getTarget() != m_sceneTarget ) &&
         ( !m_subsurface.IsCreated() || ( viewport->getTarget() != m_subsurface.GetSceneTarget() && viewport->getTarget() != m_subsurface.GetBufferTarget() ) ) &&
         ( GUCEF_NULL == m_screenSpace.GetSceneTarget() || viewport->getTarget() != m_screenSpace.GetSceneTarget() ) )
        return;
    CExposureSubRenderState::SetSharedExposure( m_exposureScale );
    WriteSharedParameters();
    m_drawnExposureScale = m_exposureScale;
    m_hasDrawnFrame = true;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::notifyMaterialSetup( Ogre::uint32 passId, Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    if ( TonemapPassId != passId || !material || 0 == material->getNumTechniques() || 0 == material->getTechnique( 0 )->getNumPasses() )
        return;
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    if ( 1 < pass->getNumTextureUnitStates() && m_lutTexture )
        pass->getTextureUnitState( 1 )->setTexture( m_lutTexture );

    // GLSL before 4.2 has no binding of a sampler in the source: the units are set as constants, which the other
    // languages do not have
    Ogre::GpuProgramParametersSharedPtr parameters = GetFragmentParameters( material );
    if ( parameters )
    {
        try
        {
            parameters->setNamedConstant( "sceneTex", (int) 0 );
            parameters->setNamedConstant( "lutTex", (int) 1 );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The texture units of the tonemap pass cannot be set: " << e.getDescription() );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::notifyMaterialRender( Ogre::uint32 passId, Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    Ogre::GpuProgramParametersSharedPtr parameters = GetFragmentParameters( material );
    if ( !parameters )
        return;
    try
    {
        if ( TonemapPassId == passId )
        {
            parameters->setNamedConstant( "lutParams", Ogre::Vector4( (Ogre::Real) MATERIAL::CColourGradingLut::LutSize, MATERIAL::CColourGradingLut::ShaperMinEv,
                                                                      MATERIAL::CColourGradingLut::ShaperMaxEv, m_isSrgbTarget ? 0.0f : 1.0f ) );
            const bool vignette = m_features[ FEATURE_VIGNETTE ] && 0.0f < m_currentSettings.m_vignetteIntensity;
            parameters->setNamedConstant( "vignetteParams", Ogre::Vector4( vignette ? m_currentSettings.m_vignetteIntensity * 3.0f : 0.0f,
                                                                           m_currentSettings.m_vignetteSmoothness * 5.0f, 0.0f, 0.0f ) );
            parameters->setNamedConstant( "vignetteColour", Ogre::Vector4( m_currentSettings.m_vignetteColour[ 0 ], m_currentSettings.m_vignetteColour[ 1 ],
                                                                           m_currentSettings.m_vignetteColour[ 2 ], 1.0f ) );
        }
        else
        if ( LuminancePassId == passId )
        {
            parameters->setNamedConstant( "meterParams", Ogre::Vector4( m_currentSettings.m_centreWeighted ? 1.0f : 0.0f, 0.0f, 0.0f, 0.0f ) );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLook: The parameters of compositor pass " << (UInt32) passId << " cannot be set: " << e.getDescription() );
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::Destroy( void )
{GUCEF_TRACE;

    // what the look changed in the scene
    const Float32 one[ 3 ] = { 1.0f, 1.0f, 1.0f };
    CSkyAmbientSubRenderState::SetSharedIndirectScale( one, 1.0f );
    if ( GUCEF_NULL != m_sun && m_isSunColourChanged )
    {
        m_sun->setDiffuseColour( m_sunSourceDiffuse[ 0 ], m_sunSourceDiffuse[ 1 ], m_sunSourceDiffuse[ 2 ] );
        m_sun->setSpecularColour( m_sunSourceSpecular[ 0 ], m_sunSourceSpecular[ 1 ], m_sunSourceSpecular[ 2 ] );
    }
    m_isSunColourChanged = false;
    if ( GUCEF_NULL != m_sceneManager && m_isAmbientSet )
        m_sceneManager->setAmbientLight( m_previousAmbient );
    m_isAmbientSet = false;
    for ( size_t i=0; i<m_skyMeshNodes.size(); ++i )
        m_skyMeshNodes[ i ]->_setDerivedPosition( m_skyMeshOffsets[ i ] );
    for ( size_t i=0; i<m_skyMeshEntities.size(); ++i )
        m_skyMeshEntities[ i ]->setRenderQueueGroup( m_skyMeshQueues[ i ] );
    m_skyMeshNodes.clear();
    m_skyMeshOffsets.clear();
    m_skyMeshEntities.clear();
    m_skyMeshQueues.clear();
    if ( !m_schemeName.IsNULLOrEmpty() )
    {
        CHeightFogSubRenderState::SetAerialPerspectiveTexture( m_schemeName, Ogre::TexturePtr() );
        for ( size_t i=0; i<m_attachedSchemes.size(); ++i )
            CHeightFogSubRenderState::SetAerialPerspectiveTexture( m_attachedSchemes[ i ], Ogre::TexturePtr() );
        CHeightFogSubRenderState::SetSharedFog( MATERIAL::CSceneLookDefinition::SFog() );
        CHeightFogSubRenderState::SetSharedAerialPerspective( false, 1.0f, 0.0f, 1.0f );
        CSkyReflectionSubRenderState::SetEnvironmentTexture( m_schemeName, Ogre::TexturePtr() );
        if ( !m_subsurfaceScheme.IsNULLOrEmpty() )
        {
            CHeightFogSubRenderState::SetAerialPerspectiveTexture( m_subsurfaceScheme, Ogre::TexturePtr() );
            CSkyReflectionSubRenderState::SetEnvironmentTexture( m_subsurfaceScheme, Ogre::TexturePtr() );
        }
        for ( size_t i=0; i<m_attachedSchemes.size(); ++i )
            CSkyReflectionSubRenderState::SetEnvironmentTexture( m_attachedSchemes[ i ], Ogre::TexturePtr() );
        if ( m_skyLight.IsCreated() )
            CSkyAmbientSubRenderState::ClearSharedSkyLight();
    }

    if ( m_cloudShadowMap.IsCreated() )
    {
        if ( CCloudShadowSubRenderState::GetSharedTexture() == m_cloudShadowMap.GetTexture() )
            CCloudShadowSubRenderState::SetSharedTexture( Ogre::TexturePtr() );
        m_cloudShadowMap.Destroy();
        MarkTerrainMaterialsChanged();
    }
    m_skyLight.Destroy();
    if ( GUCEF_NULL != m_skyLightSource )
    {
        m_skyLightSource->Destroy();
        OGRE_DELETE m_skyLightSource;
        m_skyLightSource = GUCEF_NULL;
    }
    if ( GUCEF_NULL != m_sky )
    {
        if ( m_sky->isAttached() )
            m_sky->detachFromParent();
        m_sky->Destroy();
        OGRE_DELETE m_sky;
        m_sky = GUCEF_NULL;
    }
    m_atmosphereLuts.Destroy();

    Ogre::CompositorManager* compositors = Ogre::CompositorManager::getSingletonPtr();
    if ( GUCEF_NULL != m_compositor )
    {
        m_compositor->removeListener( this );
        if ( GUCEF_NULL != compositors && GUCEF_NULL != m_viewport )
            compositors->removeCompositor( m_viewport, CompositorName );
        m_compositor = GUCEF_NULL;
    }
    m_volumetricFog.Destroy();
    m_screenSpace.Destroy();
    CSceneTextureCompositor::SetSharedOcclusion( 0.0f, 0.0f, 1.0f, 0.0f );
    m_subsurface.Destroy();
    if ( GUCEF_NULL != m_bloomCompositor )
    {
        if ( GUCEF_NULL != compositors && GUCEF_NULL != m_viewport )
            compositors->removeCompositor( m_viewport, BloomCompositorName );
        m_bloomCompositor = GUCEF_NULL;
    }
    if ( GUCEF_NULL != compositors && GUCEF_NULL != m_viewport && compositors->hasCompositorChain( m_viewport ) &&
         compositors->getCompositorChain( m_viewport )->getCompositorInstances().empty() )
    {
        compositors->removeCompositorChain( m_viewport );
    }
    m_sceneTarget = GUCEF_NULL;

    if ( GUCEF_NULL != m_sceneManager )
        m_sceneManager->removeListener( this );

    COgreShaderTechniqueResolver* resolver = COgreGlobal::Instance()->GetRootSetup().GetShaderTechniqueResolver();
    if ( GUCEF_NULL != resolver )
    {
        if ( !m_schemeName.IsNULLOrEmpty() )
            resolver->ClearSchemeSubRenderStates( m_schemeName );
        for ( size_t i=0; i<m_attachedSchemes.size(); ++i )
            resolver->ClearSchemeSubRenderStates( m_attachedSchemes[ i ] );
        if ( !m_subsurfaceScheme.IsNULLOrEmpty() )
            resolver->ClearSchemeSubRenderStates( m_subsurfaceScheme );
        MarkTerrainMaterialsChanged();
    }
    if ( GUCEF_NULL != m_viewport && !m_schemeName.IsNULLOrEmpty() && m_viewport->getMaterialScheme() == m_schemeName.STL_String() )
        m_viewport->setMaterialScheme( m_previousScheme );
    m_attachedSchemes.clear();
    m_subsurfaceScheme.Clear();
    m_schemeName.Clear();

    if ( m_lutTexture && GUCEF_NULL != Ogre::TextureManager::getSingletonPtr() )
        Ogre::TextureManager::getSingleton().remove( m_lutTexture );
    m_lutTexture.reset();

    m_sun = GUCEF_NULL;
    m_volumeNodes.clear();
    m_sceneManager = GUCEF_NULL;
    m_viewport = GUCEF_NULL;
    m_isGradingBaked = false;
    m_sourceLutTexture.Clear();
    m_hasAutoEv100 = false;
    m_hasDrawnFrame = false;
    m_hasMeteredLuminance = false;
    m_exposureScale = 1.0f;
    m_drawnExposureScale = 1.0f;
    m_created = false;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::IsCreated( void ) const
{GUCEF_TRACE;

    return m_created;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
