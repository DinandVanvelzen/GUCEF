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
#include <string.h>

#include "OgreCamera.h"
#include "OgreGpuProgramParams.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsSamplerblock.h"
#include "OgreLight.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreTextureGpu.h"
#include "OgreTextureUnitState.h"
#include "CommandBuffer/OgreCbTexture.h"
#include "CommandBuffer/OgreCommandBuffer.h"
#include "Compositor/OgreCompositorNodeDef.h"
#include "Compositor/OgreCompositorShadowNode.h"
#include "Compositor/Pass/PassQuad/OgreCompositorPassQuadDef.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#include "pluginglueOGRENEXT_COgreNextQuadPass.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTQUADPASS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H
#include "pluginglueOGRENEXT_COgreNextScreenSpace.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVOLUMETRICFOG_H
#include "pluginglueOGRENEXT_COgreNextVolumetricFog.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVOLUMETRICFOG_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVOLUMETRICFOG_H ? */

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

const char* const FogProperty = "gucef_volumetric_fog";
const char* const ShaderSource = "GucefPostProcess";
const char* const TextureNames[] = { "sceneTex", "depthTex", "auxTex", "auxTex2", "injectTex" };
const char* const TableNames[] = { "LookFogInject", "LookFogRadiance", "LookFogTransmittance" };
const char* const TableTextures[] = { "gucefVolumeInject", "gucefVolumeRadiance", "gucefVolumeTransmittance" };

const UInt32 PassVectorCount = 3;

// in depth of the shadow map: cells are far larger than its texels
const Float32 ShadowBias = 0.002f;

void
Set( Float32 out[ 4 ], Float32 x, Float32 y, Float32 z, Float32 w )
{GUCEF_TRACE;

    out[ 0 ] = x;
    out[ 1 ] = y;
    out[ 2 ] = z;
    out[ 3 ] = w;
}

Float32
GetStrength( const Ogre::Light& light )
{GUCEF_TRACE;

    const Ogre::ColourValue& colour = light.getDiffuseColour();
    const Float32 largest = colour.r > colour.g ? ( colour.r > colour.b ? colour.r : colour.b ) : ( colour.g > colour.b ? colour.g : colour.b );
    return largest * light.getPowerScale();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextVolumetricFog::COgreNextVolumetricFog( void )
    : COgreNextHlmsPassFeature( Order )
    , m_name()
    , m_viewDepth( GUCEF_NULL )
    , m_samplerblock( GUCEF_NULL )
    , m_settings()
    , m_lightCount( 0 )
    , m_shadowMapCount( 0 )
    , m_isActive( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TableCount; ++i )
        m_tables[ i ] = GUCEF_NULL;
    m_size[ 0 ] = m_size[ 1 ] = 1.0f;
    memset( &m_lights, 0, sizeof( m_lights ) );
}

/*-------------------------------------------------------------------------*/

COgreNextVolumetricFog::~COgreNextVolumetricFog()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

