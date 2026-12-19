/*
 *  pluginglueOGRENEXT: the shadow of the clouds of a sky on the materials of a pass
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

#include "OgreHlmsManager.h"
#include "OgreHlmsSamplerblock.h"
#include "OgreLight.h"
#include "OgrePass.h"
#include "OgreRoot.h"
#include "OgreTechnique.h"
#include "OgreTextureUnitState.h"
#include "CommandBuffer/OgreCbTexture.h"
#include "CommandBuffer/OgreCommandBuffer.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#include "pluginglueOGRENEXT_COgreNextQuadPass.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H
#include "pluginglueOGRENEXT_COgreNextSky.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTCLOUDSHADOW_H
#include "pluginglueOGRENEXT_COgreNextCloudShadow.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTCLOUDSHADOW_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTCLOUDSHADOW_H ? */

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const Float32 COgreNextCloudShadow::DefaultExtent = 16384.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ShadowProperty = "gucef_cloud_shadow";
const char* const ShadowTextureName = "gucefCloudMap";
const UInt32 PassVectorCount = 3;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextCloudShadow::COgreNextCloudShadow( void )
    : COgreNextHlmsPassFeature( Order )
    , m_sky( GUCEF_NULL )
    , m_sun( GUCEF_NULL )
    , m_name()
    , m_map( GUCEF_NULL )
    , m_material()
    , m_pass()
    , m_samplerblock( GUCEF_NULL )
    , m_hasMap( false )
    , m_isActive( true )
{GUCEF_TRACE;

    m_centre[ 0 ] = m_centre[ 1 ] = m_slope[ 0 ] = m_slope[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextCloudShadow::~COgreNextCloudShadow()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCloudShadow::Create( Ogre::SceneManager* sceneManager, COgreNextSky& sky, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( GUCEF_NULL == sky.GetCloudShapeVolume() )
    {
        problem = "the sky has no clouds";
        return false;
    }
    static UInt32 counter = 0;
    m_name = "GucefCloudShadowNext" + CORE::ToString( ++counter );
    m_sky = &sky;
    try
    {
        static const char* const textureNames[ 1 ] = { "cloudShapeVolume" };
        m_map = COgreNextQuadTargets::MakeTexture( m_name, Ogre::TextureTypes::Type2D, Size, Size, 1, Ogre::PFG_R16_FLOAT );
        m_material = COgreNextQuadPass::MakeMaterial( m_name, "GucefCloudShadow", textureNames, 1, CORE::CString::Empty, "GucefBloom", problem );
        if ( m_material )
        {
            Ogre::TextureUnitState* unit = m_material->getTechnique( 0 )->getPass( 0 )->getTextureUnitState( 0 );
            Ogre::HlmsSamplerblock samplerblock;
            samplerblock.setFiltering( Ogre::TFO_BILINEAR );
            samplerblock.setAddressingMode( Ogre::TAM_WRAP );
            unit->setSamplerblock( samplerblock );
            unit->setTexture( sky.GetCloudShapeVolume() );
            samplerblock.setAddressingMode( Ogre::TAM_CLAMP );
            m_samplerblock = Ogre::Root::getSingleton().getHlmsManager()->getSamplerblock( samplerblock );
            m_pass.Add( m_material, m_map );
            if ( m_pass.Create( sceneManager, problem ) )
                return true;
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
COgreNextCloudShadow::Destroy( void )
{GUCEF_TRACE;

    if ( !IsCreated() )
        return;
    m_pass.Destroy();
    m_material.reset();
    COgreNextQuadPass::RemoveMaterial( m_name );
    COgreNextQuadTargets::RemoveTexture( m_map );
    if ( GUCEF_NULL != m_samplerblock )
        Ogre::Root::getSingleton().getHlmsManager()->destroySamplerblock( m_samplerblock );
    m_samplerblock = GUCEF_NULL;
    m_sky = GUCEF_NULL;
    m_sun = GUCEF_NULL;
    m_hasMap = false;
    m_name.Clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCloudShadow::IsCreated( void ) const
{GUCEF_TRACE;

    return !m_name.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCloudShadow::Update( const Float32 sunDirection[ 3 ], const Ogre::Light* sun, CORE::CString& problem )
{GUCEF_TRACE;

    m_hasMap = false;
    m_sun = sun;
    if ( !IsCreated() )
    {
        problem = "the cloud shadow is not created";
        return false;
    }
    if ( !m_sky->HasClouds() || !( sunDirection[ 1 ] > 0.0f ) )
        return true;
    const MATERIAL::CCloudField& clouds = m_sky->GetClouds();
    clouds.GetShadowCentre( sunDirection, m_centre );
    m_slope[ 0 ] = sunDirection[ 0 ] / sunDirection[ 1 ];
    m_slope[ 1 ] = sunDirection[ 2 ] / sunDirection[ 1 ];
    Float32 constants[ MATERIAL::CCloudField::ShadowConstantCount ][ 4 ];
    clouds.GetShadowConstants( sunDirection, m_centre, DefaultExtent, Size, constants );
    Ogre::GpuProgramParametersSharedPtr parameters = COgreNextQuadPass::GetParameters( m_material );
    for ( UInt32 i=0; i<MATERIAL::CCloudField::ShadowConstantCount; ++i )
        parameters->setNamedConstant( MATERIAL::CCloudField::GetShadowConstantName( i ), Ogre::Vector4( constants[ i ][ 0 ], constants[ i ][ 1 ], constants[ i ][ 2 ], constants[ i ][ 3 ] ) );
    m_hasMap = m_pass.Draw( problem );
    return m_hasMap;
}

/*-------------------------------------------------------------------------*/

void
COgreNextCloudShadow::SetActive( bool isActive )
{GUCEF_TRACE;

    m_isActive = isActive;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCloudShadow::IsActive( void ) const
{GUCEF_TRACE;

    return m_isActive && m_hasMap;
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
COgreNextCloudShadow::GetMap( void ) const
{GUCEF_TRACE;

    return m_map;
}

/*-------------------------------------------------------------------------*/

void
COgreNextCloudShadow::GetCentre( Float32 centre[ 2 ] ) const
{GUCEF_TRACE;

    centre[ 0 ] = m_centre[ 0 ];
    centre[ 1 ] = m_centre[ 1 ];
}

/*-------------------------------------------------------------------------*/

void
COgreNextCloudShadow::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& )
{GUCEF_TRACE;

    if ( casterPass || !IsActive() )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    hlms._setProperty( ShadowProperty, 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextCloudShadow::GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool ) const
{GUCEF_TRACE;

    return 0 != Ogre::Hlms::getProperty( properties, ShadowProperty ) ? 1 : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextCloudShadow::SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool, Int32 firstSlot )
{GUCEF_TRACE;

    if ( 0 != Ogre::Hlms::getProperty( properties, ShadowProperty ) )
        hlms._setTextureReg( Ogre::PixelShader, ShadowTextureName, firstSlot );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCloudShadow::BindTextures( Ogre::CommandBuffer& commandBuffer, bool, UInt32 firstSlot )
{GUCEF_TRACE;

    *commandBuffer.addCommand< Ogre::CbTexture >() = Ogre::CbTexture( (Ogre::uint16) firstSlot, m_map, m_samplerblock );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextCloudShadow::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& ) const
{GUCEF_TRACE;

    return casterPass || !IsActive() ? 0 : PassVectorCount * 4 * sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextCloudShadow::WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool, bool, Ogre::SceneManager& sceneManager, Float32* data )
{GUCEF_TRACE;

    data[ 0 ] = m_centre[ 0 ];
    data[ 1 ] = m_centre[ 1 ];
    data[ 2 ] = m_slope[ 0 ];
    data[ 3 ] = m_slope[ 1 ];
    data[ 4 ] = m_sky->GetClouds().GetClouds().bottomAltitude;
    data[ 5 ] = 1.0f / DefaultExtent;
    data[ 6 ] = data[ 7 ] = 0.0f;

    // the place of the sun among the directional lights of the shader
    const Ogre::Light* lights[ MaxDirectionalLights ];
    const UInt32 count = GetDirectionalLights( shadowNode, sceneManager, lights, MaxDirectionalLights );
    data[ 8 ] = -1.0f;
    data[ 9 ] = data[ 10 ] = data[ 11 ] = 0.0f;
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( lights[ i ] == m_sun )
            data[ 8 ] = (Float32) i;
    }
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
