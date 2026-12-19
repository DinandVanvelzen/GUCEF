/*
 *  pluginglueOGRE: the look up textures of the atmosphere: transmittance, multiple scattering, sky view and aerial perspective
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

#include "OgreDepthBuffer.h"
#include "OgreException.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreMaterialManager.h"
#include "OgrePass.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreRenderTexture.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"
#include "OgreTextureUnitState.h"
#include "OgreViewport.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#include "pluginglueOGRE_CAtmosphereLuts.h"
#define GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H ? */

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

/** The materials of the tables in "GucefSky.material", in the order of ETable */
const char* const TableMaterials[ CAtmosphereLuts::TABLE_COUNT ] = { "GucefAtmosphere/Transmittance", "GucefAtmosphere/MultiScattering",
                                                                     "GucefAtmosphere/SkyView", "GucefAtmosphere/AerialPerspective" };

/** Metres to the kilometres of the shaders */
const Float32 PerKilometre = 1000.0f;

/*-------------------------------------------------------------------------*/

bool
IsFiniteValue( Float32 v )
{GUCEF_TRACE;

    return v == v && v - v == 0.0f;
}

/*-------------------------------------------------------------------------*/

void
SetConstant( Ogre::GpuProgramParameters& parameters, const char* name, Float32 x, Float32 y, Float32 z, Float32 w )
{GUCEF_TRACE;

    parameters.setNamedConstant( name, Ogre::Vector4( x, y, z, w ) );
}

/*-------------------------------------------------------------------------*/

