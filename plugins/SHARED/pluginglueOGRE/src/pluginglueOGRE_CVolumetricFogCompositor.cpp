/*
 *  pluginglueOGRE: the froxel volumetric fog compositor of a viewport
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
#include <algorithm>

#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreMaterialManager.h"
#include "OgreCompositorManager.h"
#include "OgreCompositor.h"
#include "OgreCompositionTechnique.h"
#include "OgreCompositionTargetPass.h"
#include "OgreCompositionPass.h"
#include "OgreCompositorChain.h"
#include "OgreMaterial.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreGpuProgramParams.h"
#include "OgreSceneManager.h"
#include "OgreLight.h"
#include "OgreCamera.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGCOMPOSITOR_H
#include "pluginglueOGRE_CVolumetricFogCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGCOMPOSITOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGCOMPOSITOR_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const InjectMaterialName = "GucefScreenSpace/FogInject";
const char* const IntegrateRadianceMaterialName = "GucefScreenSpace/FogIntegrateRadiance";
const char* const IntegrateTransmittanceMaterialName = "GucefScreenSpace/FogIntegrateTransmittance";
const char* const CompositeMaterialName = "GucefScreenSpace/FogComposite";

void
AtlasLayout( const MATERIAL::CVolumetricFogSettings& settings, UInt32& slicesPerRow, UInt32& rows )
{GUCEF_TRACE;

    slicesPerRow = (UInt32) ceil( sqrt( (Float64) settings.gridDepth ) );
    rows = ( settings.gridDepth + slicesPerRow - 1 ) / slicesPerRow;
}

struct SLightEntry
{
    const Ogre::Light* light;
    Float32 strength;
};

bool
StrongerLight( const SLightEntry& a, const SLightEntry& b )
{
    return a.strength > b.strength;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CVolumetricFogCompositor::IsSupported( void )
{GUCEF_TRACE;

    return CScreenSpaceCompositor::IsSupported() && Ogre::MaterialManager::getSingleton().resourceExists( CompositeMaterialName ) &&
           Ogre::MaterialManager::getSingleton().resourceExists( InjectMaterialName );
}

/*-------------------------------------------------------------------------*/

