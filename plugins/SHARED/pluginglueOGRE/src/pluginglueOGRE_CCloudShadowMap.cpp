/*
 *  pluginglueOGRE: the map of the share of the sun light that the clouds of the sky let through to the ground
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#include "pluginglueOGRE_CSkyRenderable.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYRENDERABLE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#include "pluginglueOGRE_CCloudShadowSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWMAP_H
#include "pluginglueOGRE_CCloudShadowMap.h"
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWMAP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWMAP_H ? */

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

/** The material of the map in "GucefSky.material" */
const char* const MapMaterialName = "GucefCloudShadow/Map";

/*-------------------------------------------------------------------------*/

void
SetConstant( Ogre::GpuProgramParameters& parameters, const char* name, Float32 x, Float32 y, Float32 z, Float32 w )
{GUCEF_TRACE;

    parameters.setNamedConstant( name, Ogre::Vector4( x, y, z, w ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CCloudShadowMap::Size;
const Float32 CCloudShadowMap::DefaultExtent = 16384.0f;

/*-------------------------------------------------------------------------*/

CCloudShadowMap::CCloudShadowMap( void )
    : m_sceneManager( GUCEF_NULL )
    , m_texture()
    , m_viewport( GUCEF_NULL )
    , m_material()
    , m_triangle()
    , m_extent( DefaultExtent )
    , m_bottomAltitude( 0.0f )
    , m_isActive( false )
    , m_created( false )
{GUCEF_TRACE;

    m_centre[ 0 ] = m_centre[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CCloudShadowMap::~CCloudShadowMap()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CCloudShadowMap::Create( Ogre::SceneManager* sceneManager, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( GUCEF_NULL == sceneManager || GUCEF_NULL == Ogre::Root::getSingletonPtr() || GUCEF_NULL == Ogre::Root::getSingleton().getRenderSystem() )
    {
        problem = "CCloudShadowMap::Create: a scene manager and a render system are needed";
        return false;
    }
    if ( !Ogre::Root::getSingleton().getRenderSystem()->getCapabilities()->hasCapability( Ogre::RSC_TEXTURE_FLOAT ) )
    {
        problem = "CCloudShadowMap::Create: the render system has no floating point textures";
        return false;
    }
    Ogre::MaterialPtr source = Ogre::MaterialManager::getSingleton().getByName( MapMaterialName, Ogre::RGN_INTERNAL );
    if ( !source )
        source = Ogre::MaterialManager::getSingleton().getByName( MapMaterialName );
    if ( !source )
    {
        problem = CORE::CString( "CCloudShadowMap::Create: the material " ) + MapMaterialName + " is not loaded (the data of pluginglueOGRE is not mounted)";
        return false;
    }
    try
    {
        m_sceneManager = sceneManager;
        if ( !m_triangle.Create( problem ) )
        {
            Destroy();
            return false;
        }
        static UInt32 counter = 0;
        const CORE::CString prefix = "GucefCloudShadow/" + CORE::ToString( ++counter ) + "/";

        // one channel where the render system can draw into it, else the first of four
        Ogre::TextureManager& textures = Ogre::TextureManager::getSingleton();
        const Ogre::PixelFormat format = textures.isFormatSupported( Ogre::TEX_TYPE_2D, Ogre::PF_FLOAT16_R, Ogre::TU_RENDERTARGET ) ?
                                         Ogre::PF_FLOAT16_R : Ogre::PF_FLOAT16_RGBA;
        m_texture = textures.createManual( prefix + "Map", resourceGroup, Ogre::TEX_TYPE_2D, Size, Size, 0, format, Ogre::TU_RENDERTARGET );
        Ogre::RenderTarget* target = m_texture->getBuffer()->getRenderTarget();
        target->setAutoUpdated( false );
        target->setDepthBufferPool( Ogre::DepthBuffer::POOL_NO_DEPTH );
        m_viewport = target->addViewport( GUCEF_NULL );
        m_viewport->setClearEveryFrame( false );
        m_viewport->setOverlaysEnabled( false );
        m_viewport->setShadowsEnabled( false );

        m_material = source->clone( ( prefix + MapMaterialName ).STL_String(), resourceGroup.STL_String() );
        Ogre::Pass* pass = m_material->getTechnique( 0 )->getPass( 0 );
        Ogre::TextureUnitState* unit = pass->createTextureUnitState();
        unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_WRAP );
        unit->setTextureFiltering( Ogre::TFO_BILINEAR );
        m_material->load();
        if ( 0 == m_material->getNumSupportedTechniques() )
        {
            problem = CORE::CString( "CCloudShadowMap::Create: the material " ) + MapMaterialName + " is not supported: " +
                      CORE::CString( m_material->getUnsupportedTechniquesExplanation() );
            Destroy();
            return false;
        }
        if ( pass->hasFragmentProgram() )
        {
            // GLSL before 4.2 has no binding of a sampler in the source: the unit is set as a constant
            Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
            parameters->setIgnoreMissingParams( true );
            parameters->setNamedConstant( "cloudShapeVolume", (int) 0 );
        }
        m_isActive = false;
        m_created = true;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CCloudShadowMap::Create: " + CORE::CString( e.getFullDescription() );
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CCloudShadowMap::SetExtent( Float32 metres )
{GUCEF_TRACE;

    if ( metres > 0.0f )
        m_extent = metres;
}

/*-------------------------------------------------------------------------*/

Float32
CCloudShadowMap::GetExtent( void ) const
{GUCEF_TRACE;

    return m_extent;
}

/*-------------------------------------------------------------------------*/

void
CCloudShadowMap::SwitchOff( void )
{GUCEF_TRACE;

    m_isActive = false;
    const Float32 up[ 3 ] = { 0.0f, 1.0f, 0.0f };
    CCloudShadowSubRenderState::SetSharedCloudShadow( false, m_bottomAltitude, m_extent, m_centre, up );
}

/*-------------------------------------------------------------------------*/

bool
CCloudShadowMap::Update( const CSkyRenderable* sky, const Float32 sunDirection[ 3 ], CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_created )
    {
        problem = "CCloudShadowMap::Update: the map is not created";
        return false;
    }
    if ( GUCEF_NULL == sky || !sky->HasClouds() || !( sunDirection[ 1 ] > 0.0f ) )
    {
        SwitchOff();
        return true;
    }

    const CSceneLookDefinition::SSky& definition = sky->GetSky();
    const CSceneLookDefinition::SCloudLayer& clouds = definition.clouds;
    Float32 camera[ 3 ];
    sky->GetCameraPosition( camera );
    Float32 wind[ 2 ];
    sky->GetCloudWindOffset( wind );

    // the square around the place where the ray from the camera to the sun enters the bottom of the layer
    m_bottomAltitude = clouds.bottomAltitude;
    const Float32 rise = clouds.bottomAltitude - camera[ 1 ];
    m_centre[ 0 ] = camera[ 0 ] + sunDirection[ 0 ] / sunDirection[ 1 ] * rise;
    m_centre[ 1 ] = camera[ 2 ] + sunDirection[ 2 ] / sunDirection[ 1 ] * rise;

    Ogre::Pass* pass = m_material->getBestTechnique()->getPass( 0 );
    Ogre::TextureUnitState* unit = pass->getTextureUnitState( 0 );
    if ( unit->_getTexturePtr() != sky->GetCloudShapeVolume() )
        unit->setTexture( sky->GetCloudShapeVolume() );
    if ( pass->hasFragmentProgram() )
    {
        Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
        const Float32 scale = clouds.shapeScale > 0.01f ? clouds.shapeScale : 0.01f;
        SetConstant( *parameters, "shadowLayer", (Float32) clouds.kind, clouds.bottomAltitude, clouds.thickness, clouds.coverage );
        SetConstant( *parameters, "shadowShape", CSkyRenderable::CloudExtinction * clouds.density, CSkyRenderable::CloudShapeTile / scale,
                     clouds.opacity, 0.0f );
        SetConstant( *parameters, "shadowCamera", camera[ 0 ], camera[ 1 ] > 1.0f ? camera[ 1 ] : 1.0f, camera[ 2 ], definition.planetRadius );
        SetConstant( *parameters, "shadowSun", sunDirection[ 0 ], sunDirection[ 1 ], sunDirection[ 2 ], camera[ 1 ] );
        SetConstant( *parameters, "shadowMap", m_centre[ 0 ], m_centre[ 1 ], m_extent, (Float32) Size );
        SetConstant( *parameters, "shadowWind", wind[ 0 ], wind[ 1 ], 0.0f, 0.0f );
    }
    try
    {
        if ( !m_triangle.Draw( *m_sceneManager, *pass, *m_viewport, problem ) )
        {
            SwitchOff();
            return false;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CCloudShadowMap::Update: " + CORE::CString( e.getDescription() );
        SwitchOff();
        return false;
    }
    m_isActive = true;
    CCloudShadowSubRenderState::SetSharedCloudShadow( true, m_bottomAltitude, m_extent, m_centre, sunDirection );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCloudShadowMap::IsActive( void ) const
{GUCEF_TRACE;

    return m_isActive;
}

/*-------------------------------------------------------------------------*/

void
CCloudShadowMap::GetCentre( Float32 centre[ 2 ] ) const
{GUCEF_TRACE;

    centre[ 0 ] = m_centre[ 0 ];
    centre[ 1 ] = m_centre[ 1 ];
}

/*-------------------------------------------------------------------------*/

void
CCloudShadowMap::GetTexelPlace( UInt32 x, UInt32 z, Float32 position[ 3 ] ) const
{GUCEF_TRACE;

    position[ 0 ] = m_centre[ 0 ] + ( ( (Float32) x + 0.5f ) / (Float32) Size - 0.5f ) * m_extent;
    position[ 1 ] = m_bottomAltitude;
    position[ 2 ] = m_centre[ 1 ] + ( ( (Float32) z + 0.5f ) / (Float32) Size - 0.5f ) * m_extent;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CCloudShadowMap::GetTexture( void ) const
{GUCEF_TRACE;

    return m_texture;
}

/*-------------------------------------------------------------------------*/

void
CCloudShadowMap::Destroy( void )
{GUCEF_TRACE;

    Ogre::MaterialManager* materials = Ogre::MaterialManager::getSingletonPtr();
    if ( m_material && GUCEF_NULL != materials )
        materials->remove( m_material );
    m_material.reset();
    m_viewport = GUCEF_NULL;
    Ogre::TextureManager* textures = Ogre::TextureManager::getSingletonPtr();
    if ( m_texture && GUCEF_NULL != textures )
        textures->remove( m_texture );
    m_texture.reset();
    m_triangle.Destroy();
    m_sceneManager = GUCEF_NULL;
    if ( m_isActive )
        SwitchOff();
    m_isActive = false;
    m_created = false;
}

/*-------------------------------------------------------------------------*/

bool
CCloudShadowMap::IsCreated( void ) const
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