/** A render texture of 16 bit floats with a viewport without a camera, drawn only on request */
Ogre::TexturePtr
MakeTableTexture( const CORE::CString& name, const CORE::CString& group, UInt32 width, UInt32 height, Ogre::Viewport*& viewport )
{GUCEF_TRACE;

    Ogre::TexturePtr texture = Ogre::TextureManager::getSingleton().createManual( name, group, Ogre::TEX_TYPE_2D, width, height, 0,
                                                                                  Ogre::PF_FLOAT16_RGBA, Ogre::TU_RENDERTARGET );
    Ogre::RenderTarget* target = texture->getBuffer()->getRenderTarget();
    target->setAutoUpdated( false );
    target->setDepthBufferPool( Ogre::DepthBuffer::POOL_NO_DEPTH );
    viewport = target->addViewport( GUCEF_NULL );
    viewport->setClearEveryFrame( false );
    viewport->setOverlaysEnabled( false );
    viewport->setShadowsEnabled( false );
    return texture;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CAtmosphereLuts::TransmittanceWidth;
const UInt32 CAtmosphereLuts::TransmittanceHeight;
const UInt32 CAtmosphereLuts::MultiScatteringSize;
const UInt32 CAtmosphereLuts::SkyViewWidth;
const UInt32 CAtmosphereLuts::SkyViewHeight;
const UInt32 CAtmosphereLuts::AerialPerspectiveSlices;
const Float32 CAtmosphereLuts::DefaultAerialPerspectiveDistance = 32000.0f;

/*-------------------------------------------------------------------------*/

CAtmosphereLuts::CAtmosphereLuts( void )
    : m_sceneManager( GUCEF_NULL )
    , m_resourceGroup()
    , m_sky()
    , m_transmittance()
    , m_multiScattering()
    , m_skyView()
    , m_aerialPerspective()
    , m_triangle()
    , m_cameraAltitude( 0.0f )
    , m_maxDistance( DefaultAerialPerspectiveDistance )
    , m_revision( 0 )
    , m_isBaseDirty( true )
    , m_created( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TABLE_COUNT; ++i )
        m_viewports[ i ] = GUCEF_NULL;
    m_sunDirection[ 0 ] = 0.0f;
    m_sunDirection[ 1 ] = 1.0f;
    m_sunDirection[ 2 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CAtmosphereLuts::~CAtmosphereLuts()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereLuts::Create( Ogre::SceneManager* sceneManager, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( GUCEF_NULL == sceneManager || GUCEF_NULL == Ogre::Root::getSingletonPtr() || GUCEF_NULL == Ogre::Root::getSingleton().getRenderSystem() )
    {
        problem = "CAtmosphereLuts::Create: a scene manager and a render system are needed";
        return false;
    }
    const Ogre::RenderSystemCapabilities* capabilities = Ogre::Root::getSingleton().getRenderSystem()->getCapabilities();
    if ( !capabilities->hasCapability( Ogre::RSC_TEXTURE_FLOAT ) )
    {
        problem = "CAtmosphereLuts::Create: the render system has no floating point textures";
        return false;
    }
    for ( UInt32 i=0; i<TABLE_COUNT; ++i )
    {
        if ( !Ogre::MaterialManager::getSingleton().resourceExists( TableMaterials[ i ], Ogre::RGN_INTERNAL ) &&
             !Ogre::MaterialManager::getSingleton().getByName( TableMaterials[ i ] ) )
        {
            problem = CORE::CString( "CAtmosphereLuts::Create: the material " ) + TableMaterials[ i ] + " is not loaded (the data of pluginglueOGRE is not mounted)";
            return false;
        }
    }
    try
    {
        m_sceneManager = sceneManager;
        m_resourceGroup = resourceGroup;
        if ( !m_triangle.Create( problem ) )
        {
            Destroy();
            return false;
        }
        static UInt32 counter = 0;
        const CORE::CString prefix = "GucefAtmosphere/" + CORE::ToString( ++counter ) + "/";
        m_transmittance = MakeTableTexture( prefix + "Transmittance", resourceGroup, TransmittanceWidth, TransmittanceHeight, m_viewports[ TABLE_TRANSMITTANCE ] );
        m_multiScattering = MakeTableTexture( prefix + "MultiScattering", resourceGroup, MultiScatteringSize, MultiScatteringSize, m_viewports[ TABLE_MULTI_SCATTERING ] );
        m_skyView = MakeTableTexture( prefix + "SkyView", resourceGroup, SkyViewWidth, SkyViewHeight, m_viewports[ TABLE_SKY_VIEW ] );
        m_aerialPerspective = MakeTableTexture( prefix + "AerialPerspective", resourceGroup, AerialPerspectiveSlices * AerialPerspectiveSlices,
                                                AerialPerspectiveSlices, m_viewports[ TABLE_AERIAL_PERSPECTIVE ] );

        for ( UInt32 i=0; i<TABLE_COUNT; ++i )
        {
            Ogre::MaterialPtr source = Ogre::MaterialManager::getSingleton().getByName( TableMaterials[ i ], Ogre::RGN_INTERNAL );
            if ( !source )
                source = Ogre::MaterialManager::getSingleton().getByName( TableMaterials[ i ] );
            m_materials[ i ] = source->clone( ( prefix + TableMaterials[ i ] ).STL_String(), resourceGroup.STL_String() );
            Ogre::Pass* pass = m_materials[ i ]->getTechnique( 0 )->getPass( 0 );
            if ( TABLE_TRANSMITTANCE != i )
            {
                Ogre::TextureUnitState* unit = pass->createTextureUnitState();
                unit->setTexture( m_transmittance );
                unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
                unit->setTextureFiltering( Ogre::TFO_BILINEAR );
                if ( TABLE_MULTI_SCATTERING != i )
                {
                    unit = pass->createTextureUnitState();
                    unit->setTexture( m_multiScattering );
                    unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
                    unit->setTextureFiltering( Ogre::TFO_BILINEAR );
                }
            }
            m_materials[ i ]->load();
            if ( 0 == m_materials[ i ]->getNumSupportedTechniques() )
            {
                problem = CORE::CString( "CAtmosphereLuts::Create: the material " ) + TableMaterials[ i ] + " is not supported: " +
                          CORE::CString( m_materials[ i ]->getUnsupportedTechniquesExplanation() );
                Destroy();
                return false;
            }
            // GLSL before 4.2 has no binding of a sampler in the source: the units are set as constants
            if ( pass->hasFragmentProgram() )
            {
                Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
                parameters->setIgnoreMissingParams( true );
                parameters->setNamedConstant( "transmittanceLut", (int) 0 );
                parameters->setNamedConstant( "multiScatteringLut", (int) 1 );
            }
        }
        m_isBaseDirty = true;
        m_created = true;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CAtmosphereLuts::Create: " + CORE::CString( e.getFullDescription() );
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereLuts::SetAtmosphere( const CSceneLookDefinition::SSky& sky, CORE::CString& problem )
{GUCEF_TRACE;

    const Float32 values[] = { sky.planetRadius, sky.atmosphereHeight, sky.rayleighScaleHeight, sky.mieScaleHeight, sky.ozoneWidth,
                               sky.ozoneTipAltitude, sky.mieAnisotropy, sky.multiScattering };
    for ( UInt32 i=0; i<(UInt32) ( sizeof( values ) / sizeof( values[ 0 ] ) ); ++i )
    {
        if ( !IsFiniteValue( values[ i ] ) )
        {
            problem = "CAtmosphereLuts::SetAtmosphere: a parameter of the atmosphere is not a finite number";
            return false;
        }
    }
    if ( !( sky.planetRadius > 0.0f ) || !( sky.atmosphereHeight > 0.0f ) || !( sky.rayleighScaleHeight > 0.0f ) ||
         !( sky.mieScaleHeight > 0.0f ) || !( sky.ozoneWidth > 0.0f ) || sky.mieAnisotropy <= -1.0f || sky.mieAnisotropy >= 1.0f )
    {
        problem = "CAtmosphereLuts::SetAtmosphere: the radii, heights and the ozone width must be positive and the Mie anisotropy between -1 and 1";
        return false;
    }
    m_sky = sky;
    m_isBaseDirty = true;
    ++m_revision;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAtmosphereLuts::SetShaderConstants( Ogre::GpuProgramParameters& parameters ) const
{GUCEF_TRACE;

    const CSceneLookDefinition::SSky& sky = m_sky;
    // the constants of the atmosphere that a program does not use are skipped
    parameters.setIgnoreMissingParams( true );
    SetConstant( parameters, "atmoRadii", sky.planetRadius / PerKilometre, ( sky.planetRadius + sky.atmosphereHeight ) / PerKilometre,
                 sky.rayleighScaleHeight / PerKilometre, sky.mieScaleHeight / PerKilometre );
    SetConstant( parameters, "atmoRayleigh", sky.rayleighScattering[ 0 ] * PerKilometre, sky.rayleighScattering[ 1 ] * PerKilometre,
                 sky.rayleighScattering[ 2 ] * PerKilometre, 0.0f );
    SetConstant( parameters, "atmoMieScattering", sky.mieScattering[ 0 ] * PerKilometre, sky.mieScattering[ 1 ] * PerKilometre,
                 sky.mieScattering[ 2 ] * PerKilometre, sky.mieAnisotropy );
    SetConstant( parameters, "atmoMieExtinction", ( sky.mieScattering[ 0 ] + sky.mieAbsorption[ 0 ] ) * PerKilometre,
                 ( sky.mieScattering[ 1 ] + sky.mieAbsorption[ 1 ] ) * PerKilometre, ( sky.mieScattering[ 2 ] + sky.mieAbsorption[ 2 ] ) * PerKilometre, 0.0f );
    SetConstant( parameters, "atmoOzone", sky.ozoneAbsorption[ 0 ] * PerKilometre, sky.ozoneAbsorption[ 1 ] * PerKilometre,
                 sky.ozoneAbsorption[ 2 ] * PerKilometre, sky.multiScattering );
    SetConstant( parameters, "atmoOzoneShape", sky.ozoneTipAltitude / PerKilometre, sky.ozoneWidth / PerKilometre, 0.0f, 0.0f );
    SetConstant( parameters, "atmoGround", sky.groundAlbedo[ 0 ], sky.groundAlbedo[ 1 ], sky.groundAlbedo[ 2 ], 0.0f );
    SetConstant( parameters, "atmoView", m_cameraAltitude / PerKilometre, m_maxDistance / PerKilometre, 0.0f, 0.0f );
    SetConstant( parameters, "atmoSun", m_sunDirection[ 0 ], m_sunDirection[ 1 ], m_sunDirection[ 2 ], 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereLuts::DrawTable( ETable table, CORE::CString& problem )
{GUCEF_TRACE;

    Ogre::Pass* pass = m_materials[ table ]->getBestTechnique()->getPass( 0 );
    if ( pass->hasFragmentProgram() )
    {
        Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
        SetShaderConstants( *parameters );
        Ogre::RenderTarget* target = m_viewports[ table ]->getTarget();
        parameters->setNamedConstant( "atmoTarget", Ogre::Vector4( (Ogre::Real) target->getWidth(), (Ogre::Real) target->getHeight(), 0.0f, 0.0f ) );
    }
    return m_triangle.Draw( *m_sceneManager, *pass, *m_viewports[ table ], problem );
}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereLuts::Update( const Float32 sunDirection[ 3 ], Float32 cameraAltitude, Float32 maxDistance, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_created )
    {
        problem = "CAtmosphereLuts::Update: the tables are not created";
        return false;
    }
    if ( !IsFiniteValue( sunDirection[ 0 ] ) || !IsFiniteValue( sunDirection[ 1 ] ) || !IsFiniteValue( sunDirection[ 2 ] ) ||
         !IsFiniteValue( cameraAltitude ) || !IsFiniteValue( maxDistance ) )
    {
        problem = "CAtmosphereLuts::Update: the sun direction, the altitude and the distance must be finite numbers";
        return false;
    }
    for ( UInt32 i=0; i<3; ++i )
        m_sunDirection[ i ] = sunDirection[ i ];
    m_cameraAltitude = cameraAltitude > 0.0f ? cameraAltitude : 0.0f;
    m_maxDistance = maxDistance > 0.0f ? maxDistance : DefaultAerialPerspectiveDistance;
    try
    {
        if ( m_isBaseDirty )
        {
            if ( !DrawTable( TABLE_TRANSMITTANCE, problem ) || !DrawTable( TABLE_MULTI_SCATTERING, problem ) )
                return false;
            m_isBaseDirty = false;
        }
        return DrawTable( TABLE_SKY_VIEW, problem ) && DrawTable( TABLE_AERIAL_PERSPECTIVE, problem );
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CAtmosphereLuts::Update: " + CORE::CString( e.getDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CAtmosphereLuts::Destroy( void )
{GUCEF_TRACE;

    Ogre::MaterialManager* materials = Ogre::MaterialManager::getSingletonPtr();
    for ( UInt32 i=0; i<TABLE_COUNT; ++i )
    {
        if ( m_materials[ i ] && GUCEF_NULL != materials )
            materials->remove( m_materials[ i ] );
        m_materials[ i ].reset();
        m_viewports[ i ] = GUCEF_NULL;
    }
    Ogre::TextureManager* textures = Ogre::TextureManager::getSingletonPtr();
    Ogre::TexturePtr* tables[ TABLE_COUNT ] = { &m_transmittance, &m_multiScattering, &m_skyView, &m_aerialPerspective };
    for ( UInt32 i=0; i<TABLE_COUNT; ++i )
    {
        if ( *tables[ i ] && GUCEF_NULL != textures )
            textures->remove( *tables[ i ] );
        tables[ i ]->reset();
    }
    m_triangle.Destroy();
    m_sceneManager = GUCEF_NULL;
    m_isBaseDirty = true;
    m_created = false;
}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereLuts::IsCreated( void ) const
{GUCEF_TRACE;

    return m_created;
}

/*-------------------------------------------------------------------------*/

UInt32
CAtmosphereLuts::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CAtmosphereLuts::GetTransmittanceLut( void ) const
{GUCEF_TRACE;

    return m_transmittance;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CAtmosphereLuts::GetMultiScatteringLut( void ) const
{GUCEF_TRACE;

    return m_multiScattering;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CAtmosphereLuts::GetSkyViewLut( void ) const
{GUCEF_TRACE;

    return m_skyView;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CAtmosphereLuts::GetAerialPerspectiveAtlas( void ) const
{GUCEF_TRACE;

    return m_aerialPerspective;
}

/*-------------------------------------------------------------------------*/

const CSceneLookDefinition::SSky&
CAtmosphereLuts::GetAtmosphere( void ) const
{GUCEF_TRACE;

    return m_sky;
}

/*-------------------------------------------------------------------------*/

Float32
CAtmosphereLuts::GetCameraAltitude( void ) const
{GUCEF_TRACE;

    return m_cameraAltitude;
}

/*-------------------------------------------------------------------------*/

Float32
CAtmosphereLuts::GetAerialPerspectiveDistance( void ) const
{GUCEF_TRACE;

    return m_maxDistance;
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