CVolumetricFogCompositor::CVolumetricFogCompositor( void )
    : Ogre::CompositorInstance::Listener()
    , m_viewport( GUCEF_NULL )
    , m_depthSource( GUCEF_NULL )
    , m_before()
    , m_compositorName()
    , m_settings()
    , m_instance( GUCEF_NULL )
    , m_exposureScale( 1.0f )
    , m_isEnabled( true )
    , m_isCounted( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVolumetricFogCompositor::~CVolumetricFogCompositor()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

void
CVolumetricFogCompositor::GetAtlasLayout( UInt32& slicesPerRow, UInt32& rows, UInt32& width, UInt32& height ) const
{GUCEF_TRACE;

    AtlasLayout( m_settings, slicesPerRow, rows );
    width = slicesPerRow * m_settings.gridWidth;
    height = rows * m_settings.gridHeight;
}

/*-------------------------------------------------------------------------*/

bool
CVolumetricFogCompositor::Create( Ogre::Viewport* viewport, const MATERIAL::CVolumetricFogSettings& settings, CScreenSpaceCompositor* depthSource,
                                  const CORE::CString& beforeCompositor, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( GUCEF_NULL == viewport || GUCEF_NULL == depthSource || !depthSource->IsCreated() )
    {
        problem = "CVolumetricFogCompositor::Create: a viewport and the screen space compositor that provides the depth are needed";
        return false;
    }
    if ( !settings.Validate( problem ) )
        return false;
    if ( !IsSupported() )
    {
        problem = "CVolumetricFogCompositor::Create: the render system has no float textures or the data of the froxel fog is not loaded";
        return false;
    }
    m_viewport = viewport;
    m_depthSource = depthSource;
    m_before = beforeCompositor;
    m_settings = settings;
    if ( !Build( problem ) )
    {
        Destroy();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVolumetricFogCompositor::Build( CORE::CString& problem )
{GUCEF_TRACE;

    Ogre::CompositorManager& compositors = Ogre::CompositorManager::getSingleton();
    try
    {
        static UInt32 counter = 0;
        m_compositorName = "GucefSceneLook/FroxelFog" + CORE::ToString( ++counter );
        Ogre::CompositorPtr compositor = compositors.create( m_compositorName, Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
        Ogre::CompositionTechnique* technique = compositor->createTechnique();
        UInt32 slicesPerRow = 0, rows = 0, width = 0, height = 0;
        GetAtlasLayout( slicesPerRow, rows, width, height );

        Ogre::CompositionTechnique::TextureDefinition* scene = technique->createTextureDefinition( "scene" );
        scene->width = 0;
        scene->height = 0;
        scene->formatList.push_back( Ogre::PF_FLOAT16_RGBA );
        const char* const atlases[] = { "inject", "radiance", "transmittance" };
        for ( UInt32 i=0; i<3; ++i )
        {
            Ogre::CompositionTechnique::TextureDefinition* atlas = technique->createTextureDefinition( atlases[ i ] );
            atlas->width = width;
            atlas->height = height;
            atlas->formatList.push_back( Ogre::PF_FLOAT16_RGBA );
        }

        Ogre::CompositionTargetPass* target = technique->createTargetPass();
        target->setOutputName( "scene" );
        target->setInputMode( Ogre::CompositionTargetPass::IM_PREVIOUS );

        target = technique->createTargetPass();
        target->setOutputName( "inject" );
        target->setInputMode( Ogre::CompositionTargetPass::IM_NONE );
        Ogre::CompositionPass* pass = target->createPass( Ogre::CompositionPass::PT_RENDERQUAD );
        pass->setMaterialName( InjectMaterialName );
        pass->setIdentifier( PassInject );

        target = technique->createTargetPass();
        target->setOutputName( "radiance" );
        target->setInputMode( Ogre::CompositionTargetPass::IM_NONE );
        pass = target->createPass( Ogre::CompositionPass::PT_RENDERQUAD );
        pass->setMaterialName( IntegrateRadianceMaterialName );
        pass->setIdentifier( PassIntegrateRadiance );
        pass->setInput( 2, "inject" );

        target = technique->createTargetPass();
        target->setOutputName( "transmittance" );
        target->setInputMode( Ogre::CompositionTargetPass::IM_NONE );
        pass = target->createPass( Ogre::CompositionPass::PT_RENDERQUAD );
        pass->setMaterialName( IntegrateTransmittanceMaterialName );
        pass->setIdentifier( PassIntegrateTransmittance );
        pass->setInput( 2, "inject" );

        target = technique->getOutputTargetPass();
        target->setInputMode( Ogre::CompositionTargetPass::IM_NONE );
        pass = target->createPass( Ogre::CompositionPass::PT_RENDERQUAD );
        pass->setMaterialName( CompositeMaterialName );
        pass->setIdentifier( PassComposite );
        pass->setInput( 0, "scene" );
        pass->setInput( 2, "radiance" );
        pass->setInput( 3, "transmittance" );
        pass->setInput( 4, "inject" );

        int position = -1;
        Ogre::CompositorChain* chain = compositors.getCompositorChain( m_viewport );
        if ( !m_before.IsNULLOrEmpty() )
        {
            const size_t found = chain->getCompositorPosition( m_before.STL_String() );
            if ( Ogre::CompositorChain::NPOS != found )
                position = (int) found;
        }
        m_instance = compositors.addCompositor( m_viewport, m_compositorName, position );
        if ( GUCEF_NULL == m_instance || GUCEF_NULL == m_instance->getTechnique() )
        {
            problem = "CVolumetricFogCompositor: the render system does not support the atlas targets of the froxel fog";
            return false;
        }
        m_instance->addListener( this );
        m_instance->setEnabled( false );
        UpdateRunning();
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CVolumetricFogCompositor: " + CORE::CString( e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CVolumetricFogCompositor::Destroy( void )
{GUCEF_TRACE;

    Ogre::CompositorManager* compositors = Ogre::CompositorManager::getSingletonPtr();
    if ( GUCEF_NULL != m_instance )
        m_instance->removeListener( this );
    m_instance = GUCEF_NULL;
    if ( m_isCounted && GUCEF_NULL != m_depthSource )
        m_depthSource->SetDepthUsers( 0 );
    m_isCounted = false;
    if ( GUCEF_NULL != compositors && !m_compositorName.IsNULLOrEmpty() )
    {
        try
        {
            if ( GUCEF_NULL != m_viewport && compositors->hasCompositorChain( m_viewport ) )
            {
                Ogre::CompositorChain* chain = compositors->getCompositorChain( m_viewport );
                const size_t position = chain->getCompositorPosition( m_compositorName.STL_String() );
                if ( Ogre::CompositorChain::NPOS != position )
                    chain->removeCompositor( position );
            }
            compositors->remove( m_compositorName.STL_String(), Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CVolumetricFogCompositor: the compositor " << m_compositorName << " is not removed: " << e.getFullDescription() );
        }
    }
    m_compositorName.Clear();
    m_viewport = GUCEF_NULL;
    m_depthSource = GUCEF_NULL;
    m_before.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CVolumetricFogCompositor::IsCreated( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_instance;
}

/*-------------------------------------------------------------------------*/

bool
CVolumetricFogCompositor::SetSettings( const MATERIAL::CVolumetricFogSettings& settings, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !settings.Validate( problem ) )
        return false;
    const bool isGridChanged = settings.gridWidth != m_settings.gridWidth || settings.gridHeight != m_settings.gridHeight || settings.gridDepth != m_settings.gridDepth;
    m_settings = settings;
    if ( GUCEF_NULL == m_instance )
        return true;
    if ( isGridChanged )
    {
        Ogre::Viewport* viewport = m_viewport;
        CScreenSpaceCompositor* depthSource = m_depthSource;
        const CORE::CString before = m_before;
        const MATERIAL::CVolumetricFogSettings kept = m_settings;
        const bool enabled = m_isEnabled;
        Destroy();
        if ( !Create( viewport, kept, depthSource, before, problem ) )
            return false;
        m_isEnabled = enabled;
    }
    UpdateRunning();
    return true;
}

/*-------------------------------------------------------------------------*/

const MATERIAL::CVolumetricFogSettings&
CVolumetricFogCompositor::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CVolumetricFogCompositor::SetEnabled( bool enabled )
{GUCEF_TRACE;

    m_isEnabled = enabled;
    UpdateRunning();
}

/*-------------------------------------------------------------------------*/

bool
CVolumetricFogCompositor::IsEnabled( void ) const
{GUCEF_TRACE;

    return m_isEnabled;
}

/*-------------------------------------------------------------------------*/

bool
CVolumetricFogCompositor::IsRunning( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_instance && m_instance->getEnabled();
}

/*-------------------------------------------------------------------------*/

void
CVolumetricFogCompositor::SetExposureScale( Float32 scale )
{GUCEF_TRACE;

    m_exposureScale = scale;
}

/*-------------------------------------------------------------------------*/

void
CVolumetricFogCompositor::UpdateRunning( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_instance )
        return;
    const bool run = m_isEnabled && m_settings.IsOn();
    if ( m_isCounted != run && GUCEF_NULL != m_depthSource )
    {
        m_depthSource->SetDepthUsers( run ? 1 : 0 );
        m_isCounted = run;
    }
    if ( m_instance->getEnabled() != run )
        m_instance->setEnabled( run );
}

/*-------------------------------------------------------------------------*/

void
CVolumetricFogCompositor::notifyMaterialSetup( Ogre::uint32 /*passId*/, Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    Ogre::GpuProgramParametersSharedPtr parameters = CScreenSpaceCompositor::GetFragmentParameters( material );
    if ( !parameters )
        return;
    try
    {
        CScreenSpaceCompositor::SetTextureUnits( parameters );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CVolumetricFogCompositor: The texture units of a pass cannot be set: " << e.getDescription() );
    }
}

/*-------------------------------------------------------------------------*/

void
CVolumetricFogCompositor::notifyMaterialRender( Ogre::uint32 passId, Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    Ogre::GpuProgramParametersSharedPtr parameters = CScreenSpaceCompositor::GetFragmentParameters( material );
    if ( !parameters || GUCEF_NULL == m_viewport || GUCEF_NULL == m_viewport->getCamera() )
        return;
    try
    {
        Ogre::Camera* camera = m_viewport->getCamera();
        CScreenSpaceCompositor::SetViewParameters( parameters, m_viewport );
        UInt32 slicesPerRow = 0, rows = 0;
        AtlasLayout( m_settings, slicesPerRow, rows );
        const MATERIAL::CVolumetricFogSettings& s = m_settings;
        parameters->setNamedConstant( "fogGrid", Ogre::Vector4( (Ogre::Real) s.gridWidth, (Ogre::Real) s.gridHeight, (Ogre::Real) s.gridDepth, (Ogre::Real) slicesPerRow ) );
        parameters->setNamedConstant( "fogRange", Ogre::Vector4( s.start, s.range, (Ogre::Real) s.gridDepth, 0.0f ) );
        parameters->setNamedConstant( "fogScatter", Ogre::Vector4( s.scattering[ 0 ], s.scattering[ 1 ], s.scattering[ 2 ], s.anisotropy ) );
        parameters->setNamedConstant( "fogAbsorb", Ogre::Vector4( s.absorption[ 0 ], s.absorption[ 1 ], s.absorption[ 2 ], s.heightFalloff ) );
        parameters->setNamedConstant( "fogAmbient", Ogre::Vector4( s.ambient[ 0 ] * m_exposureScale, s.ambient[ 1 ] * m_exposureScale, s.ambient[ 2 ] * m_exposureScale, s.height ) );
        if ( PassComposite == passId )
            m_depthSource->BindDepth( material );
        if ( PassInject != passId )
            return;

        const Ogre::Vector3 position = camera->getDerivedPosition();
        const Ogre::Quaternion orientation = camera->getDerivedOrientation();
        const Ogre::Vector3 axes[ 3 ] = { orientation * Ogre::Vector3::UNIT_X, orientation * Ogre::Vector3::UNIT_Y, orientation * Ogre::Vector3::NEGATIVE_UNIT_Z };
        parameters->setNamedConstant( "cameraPosition", Ogre::Vector4( position.x, position.y, position.z, 1.0f ) );
        Float32 axisValues[ 12 ];
        for ( UInt32 a=0; a<3; ++a )
        {
            axisValues[ 4 * a ] = axes[ a ].x; axisValues[ 4 * a + 1 ] = axes[ a ].y; axisValues[ 4 * a + 2 ] = axes[ a ].z; axisValues[ 4 * a + 3 ] = 0.0f;
        }
        parameters->setNamedConstant( "cameraAxes", axisValues, 3, 4 );

        // the strongest lights of the frustum
        GUCEF::vector< SLightEntry > entries;
        const Ogre::LightList& lights = camera->getSceneManager()->_getLightsAffectingFrustum();
        for ( size_t i=0; i<lights.size(); ++i )
        {
            const Ogre::ColourValue& colour = lights[ i ]->getDiffuseColour();
            SLightEntry entry;
            entry.light = lights[ i ];
            entry.strength = lights[ i ]->getPowerScale() * ( colour.r + colour.g + colour.b );
            if ( lights[ i ]->getVisible() && entry.strength > 0.0f )
                entries.push_back( entry );
        }
        std::stable_sort( entries.begin(), entries.end(), StrongerLight );
        const UInt32 count = entries.size() < (size_t) s.maxLights ? (UInt32) entries.size() : s.maxLights;
        Float32 positions[ 32 * 4 ], colours[ 32 * 4 ], directions[ 32 * 4 ], attenuations[ 32 * 4 ], spots[ 32 * 4 ];
        memset( positions, 0, sizeof( positions ) ); memset( colours, 0, sizeof( colours ) ); memset( directions, 0, sizeof( directions ) );
        memset( attenuations, 0, sizeof( attenuations ) ); memset( spots, 0, sizeof( spots ) );
        for ( UInt32 i=0; i<count; ++i )
        {
            const Ogre::Light* light = entries[ i ].light;
            const Ogre::Vector3 lightPosition = light->getDerivedPosition( true );
            const Ogre::Vector3 lightDirection = light->getDerivedDirection();
            const Ogre::ColourValue& colour = light->getDiffuseColour();
            const Float32 scale = light->getPowerScale() * m_exposureScale;
            const Float32 type = Ogre::Light::LT_DIRECTIONAL == light->getType() ? 0.0f : ( Ogre::Light::LT_SPOTLIGHT == light->getType() ? 2.0f : 1.0f );
            positions[ 4 * i ] = lightPosition.x; positions[ 4 * i + 1 ] = lightPosition.y; positions[ 4 * i + 2 ] = lightPosition.z; positions[ 4 * i + 3 ] = type;
            colours[ 4 * i ] = colour.r * scale; colours[ 4 * i + 1 ] = colour.g * scale; colours[ 4 * i + 2 ] = colour.b * scale;
            directions[ 4 * i ] = lightDirection.x; directions[ 4 * i + 1 ] = lightDirection.y; directions[ 4 * i + 2 ] = lightDirection.z;
            attenuations[ 4 * i ] = light->getAttenuationRange(); attenuations[ 4 * i + 1 ] = light->getAttenuationConstant();
            attenuations[ 4 * i + 2 ] = light->getAttenuationLinear(); attenuations[ 4 * i + 3 ] = light->getAttenuationQuadric();
            spots[ 4 * i ] = (Float32) cos( light->getSpotlightInnerAngle().valueRadians() * 0.5 );
            spots[ 4 * i + 1 ] = (Float32) cos( light->getSpotlightOuterAngle().valueRadians() * 0.5 );
            spots[ 4 * i + 2 ] = light->getSpotlightFalloff();
        }
        parameters->setNamedConstant( "lightPosition", positions, 32, 4 );
        parameters->setNamedConstant( "lightColour", colours, 32, 4 );
        parameters->setNamedConstant( "lightDirection", directions, 32, 4 );
        parameters->setNamedConstant( "lightAtten", attenuations, 32, 4 );
        parameters->setNamedConstant( "lightSpot", spots, 32, 4 );
        parameters->setNamedConstant( "effect0", Ogre::Vector4( (Ogre::Real) count, 0.0f, 0.0f, 0.0f ) );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CVolumetricFogCompositor: The parameters of the pass " << passId << " cannot be set: " << e.getDescription() );
    }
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