const char* const*
COgreNextVolumetricFog::GetTableNames( void )
{GUCEF_TRACE;

    return TableNames;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreNextVolumetricFog::GetMaterialName( UInt32 material ) const
{GUCEF_TRACE;

    return m_name + "/Pass" + CORE::ToString( material );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextVolumetricFog::Create( const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    Release();
    m_name = name;
    static const UInt32 textureCounts[ MATERIAL_COUNT ] = { 3, 1, 1, 5 };
    for ( UInt32 i=0; i<MATERIAL_COUNT; ++i )
    {
        // the passes 7 to 10 of GucefPostProcess.any
        const CORE::CString defines = "GUCEF_POST_PASS=" + CORE::ToString( i + 7 ) + ( MATERIAL_INJECT == i ? ",GUCEF_FOG_SHADOWS=1" : "" );
        m_materials[ i ] = COgreNextQuadPass::MakeMaterial( GetMaterialName( i ), ShaderSource, TextureNames, textureCounts[ i ], defines, "GucefBloom", problem );
        if ( !m_materials[ i ] )
        {
            Release();
            return false;
        }
    }
    Ogre::HlmsManager* hlmsManager = Ogre::Root::getSingleton().getHlmsManager();
    Ogre::HlmsSamplerblock samplerblock;
    samplerblock.setAddressingMode( Ogre::TAM_CLAMP );
    samplerblock.setFiltering( Ogre::TFO_NONE );
    m_samplerblock = hlmsManager->getSamplerblock( samplerblock );
    // depths, and the cells that the other passes take one by one
    Ogre::Pass* inject = m_materials[ MATERIAL_INJECT ]->getTechnique( 0 )->getPass( 0 );
    for ( UInt32 i=0; i<3; ++i )
        inject->getTextureUnitState( i )->setSamplerblock( *m_samplerblock );
    m_materials[ MATERIAL_COMPOSITE ]->getTechnique( 0 )->getPass( 0 )->getTextureUnitState( 1 )->setSamplerblock( *m_samplerblock );
    hlmsManager->destroySamplerblock( m_samplerblock );
    samplerblock.setFiltering( Ogre::TFO_BILINEAR );
    m_samplerblock = hlmsManager->getSamplerblock( samplerblock );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextVolumetricFog::Release( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MATERIAL_COUNT; ++i )
    {
        m_materials[ i ].reset();
        if ( !m_name.IsNULLOrEmpty() )
            COgreNextQuadPass::RemoveMaterial( GetMaterialName( i ) );
    }
    if ( GUCEF_NULL != m_samplerblock )
        Ogre::Root::getSingleton().getHlmsManager()->destroySamplerblock( m_samplerblock );
    m_samplerblock = GUCEF_NULL;
    SetTextures( GUCEF_NULL, GUCEF_NULL );
    m_isActive = false;
    m_name.Clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextVolumetricFog::IsCreated( void ) const
{GUCEF_TRACE;

    return !m_name.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextVolumetricFog::GetSlicesPerRow( const MATERIAL::CVolumetricFogSettings& settings )
{GUCEF_TRACE;

    return (UInt32) ceilf( sqrtf( (Float32) settings.gridDepth ) );
}

/*-------------------------------------------------------------------------*/

void
COgreNextVolumetricFog::AddTextures( Ogre::CompositorNodeDef& node, const MATERIAL::CVolumetricFogSettings& settings )
{GUCEF_TRACE;

    const UInt32 perRow = GetSlicesPerRow( settings );
    const UInt32 rows = ( settings.gridDepth + perRow - 1 ) / perRow;
    for ( UInt32 i=0; i<TableCount; ++i )
        COgreNextQuadPass::AddTexture( node, TableNames[ i ], Ogre::PFG_RGBA16_FLOAT, settings.gridWidth * perRow, settings.gridHeight * rows );
}

/*-------------------------------------------------------------------------*/

void
COgreNextVolumetricFog::AddPasses( Ogre::CompositorNodeDef& node, const char* scene, const char* viewDepth, const char* target ) const
{GUCEF_TRACE;

    COgreNextQuadPass::Add( node, TableNames[ 0 ], GetMaterialName( MATERIAL_INJECT ), GUCEF_NULL );
    Ogre::CompositorPassQuadDef* inject = static_cast< Ogre::CompositorPassQuadDef* >( node.getTargetPass( node.getNumTargetPasses() - 1 )->getCompositorPassesNonConst().back() );
    // the shadow maps are not textures of the node
    inject->mAnalyzeAllTextureLayouts = true;
    inject->mIdentifier = PassIdentifier;
    COgreNextQuadPass::Add( node, TableNames[ 1 ], GetMaterialName( MATERIAL_RADIANCE ), TableNames[ 0 ] );
    COgreNextQuadPass::Add( node, TableNames[ 2 ], GetMaterialName( MATERIAL_TRANSMITTANCE ), TableNames[ 0 ] );
    const char* const sources[ 5 ] = { scene, viewDepth, TableNames[ 1 ], TableNames[ 2 ], TableNames[ 0 ] };
    COgreNextQuadPass::Add( node, target, GetMaterialName( MATERIAL_COMPOSITE ), sources, 5, false );
}

/*-------------------------------------------------------------------------*/

void
COgreNextVolumetricFog::SetTextures( Ogre::CompositorNode* node, Ogre::TextureGpu* viewDepth )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TableCount; ++i )
        m_tables[ i ] = COgreNextQuadPass::FindTexture( node, TableNames[ i ] );
    m_viewDepth = viewDepth;
}

/*-------------------------------------------------------------------------*/

void
COgreNextVolumetricFog::Update( const Ogre::Camera& camera, const MATERIAL::CVolumetricFogSettings& settings, UInt32 width, UInt32 height )
{GUCEF_TRACE;

    if ( !IsCreated() || 0 == width || 0 == height )
        return;
    m_settings = settings;
    m_size[ 0 ] = (Float32) width;
    m_size[ 1 ] = (Float32) height;
    const Ogre::Vector4 size( m_size[ 0 ], m_size[ 1 ], 1.0f / m_size[ 0 ], 1.0f / m_size[ 1 ] );
    const Ogre::Vector4 projection = COgreNextScreenSpace::GetProjectionParams( camera );
    const Float32* s = settings.scattering;
    const Float32* a = settings.absorption;
    for ( UInt32 i=0; i<MATERIAL_COUNT; ++i )
    {
        Ogre::GpuProgramParametersSharedPtr parameters = COgreNextQuadPass::GetParameters( m_materials[ i ] );
        parameters->setNamedConstant( "texSize", size );
        parameters->setNamedConstant( "projXY", projection );
        parameters->setNamedConstant( "fogGrid", Ogre::Vector4( (Ogre::Real) settings.gridWidth, (Ogre::Real) settings.gridHeight, (Ogre::Real) settings.gridDepth, (Ogre::Real) GetSlicesPerRow( settings ) ) );
        parameters->setNamedConstant( "fogScatter", Ogre::Vector4( s[ 0 ], s[ 1 ], s[ 2 ], settings.anisotropy ) );
        parameters->setNamedConstant( "fogAbsorb", Ogre::Vector4( a[ 0 ], a[ 1 ], a[ 2 ], settings.heightFalloff ) );
        parameters->setNamedConstant( "fogAmbient", Ogre::Vector4( settings.ambient[ 0 ], settings.ambient[ 1 ], settings.ambient[ 2 ], settings.height ) );
        parameters->setNamedConstant( "fogRange", Ogre::Vector4( settings.start, settings.range, (Ogre::Real) settings.gridDepth, 0.0f ) );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextVolumetricFog::AddShadowMaps( const Ogre::CompositorShadowNode& shadowNode, const Ogre::Light& light, UInt32 index )
{GUCEF_TRACE;

    const size_t mapCount = shadowNode.getDefinition()->getNumShadowTextureDefinitions();
    size_t first = 0;
    while ( first < mapCount && !( shadowNode.isShadowMapIdxActive( first ) && &light == shadowNode.getLightAssociatedWith( first ) ) )
        ++first;
    UInt32 count = 0;
    const Ogre::vector< Ogre::Real >::type* splits = GUCEF_NULL;
    for ( size_t map=first; map<mapCount && m_shadowMapCount + count < MaxShadowMaps && shadowNode.isShadowMapIdxActive( map ) && &light == shadowNode.getLightAssociatedWith( map ); ++map )
    {
        const UInt32 texture = shadowNode.getIndexToContiguousShadowMapTex( map );
        if ( texture > 1 )
            break;
        if ( 0 == count )
            splits = shadowNode.getPssmSplits( map );
        const UInt32 place = m_shadowMapCount + count;
        const Ogre::Matrix4 matrix = shadowNode.getViewProjectionMatrix( map );
        for ( UInt32 row=0; row<4; ++row )
            for ( UInt32 c=0; c<4; ++c )
                m_lights.shadowRows[ place * 4 + row ][ c ] = matrix[ row ][ c ];
        const Float32 end = GUCEF_NULL != splits && count + 1 < splits->size() ? (Float32) (*splits)[ count + 1 ] : 1.0e9f;
        Set( m_lights.shadowInfo[ place ], end, (Float32) texture, ShadowBias, Ogre::Root::getSingleton().getRenderSystem()->isReverseDepth() ? 1.0f : 0.0f );
        ++count;
    }
    if ( 0 == count )
        return;
    m_lights.colour[ index ][ 3 ] = (Float32) m_shadowMapCount;
    m_lights.direction[ index ][ 3 ] = (Float32) count;
    m_shadowMapCount += count;
}

/*-------------------------------------------------------------------------*/

void
COgreNextVolumetricFog::UpdateLights( Ogre::SceneManager& sceneManager, const Ogre::Camera& camera, const Ogre::CompositorShadowNode* shadowNode )
{GUCEF_TRACE;

    m_lightCount = 0;
    m_shadowMapCount = 0;
    if ( !IsCreated() )
        return;

    // the strongest ones, in the order of their strength
    const Ogre::LightArray& all = sceneManager.getGlobalLightList().lights;
    const Ogre::Light* lights[ MaxLights ];
    const UInt32 maxCount = m_settings.maxLights < MaxLights ? m_settings.maxLights : (UInt32) MaxLights;
    for ( size_t i=0; i<all.size(); ++i )
    {
        const Ogre::Light* light = all[ i ];
        if ( Ogre::Light::LT_DIRECTIONAL != light->getType() && Ogre::Light::LT_POINT != light->getType() && Ogre::Light::LT_SPOTLIGHT != light->getType() )
            continue;
        const Float32 strength = GetStrength( *light );
        if ( strength <= 0.0f )
            continue;
        UInt32 place = m_lightCount;
        while ( place > 0 && GetStrength( *lights[ place - 1 ] ) < strength )
            --place;
        if ( place >= maxCount )
            continue;
        if ( m_lightCount < maxCount )
            ++m_lightCount;
        for ( UInt32 k=m_lightCount-1; k>place; --k )
            lights[ k ] = lights[ k - 1 ];
        lights[ place ] = light;
    }

    for ( UInt32 i=0; i<m_lightCount; ++i )
    {
        const Ogre::Light& light = *lights[ i ];
        const Ogre::Light::LightTypes type = light.getType();
        const Ogre::ColourValue colour = light.getDiffuseColour() * light.getPowerScale();
        const Ogre::Vector3 direction = light.getDerivedDirection();
        const Ogre::Vector3 position = Ogre::Light::LT_DIRECTIONAL == type ? Ogre::Vector3::ZERO : light.getParentNode()->_getDerivedPosition();
        Set( m_lights.position[ i ], position.x, position.y, position.z, Ogre::Light::LT_DIRECTIONAL == type ? 0.0f : ( Ogre::Light::LT_SPOTLIGHT == type ? 2.0f : 1.0f ) );
        Set( m_lights.colour[ i ], colour.r, colour.g, colour.b, -1.0f );
        Set( m_lights.direction[ i ], direction.x, direction.y, direction.z, 0.0f );
        Set( m_lights.attenuation[ i ], light.getAttenuationRange(), light.getAttenuationConstant(), light.getAttenuationLinear(), light.getAttenuationQuadric() );
        Set( m_lights.spot[ i ], cosf( light.getSpotlightInnerAngle().valueRadians() * 0.5f ), cosf( light.getSpotlightOuterAngle().valueRadians() * 0.5f ), light.getSpotlightFalloff(), 0.0f );
        if ( GUCEF_NULL != shadowNode && light.getCastShadows() && Ogre::Light::LT_POINT != type )
            AddShadowMaps( *shadowNode, light, i );
    }

    // a texture that nothing was drawn into cannot be bound, so without a shadow map the depth of the scene takes its place
    Ogre::Pass* pass = m_materials[ MATERIAL_INJECT ]->getTechnique( 0 )->getPass( 0 );
    for ( UInt32 i=0; i<3; ++i )
    {
        Ogre::TextureGpu* texture = m_viewDepth;
        if ( i > 0 && m_shadowMapCount > 0 )
        {
            const Ogre::TextureGpuVec& maps = shadowNode->getContiguousShadowMapTex();
            texture = maps[ i - 1 < maps.size() ? i - 1 : 0 ];
        }
        pass->getTextureUnitState( i )->setTexture( texture );
    }

    Ogre::GpuProgramParametersSharedPtr parameters = COgreNextQuadPass::GetParameters( m_materials[ MATERIAL_INJECT ] );
    const Ogre::Vector3 eye = camera.getDerivedPosition();
    const Ogre::Vector3 axes[ 3 ] = { camera.getDerivedRight(), camera.getDerivedUp(), camera.getDerivedDirection() };
    Float32 axisValues[ 3 ][ 4 ];
    for ( UInt32 i=0; i<3; ++i )
        Set( axisValues[ i ], axes[ i ].x, axes[ i ].y, axes[ i ].z, 0.0f );
    parameters->setNamedConstant( "effect0", Ogre::Vector4( (Ogre::Real) m_lightCount, 0.0f, 0.0f, 0.0f ) );
    parameters->setNamedConstant( "cameraPosition", Ogre::Vector4( eye.x, eye.y, eye.z, 1.0f ) );
    parameters->setNamedConstant( "cameraAxes", axisValues[ 0 ], 3, 4 );
    parameters->setNamedConstant( "lightPosition", m_lights.position[ 0 ], MaxLights, 4 );
    parameters->setNamedConstant( "lightColour", m_lights.colour[ 0 ], MaxLights, 4 );
    parameters->setNamedConstant( "lightDirection", m_lights.direction[ 0 ], MaxLights, 4 );
    parameters->setNamedConstant( "lightAtten", m_lights.attenuation[ 0 ], MaxLights, 4 );
    parameters->setNamedConstant( "lightSpot", m_lights.spot[ 0 ], MaxLights, 4 );
    parameters->setNamedConstant( "shadowRows", m_lights.shadowRows[ 0 ], MaxShadowMaps * 4, 4 );
    parameters->setNamedConstant( "shadowInfo", m_lights.shadowInfo[ 0 ], MaxShadowMaps, 4 );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextVolumetricFog::GetLightCount( void ) const
{GUCEF_TRACE;

    return m_lightCount;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextVolumetricFog::GetShadowMapCount( void ) const
{GUCEF_TRACE;

    return m_shadowMapCount;
}

/*-------------------------------------------------------------------------*/

void
COgreNextVolumetricFog::SetActive( bool isActive )
{GUCEF_TRACE;

    m_isActive = isActive && GUCEF_NULL != m_tables[ 0 ];
}

/*-------------------------------------------------------------------------*/

bool
COgreNextVolumetricFog::IsActive( void ) const
{GUCEF_TRACE;

    return m_isActive;
}

/*-------------------------------------------------------------------------*/

void
COgreNextVolumetricFog::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& )
{GUCEF_TRACE;

    if ( casterPass || !m_isActive )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    hlms._setProperty( FogProperty, 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextVolumetricFog::GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool ) const
{GUCEF_TRACE;

    return 0 != Ogre::Hlms::getProperty( properties, FogProperty ) ? TableCount : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextVolumetricFog::SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool, Int32 firstSlot )
{GUCEF_TRACE;

    if ( 0 == Ogre::Hlms::getProperty( properties, FogProperty ) )
        return;
    for ( UInt32 i=0; i<TableCount; ++i )
        hlms._setTextureReg( Ogre::PixelShader, TableTextures[ i ], firstSlot + (Int32) i );
}

/*-------------------------------------------------------------------------*/

void
COgreNextVolumetricFog::BindTextures( Ogre::CommandBuffer& commandBuffer, bool, UInt32 firstSlot )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TableCount; ++i )
        *commandBuffer.addCommand< Ogre::CbTexture >() = Ogre::CbTexture( (Ogre::uint16) ( firstSlot + i ), m_tables[ i ], m_samplerblock );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextVolumetricFog::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& ) const
{GUCEF_TRACE;

    return casterPass || !m_isActive ? 0 : PassVectorCount * 4 * sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextVolumetricFog::WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager&, Float32* data )
{GUCEF_TRACE;

    Set( data, (Float32) m_settings.gridWidth, (Float32) m_settings.gridHeight, (Float32) m_settings.gridDepth, (Float32) GetSlicesPerRow( m_settings ) );
    Set( data + 4, m_settings.scattering[ 0 ] + m_settings.absorption[ 0 ], m_settings.scattering[ 1 ] + m_settings.absorption[ 1 ], m_settings.scattering[ 2 ] + m_settings.absorption[ 2 ], 0.0f );
    Set( data + 8, m_settings.start, m_settings.range, 1.0f / m_size[ 0 ], 1.0f / m_size[ 1 ] );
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
