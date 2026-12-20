/*
 *  pluginglueOGRE: the baked lighting sub render state of the run time shader system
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

#include "OgrePass.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"
#include "OgreStringConverter.h"
#include "OgreShaderFFPRenderState.h"
#include "OgreShaderProgramSet.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"
#include "OgreShaderRenderState.h"
#include "OgreShaderGenerator.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyAmbientSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyReflectionSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H
#include "pluginglueOGRE_CSubsurfaceCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CBakedLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H ? */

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

/** The id of the lightmap coordinate that the vertex program hands to the fragment program, of this state only */
const int LightmapUvContent = Ogre::RTShader::Parameter::SPC_CUSTOM_CONTENT_BEGIN + 2121;

/** The id of the per instance lightmap and shadow map biases that the vertex program hands to the fragment program */
const int InstanceBiasContent = Ogre::RTShader::Parameter::SPC_CUSTOM_CONTENT_BEGIN + 2122;

const char* const LightmapNames[] = { "none", "unreal_hq", "unreal_lq", "linear", "linear_directional" };
const char* const ShadowNames[] = { "none", "distance_field", "shadowmask" };
const char* const MipsNames[] = { "unreal", "unity", "filament" };

template< UInt32 N >
bool
FindName( const char* const ( &names )[ N ], const Ogre::String& value, UInt32& index )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<N; ++i )
    {
        if ( value == names[ i ] )
        {
            index = i;
            return true;
        }
    }
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CBakedLightingSubRenderState::MaxLights;
const UInt32 CBakedLightingSubRenderState::MaxReflections;
const UInt32 CBakedLightingSubRenderState::CustomParameterBase;

/*-------------------------------------------------------------------------*/

const Ogre::String&
CBakedLightingSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName = "GucefBakedLighting";
    return typeName;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CBakedLightingSubRenderState::GetReflectionWeightName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gucefBakedReflectionWeight";
    return name;
}

/*-------------------------------------------------------------------------*/

size_t
CBakedLightingSubRenderState::GetCustomParameterIndex( UInt32 slot )
{GUCEF_TRACE;

    return (size_t) CustomParameterBase + slot;
}

/*-------------------------------------------------------------------------*/

CBakedLightingSubRenderState::CBakedLightingSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_lightmap( LIGHTMAP_NONE )
    , m_uvSet( 1 )
    , m_instanceBiasTexCoord( 0 )
    , m_shadow( SHADOW_NONE )
    , m_lightCount( 0 )
    , m_usesProbes( false )
    , m_reflectionCount( 0 )
    , m_lightmapTexture()
    , m_directionTexture()
    , m_shadowTexture()
    , m_skyOcclusionTexture()
    , m_ambientOcclusionTexture()
    , m_isDirectionalSpecular( true )
    , m_isPbr( false )
    , m_isReflectionMixing( false )
    , m_group( Ogre::RGN_AUTODETECT )
    , m_lightmapSampler( -1 )
    , m_directionSampler( -1 )
    , m_shadowSampler( -1 )
    , m_dfgSampler( -1 )
    , m_skyOcclusionSampler( -1 )
    , m_ambientOcclusionSampler( -1 )
    , m_sharedParameters()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MaxReflections; ++i )
    {
        m_mips[ i ] = MIPS_FILAMENT;
        m_cubeSamplers[ i ] = -1;
    }
    for ( UInt32 i=0; i<CSkyAmbientSubRenderState::SharedConstantCount; ++i )
        m_sharedIndices[ i ] = 0;
}

/*-------------------------------------------------------------------------*/

CBakedLightingSubRenderState::~CBakedLightingSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CBakedLightingSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CBakedLightingSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    // after the Cook Torrance lighting made the "pixel" parameters (FFP_LIGHTING), before GucefSkyReflection (FFP_LIGHTING + 10)
    // which reads the reflection weight; not FFP_LIGHTING itself: a state of that order replaces the lighting
    return Ogre::RTShader::FFP_LIGHTING + 5;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CBakedLightingSubRenderState& other = static_cast< const CBakedLightingSubRenderState& >( rhs );
    m_lightmap = other.m_lightmap;
    m_uvSet = other.m_uvSet;
    m_instanceBiasTexCoord = other.m_instanceBiasTexCoord;
    m_shadow = other.m_shadow;
    m_lightCount = other.m_lightCount;
    m_usesProbes = other.m_usesProbes;
    m_reflectionCount = other.m_reflectionCount;
    m_lightmapTexture = other.m_lightmapTexture;
    m_directionTexture = other.m_directionTexture;
    m_shadowTexture = other.m_shadowTexture;
    m_skyOcclusionTexture = other.m_skyOcclusionTexture;
    m_ambientOcclusionTexture = other.m_ambientOcclusionTexture;
    m_isDirectionalSpecular = other.m_isDirectionalSpecular;
    m_isPbr = other.m_isPbr;
    m_isReflectionMixing = other.m_isReflectionMixing;
    m_group = other.m_group;
    m_lightmapSampler = other.m_lightmapSampler;
    m_directionSampler = other.m_directionSampler;
    m_shadowSampler = other.m_shadowSampler;
    m_dfgSampler = other.m_dfgSampler;
    m_skyOcclusionSampler = other.m_skyOcclusionSampler;
    m_ambientOcclusionSampler = other.m_ambientOcclusionSampler;
    for ( UInt32 i=0; i<MaxReflections; ++i )
    {
        m_mips[ i ] = other.m_mips[ i ];
        m_cubes[ i ] = other.m_cubes[ i ];
        m_cubeSamplers[ i ] = other.m_cubeSamplers[ i ];
    }
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingSubRenderState::setParameter( const Ogre::String& name, const Ogre::String& value )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( name == "lightmap" )
    {
        if ( !FindName( LightmapNames, value, index ) )
            return false;
        m_lightmap = (ELightmap) index;
        return true;
    }
    if ( name == "shadow" )
    {
        if ( !FindName( ShadowNames, value, index ) )
            return false;
        m_shadow = (EShadow) index;
        return true;
    }
    if ( name == "mips" || name == "mips0" || name == "mips1" )
    {
        if ( !FindName( MipsNames, value, index ) )
            return false;
        if ( name != "mips1" )
            m_mips[ 0 ] = (EMips) index;
        if ( name != "mips0" )
            m_mips[ 1 ] = (EMips) index;
        return true;
    }
    if ( name == "instance_biases" )
    {
        UInt32 texCoord = 0;
        if ( !Ogre::StringConverter::parse( value, texCoord ) || texCoord > 7 )
            return false;
        m_instanceBiasTexCoord = texCoord;
        return true;
    }
    if ( name == "uv" || name == "stationary" || name == "reflection" )
    {
        UInt32 number = 0;
        if ( !Ogre::StringConverter::parse( value, number ) )
            return false;
        if ( name == "uv" && number < 8 )
            m_uvSet = number;
        else if ( name == "stationary" && number <= MaxLights )
            m_lightCount = number;
        else if ( name == "reflection" && number <= MaxReflections )
            m_reflectionCount = number;
        else
            return false;
        return true;
    }
    if ( name == "probes" )
    {
        if ( value != "on" && value != "off" && value != "sh" && value != "none" )
            return false;
        m_usesProbes = value == "on" || value == "sh";
        return true;
    }
    if ( name == "reflection_mixing" )
    {
        if ( value != "on" && value != "off" )
            return false;
        m_isReflectionMixing = value == "on";
        return true;
    }
    if ( name == "directional_specular" )
    {
        if ( value != "on" && value != "off" )
            return false;
        m_isDirectionalSpecular = value == "on";
        return true;
    }
    if ( name == "lightmap_texture" )
        m_lightmapTexture = value;
    else if ( name == "direction_texture" )
        m_directionTexture = value;
    else if ( name == "shadow_texture" )
        m_shadowTexture = value;
    else if ( name == "sky_occlusion_texture" )
        m_skyOcclusionTexture = value;
    else if ( name == "ambient_occlusion_texture" )
        m_ambientOcclusionTexture = value;
    else if ( name == "cube0" )
        m_cubes[ 0 ] = value;
    else if ( name == "cube1" )
        m_cubes[ 1 ] = value;
    else if ( name == "group" )
        m_group = value;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingSubRenderState::SetInstanceBiases( UInt32 texCoord )
{GUCEF_TRACE;

    m_instanceBiasTexCoord = texCoord <= 7 ? texCoord : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CBakedLightingSubRenderState::GetInstanceBiases( void ) const
{GUCEF_TRACE;

    return m_instanceBiasTexCoord;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingSubRenderState::HasDiffuse( void ) const
{GUCEF_TRACE;

    return LIGHTMAP_NONE != m_lightmap || m_usesProbes;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingSubRenderState::SetLightmap( ELightmap lightmap, UInt32 uvSet, const Ogre::String& texture, const Ogre::String& directionTexture )
{GUCEF_TRACE;

    m_lightmap = lightmap;
    m_uvSet = uvSet;
    m_lightmapTexture = texture;
    m_directionTexture = directionTexture;
}

/*-------------------------------------------------------------------------*/

CBakedLightingSubRenderState::ELightmap
CBakedLightingSubRenderState::GetLightmap( void ) const
{GUCEF_TRACE;

    return m_lightmap;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingSubRenderState::SetShadow( EShadow shadow, const Ogre::String& texture )
{GUCEF_TRACE;

    m_shadow = shadow;
    m_shadowTexture = texture;
}

/*-------------------------------------------------------------------------*/

CBakedLightingSubRenderState::EShadow
CBakedLightingSubRenderState::GetShadow( void ) const
{GUCEF_TRACE;

    return m_shadow;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingSubRenderState::SetStationaryLightCount( UInt32 count )
{GUCEF_TRACE;

    m_lightCount = count < MaxLights ? count : MaxLights;
}

/*-------------------------------------------------------------------------*/

UInt32
CBakedLightingSubRenderState::GetStationaryLightCount( void ) const
{GUCEF_TRACE;

    return m_lightCount;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingSubRenderState::SetUsesProbes( bool usesProbes )
{GUCEF_TRACE;

    m_usesProbes = usesProbes;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingSubRenderState::GetUsesProbes( void ) const
{GUCEF_TRACE;

    return m_usesProbes;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingSubRenderState::SetReflection( UInt32 index, const Ogre::String& cube, EMips mips )
{GUCEF_TRACE;

    if ( index >= MaxReflections )
        return;
    m_cubes[ index ] = cube;
    m_mips[ index ] = mips;
    m_reflectionCount = cube.empty() ? index : ( index + 1 > m_reflectionCount ? index + 1 : m_reflectionCount );
}

/*-------------------------------------------------------------------------*/

UInt32
CBakedLightingSubRenderState::GetReflectionCount( void ) const
{GUCEF_TRACE;

    return m_reflectionCount;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingSubRenderState::SetReflectionMixing( bool isMixing )
{GUCEF_TRACE;

    m_isReflectionMixing = isMixing;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingSubRenderState::IsReflectionMixing( void ) const
{GUCEF_TRACE;

    return m_isReflectionMixing;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingSubRenderState::SetSkyOcclusion( const Ogre::String& texture )
{GUCEF_TRACE;

    m_skyOcclusionTexture = texture;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CBakedLightingSubRenderState::GetSkyOcclusion( void ) const
{GUCEF_TRACE;

    return m_skyOcclusionTexture;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingSubRenderState::SetAmbientOcclusion( const Ogre::String& texture )
{GUCEF_TRACE;

    m_ambientOcclusionTexture = texture;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CBakedLightingSubRenderState::GetAmbientOcclusion( void ) const
{GUCEF_TRACE;

    return m_ambientOcclusionTexture;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingSubRenderState::SetDirectionalSpecular( bool isSpecular )
{GUCEF_TRACE;

    m_isDirectionalSpecular = isSpecular;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingSubRenderState::IsDirectionalSpecular( void ) const
{GUCEF_TRACE;

    return m_isDirectionalSpecular;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingSubRenderState::SetResourceGroup( const Ogre::String& group )
{GUCEF_TRACE;

    m_group = group;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingSubRenderState::AddTexture( Ogre::Pass* dstPass, const Ogre::String& name, Ogre::TextureType type, bool isFiltered, Int32& samplerIndex )
{GUCEF_TRACE;

    Ogre::TexturePtr texture;
    try
    {
        texture = Ogre::TextureManager::getSingleton().load( name, m_group, type, Ogre::TEX_TYPE_2D == type ? 0 : Ogre::MIP_DEFAULT );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CBakedLightingSubRenderState: The texture " << name << " is not available, no baked lighting: " << e.getDescription() );
        return false;
    }
    Ogre::TextureUnitState* unit = dstPass->createTextureUnitState();
    unit->setTexture( texture );
    unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
    unit->setTextureFiltering( isFiltered ? Ogre::TFO_TRILINEAR : Ogre::TFO_BILINEAR );
    unit->setHardwareGammaEnabled( false );
    samplerIndex = (Int32) dstPass->getNumTextureUnitStates() - 1;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    m_lightmapSampler = m_directionSampler = m_shadowSampler = m_dfgSampler = m_skyOcclusionSampler = m_ambientOcclusionSampler = -1;
    m_isPbr = false;
    for ( UInt32 i=0; i<MaxReflections; ++i )
        m_cubeSamplers[ i ] = -1;
    m_materialName.clear();
    if ( GUCEF_NULL != srcPass && GUCEF_NULL != srcPass->getParent() && GUCEF_NULL != srcPass->getParent()->getParent() )
        m_materialName = srcPass->getParent()->getParent()->getName();
    if ( GUCEF_NULL == renderState || GUCEF_NULL == srcPass || GUCEF_NULL == dstPass || !srcPass->getLightingEnabled() )
        return false;
    // an unlit pass takes no baked light
    if ( CPbrLightingSubRenderState::IsUnlit( *renderState ) )
        return false;
    // the mixed lights and the reflections belong to the metal roughness lighting
    const bool isPbr = GUCEF_NULL != renderState->getSubRenderState( Ogre::RTShader::SRS_COOK_TORRANCE_LIGHTING ) ||
                       ( GUCEF_NULL != renderState->getSubRenderState( CPbrLightingSubRenderState::GetTypeName() ) && !CPbrLightingSubRenderState::IsHair( *renderState ) );
    m_isPbr = isPbr;
    if ( LIGHTMAP_NONE != m_lightmap && !AddTexture( dstPass, m_lightmapTexture, Ogre::TEX_TYPE_2D, false, m_lightmapSampler ) )
        return false;
    if ( LIGHTMAP_LINEAR_DIRECTIONAL == m_lightmap && !AddTexture( dstPass, m_directionTexture, Ogre::TEX_TYPE_2D, false, m_directionSampler ) )
        return false;
    if ( LIGHTMAP_NONE != m_lightmap && !m_skyOcclusionTexture.empty() && !AddTexture( dstPass, m_skyOcclusionTexture, Ogre::TEX_TYPE_2D, false, m_skyOcclusionSampler ) )
        return false;
    // without the metal roughness lighting there is nothing that the mask lowers
    if ( isPbr && LIGHTMAP_NONE != m_lightmap && !m_ambientOcclusionTexture.empty() && !AddTexture( dstPass, m_ambientOcclusionTexture, Ogre::TEX_TYPE_2D, false, m_ambientOcclusionSampler ) )
        return false;
    if ( 0 < m_lightCount && SHADOW_NONE != m_shadow && !AddTexture( dstPass, m_shadowTexture, Ogre::TEX_TYPE_2D, false, m_shadowSampler ) )
        return false;
    if ( isPbr && 0 < m_reflectionCount )
    {
        if ( !AddTexture( dstPass, CSkyReflectionSubRenderState::GetDfgTableName(), Ogre::TEX_TYPE_2D, false, m_dfgSampler ) )
        {
            // the table is in the internal group of the shader system
            const Ogre::String group = m_group;
            m_group = Ogre::RGN_INTERNAL;
            const bool isAdded = AddTexture( dstPass, CSkyReflectionSubRenderState::GetDfgTableName(), Ogre::TEX_TYPE_2D, false, m_dfgSampler );
            m_group = group;
            if ( !isAdded )
                return false;
        }
        for ( UInt32 i=0; i<m_reflectionCount; ++i )
        {
            if ( !AddTexture( dstPass, m_cubes[ i ], Ogre::TEX_TYPE_CUBE_MAP, true, m_cubeSamplers[ i ] ) )
                return false;
        }
    }
    return HasDiffuse() || 0 < m_lightCount || ( isPbr && 0 < m_reflectionCount );
}

/*-------------------------------------------------------------------------*/

bool
CBakedLightingSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == vsProgram || GUCEF_NULL == psProgram )
        return false;
    Function* vsMain = vsProgram->getEntryPointFunction();
    Function* psMain = psProgram->getEntryPointFunction();

    UniformParameterPtr slots[ SLOT_COUNT ];
    for ( UInt32 i=0; i<SLOT_COUNT; ++i )
    {
        slots[ i ] = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_CUSTOM, (Ogre::uint32) GetCustomParameterIndex( i ) );
        if ( !slots[ i ] )
            return false;
    }

    // the sky light (for the sky occlusion) and the indirect scale of the scene look
    m_sharedParameters = CSkyAmbientSubRenderState::GetSharedParameters();
    if ( !m_sharedParameters )
        return false;
    const Ogre::GpuConstantDefinitionMap& definitions = m_sharedParameters->getConstantDefinitions().map;
    for ( UInt32 i=0; i<CSkyAmbientSubRenderState::SharedConstantCount; ++i )
    {
        m_sharedConstants[ i ].reset();
        const bool isUsed = CSkyAmbientSubRenderState::IndirectScaleConstant == i || ( i < CSkyAmbientSubRenderState::SkyLightConstant && 0 <= m_skyOcclusionSampler );
        if ( !isUsed )
            continue;
        Ogre::GpuConstantDefinitionMap::const_iterator definition = definitions.find( CSkyAmbientSubRenderState::GetSharedConstantName( i ) );
        if ( definition == definitions.end() )
            return false;
        m_sharedIndices[ i ] = (*definition).second.physicalIndex;
        m_sharedConstants[ i ] = psProgram->resolveParameter( Ogre::GCT_FLOAT4, CSkyAmbientSubRenderState::GetSharedConstantName( i ) );
        if ( !m_sharedConstants[ i ] )
            return false;
    }
    const UniformParameterPtr& indirectScale = m_sharedConstants[ CSkyAmbientSubRenderState::IndirectScaleConstant ];

    ParameterPtr pixel = psMain->getLocalParameter( "pixel" );
    psProgram->addDependency( "GucefSkyLight" );
    psProgram->addDependency( "GucefBakedLighting" );
    if ( pixel )
    {
        psProgram->addDependency( "RTSLib_IBL" );
        psProgram->addDependency( "GucefBakedLightingPbr" );
    }

    // the normal in view space: that of the lighting, else passed on by the vertex program. The output of the vertex program
    // is written here also when another state resolved it: the per pixel lighting without lights declares it without writing it
    ParameterPtr viewNormal = psMain->getLocalParameter( Parameter::SPC_NORMAL_VIEW_SPACE );
    if ( !viewNormal )
    {
        ParameterPtr vsOutNormal = vsMain->resolveOutputParameter( Parameter::SPC_NORMAL_VIEW_SPACE );
        ParameterPtr vsInNormal = vsMain->resolveInputParameter( Parameter::SPC_NORMAL_OBJECT_SPACE );
        UniformParameterPtr normalMatrix = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_NORMAL_MATRIX );
        if ( !vsOutNormal || !vsInNormal || !normalMatrix )
            return false;
        vsMain->getStage( FFP_VS_LIGHTING ).callBuiltin( "mul", normalMatrix, vsInNormal, vsOutNormal );
        viewNormal = psMain->resolveInputParameter( vsOutNormal );
    }
    UniformParameterPtr invView = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_INVERSE_VIEW_MATRIX );
    ParameterPtr worldNormal = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefBakedWorldNormal" );
    ParameterPtr sourceNormal = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefBakedSourceNormal" );
    ParameterPtr irradiance = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefBakedIrradiance" );
    ParameterPtr colour = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    if ( !viewNormal || !invView || !worldNormal || !sourceNormal || !irradiance || !colour )
        return false;

    // the lightmap coordinate from the vertex program
    ParameterPtr coordinate;
    if ( LIGHTMAP_NONE != m_lightmap || 0 <= m_shadowSampler )
    {
        ParameterPtr vsInUv = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + (int) m_uvSet, Ogre::GCT_FLOAT2 );
        ParameterPtr vsOutUv = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, LightmapUvContent, Ogre::GCT_FLOAT2 );
        if ( !vsInUv || !vsOutUv )
            return false;
        vsMain->getStage( FFP_VS_TEXTURING ).assign( In( vsInUv ), Out( vsOutUv ) );
        coordinate = psMain->resolveInputParameter( vsOutUv );
    }

    // the biases of an instance (lightmap xy, shadow map zw), added to the coordinates after their scale and bias
    ParameterPtr instanceBias;
    if ( 0 < m_instanceBiasTexCoord && coordinate )
    {
        ParameterPtr vsInBias = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + (int) m_instanceBiasTexCoord, Ogre::GCT_FLOAT4 );
        ParameterPtr vsOutBias = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, InstanceBiasContent, Ogre::GCT_FLOAT4 );
        if ( !vsInBias || !vsOutBias )
            return false;
        vsMain->getStage( FFP_VS_TEXTURING ).assign( In( vsInBias ), Out( vsOutBias ) );
        instanceBias = psMain->resolveInputParameter( vsOutBias );
    }

    // the stage: Cook Torrance between its parameters (FFP_PS_PBR_LIGHTING_BEGIN) and GucefSkyReflection (+ 5); the fixed function
    // lighting after its lit colour (FFP_PS_COLOUR_BEGIN + 1), before the texturing
    FunctionStageRef stage = psMain->getStage( pixel ? FFP_PS_PBR_LIGHTING_BEGIN + 4 : FFP_PS_COLOUR_BEGIN + 2 );
    stage.callFunction( "GUCEF_skyWorldNormal", In( viewNormal ), In( invView ), Out( worldNormal ) );
    UniformParameterPtr diffuseColour;
    if ( !pixel )
    {
        diffuseColour = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_SURFACE_DIFFUSE_COLOUR );
        if ( !diffuseColour )
            return false;
    }
    const bool hasDirection = LIGHTMAP_NONE != m_lightmap && LIGHTMAP_LINEAR != m_lightmap;
    const bool hasSpecular = pixel && m_isPbr && hasDirection && m_isDirectionalSpecular;
    ParameterPtr lightmapUv, flux, dominant;
    if ( hasDirection )
    {
        flux = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefBakedFlux" );
        dominant = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefBakedDominant" );
        if ( !flux || !dominant )
            return false;
    }
    if ( HasDiffuse() )
    {
        if ( LIGHTMAP_NONE != m_lightmap )
        {
            UniformParameterPtr page = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefBakedLightmap", m_lightmapSampler );
            lightmapUv = psMain->resolveLocalParameter( Ogre::GCT_FLOAT2, "gucefBakedLightmapUv" );
            if ( !page || !lightmapUv || m_lightmapSampler < 0 )
                return false;
            stage.callFunction( "GUCEF_bakedCoordinate", In( coordinate ), In( slots[ SLOT_LIGHTMAP_SCALE_BIAS ] ), Out( lightmapUv ) );
            if ( instanceBias )
                stage.add( In( lightmapUv ), In( instanceBias ).xy(), Out( lightmapUv ) );
            stage.callFunction( "GUCEF_bakedSourceNormal", { In( worldNormal ), In( slots[ SLOT_SOURCE_BASIS ] ), In( slots[ SLOT_SOURCE_BASIS + 1 ] ),
                                                             In( slots[ SLOT_SOURCE_BASIS + 2 ] ), Out( sourceNormal ) } );
            if ( LIGHTMAP_UNREAL_HQ == m_lightmap || LIGHTMAP_UNREAL_LQ == m_lightmap )
            {
                stage.callFunction( LIGHTMAP_UNREAL_HQ == m_lightmap ? "GUCEF_bakedLightmapUnrealHq" : "GUCEF_bakedLightmapUnrealLq",
                                    { In( page ), In( lightmapUv ), In( slots[ SLOT_COEFFICIENT_SCALE0 ] ), In( slots[ SLOT_COEFFICIENT_ADD0 ] ),
                                      In( slots[ SLOT_COEFFICIENT_SCALE1 ] ), In( slots[ SLOT_COEFFICIENT_ADD1 ] ), In( sourceNormal ), Out( irradiance ), Out( flux ), Out( dominant ) } );
            }
            else if ( LIGHTMAP_LINEAR_DIRECTIONAL == m_lightmap )
            {
                UniformParameterPtr direction = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefBakedDirection", m_directionSampler );
                if ( !direction )
                    return false;
                stage.callFunction( "GUCEF_bakedLightmapLinearDirectional", { In( page ), In( direction ), In( lightmapUv ), In( slots[ SLOT_SOURCE_BASIS ] ).w(), In( sourceNormal ), Out( irradiance ), Out( flux ), Out( dominant ) } );
            }
            else
            {
                stage.callFunction( "GUCEF_bakedLightmapLinear", In( page ), In( lightmapUv ), Out( irradiance ) );
            }
            if ( 0 <= m_skyOcclusionSampler )
            {
                UniformParameterPtr occlusion = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefBakedSkyOcclusion", m_skyOcclusionSampler );
                if ( !occlusion )
                    return false;
                std::vector< Operand > operands;
                operands.push_back( In( occlusion ) );
                operands.push_back( In( lightmapUv ) );
                for ( UInt32 i=0; i<3; ++i )
                    operands.push_back( In( slots[ SLOT_SOURCE_BASIS + i ] ) );
                for ( UInt32 i=0; i<CSkyAmbientSubRenderState::SkyLightConstant; ++i )
                    operands.push_back( In( m_sharedConstants[ i ] ) );
                operands.push_back( InOut( irradiance ) );
                stage.callFunction( "GUCEF_bakedSkyOcclusion", operands );
            }
        }
        else
        {
            std::vector< Operand > operands;
            operands.push_back( In( worldNormal ) );
            for ( UInt32 i=0; i<7; ++i )
                operands.push_back( In( slots[ SLOT_PROBE + i ] ) );
            operands.push_back( Out( irradiance ) );
            stage.callFunction( "GUCEF_bakedProbeIrradiance", operands );
        }
        stage.callFunction( "GUCEF_bakedScaleIrradiance", { In( indirectScale ), InOut( irradiance ) } );
        if ( pixel )
        {
            ParameterPtr diffuseCoat = psMain->getLocalParameter( CPbrLightingSubRenderState::GetCoatName() );
            stage.callFunction( "GUCEF_addBakedDiffusePbr", { In( pixel ), In( irradiance ), diffuseCoat ? In( diffuseCoat ) : In( Ogre::Vector2( 0.0f, 1.0f ) ), InOut( colour ).xyz() } );
        }
        else
            stage.callFunction( "GUCEF_addBakedDiffuse", { In( diffuseColour ), In( irradiance ), InOut( colour ) } );
    }

    // the view position is written here also when another state resolved it (see the normal)
    ParameterPtr viewPos;
    UniformParameterPtr viewMatrix;
    if ( 0 < m_lightCount || hasSpecular || 0 <= m_ambientOcclusionSampler )
    {
        ParameterPtr vsOutPos = vsMain->resolveOutputParameter( Parameter::SPC_POSITION_VIEW_SPACE );
        ParameterPtr vsInPos = vsMain->resolveInputParameter( Parameter::SPC_POSITION_OBJECT_SPACE );
        UniformParameterPtr worldView = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_WORLDVIEW_MATRIX );
        if ( !vsOutPos || !vsInPos || !worldView )
            return false;
        vsProgram->addDependency( "FFPLib_Transform" );
        vsMain->getStage( FFP_VS_LIGHTING ).callFunction( "FFP_Transform", In( worldView ), In( vsInPos ), Out( vsOutPos ) );
        viewPos = psMain->resolveInputParameter( vsOutPos );
        viewMatrix = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_VIEW_MATRIX );
        if ( !viewPos || !viewMatrix )
            return false;
    }

    // the mixed lights
    if ( 0 < m_lightCount )
    {
        ParameterPtr shadowMask = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefBakedShadowMask" );
        if ( !shadowMask )
            return false;
        if ( 0 <= m_shadowSampler )
        {
            UniformParameterPtr shadowPage = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefBakedShadowMap", m_shadowSampler );
            ParameterPtr shadowUv = psMain->resolveLocalParameter( Ogre::GCT_FLOAT2, "gucefBakedShadowUv" );
            if ( !shadowPage || !shadowUv )
                return false;
            stage.callFunction( "GUCEF_bakedCoordinate", In( coordinate ), In( slots[ SLOT_SHADOW_SCALE_BIAS ] ), Out( shadowUv ) );
            if ( instanceBias )
                stage.add( In( shadowUv ), In( instanceBias ).mask( Operand::OPM_ZW ), Out( shadowUv ) );
            stage.callFunction( "GUCEF_bakedShadowMask", { In( shadowPage ), In( shadowUv ), In( slots[ SLOT_INV_PENUMBRA ] ),
                                                           In( SHADOW_DISTANCE_FIELD == m_shadow ? 1.0f : 0.0f ), Out( shadowMask ) } );
        }
        else
        {
            stage.assign( In( Ogre::Vector4( 1, 1, 1, 1 ) ), Out( shadowMask ) );
        }
        // a mixed light is one term of diffuse and specular light (Ogre's evaluateLight): a pass that writes the two apart (the subsurface
        // pass) has no term of it, the light adds nothing
        const bool isSplit = pixel && CPbrLightingSubRenderState::GetSplitSpecularOutput( *psMain );
        if ( isSplit && 0 < m_lightCount )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CBakedLightingSubRenderState: the pass writes the diffuse and the specular light apart (subsurface pass): the " << m_lightCount
                << " mixed baked lights have no split term and do not light it" );
            CSubsurfaceCompositor::NoteRefusedMaterial( m_materialName, "the pass writes the diffuse and the specular light apart (subsurface pass): the " +
                                                        CORE::ToString( m_lightCount ) + " mixed baked lights have no split term and do not light it" );
        }
        for ( UInt32 i=0; i<m_lightCount && !isSplit; ++i )
        {
            std::vector< Operand > operands;
            if ( pixel )
                operands.push_back( In( pixel ) );
            else
                operands.push_back( In( diffuseColour ) );
            operands.push_back( In( viewNormal ) );
            operands.push_back( In( viewPos ) );
            operands.push_back( In( viewMatrix ) );
            operands.push_back( In( shadowMask ) );
            for ( UInt32 s=0; s<5; ++s )
                operands.push_back( In( slots[ SLOT_LIGHT + i * 5 + s ] ) );
            if ( pixel )
                operands.push_back( InOut( colour ).xyz() );
            else
                operands.push_back( InOut( colour ) );
            stage.callFunction( pixel ? "GUCEF_addBakedLight" : "GUCEF_addBakedLightFfp", operands );
        }
    }
    if ( !pixel )
    {
        // the per pixel lighting keeps a copy of the lit colour as the diffuse colour of the texturing
        ParameterPtr diffuse = psMain->getLocalParameter( Parameter::SPC_COLOR_DIFFUSE );
        if ( diffuse )
            stage.assign( In( colour ), Out( diffuse ) );
        return true;
    }

    // the mask of the lightmap on the light that is not baked, then the specular light of the lightmap
    if ( 0 <= m_ambientOcclusionSampler )
    {
        UniformParameterPtr mask = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefBakedAmbientOcclusion", m_ambientOcclusionSampler );
        if ( !mask )
            return false;
        stage.callFunction( "GUCEF_bakedAmbientOcclusion", { In( mask ), In( lightmapUv ), In( viewNormal ), In( viewPos ), InOut( pixel ) } );
    }
    if ( hasSpecular )
    {
        ParameterPtr specular = CPbrLightingSubRenderState::GetSplitSpecularOutput( *psMain );
        ParameterPtr specularCoat = psMain->getLocalParameter( CPbrLightingSubRenderState::GetCoatName() );
        std::vector< Operand > operands;
        operands.push_back( In( pixel ) );
        operands.push_back( In( viewNormal ) );
        operands.push_back( In( viewPos ) );
        operands.push_back( In( viewMatrix ) );
        operands.push_back( In( flux ) );
        operands.push_back( In( dominant ) );
        for ( UInt32 i=0; i<3; ++i )
            operands.push_back( In( slots[ SLOT_SOURCE_BASIS + i ] ) );
        operands.push_back( In( indirectScale ) );
        operands.push_back( specularCoat ? In( specularCoat ) : In( Ogre::Vector2( 0.0f, 1.0f ) ) );
        operands.push_back( In( slots[ SLOT_SOURCE_BASIS + 1 ] ).w() );
        operands.push_back( InOut( specular ? specular : colour ).xyz() );
        stage.callFunction( "GUCEF_addBakedSpecular", operands );
    }

    // the reflections; the weight they take is left for GucefSkyReflection
    ParameterPtr weight = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, GetReflectionWeightName() );
    if ( !weight )
        return false;
    stage.assign( In( 0.0f ), Out( weight ) );
    ParameterPtr reflectNormal = psMain->getLocalParameter( CPbrLightingSubRenderState::GetReflectNormalName() );
    ParameterPtr coat = psMain->getLocalParameter( CPbrLightingSubRenderState::GetCoatName() );
    if ( 0 < m_reflectionCount )
    {
        if ( !viewPos )
            viewPos = psMain->resolveInputParameter( vsMain->resolveOutputParameter( Parameter::SPC_POSITION_VIEW_SPACE ) );
        UniformParameterPtr dfg = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefBakedDfgTable", m_dfgSampler );
        ParameterPtr mixing = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefBakedReflectionMixing" );
        if ( !viewPos || !dfg || !mixing )
            return false;
        stage.callFunction( "GUCEF_bakedReflectionDfg", { InOut( pixel ), In( viewNormal ), In( viewPos ), In( dfg ) } );
        for ( UInt32 i=0; i<m_reflectionCount; ++i )
        {
            UniformParameterPtr cube = psProgram->resolveParameter( Ogre::GCT_SAMPLERCUBE, "gucefBakedCube", m_cubeSamplers[ i ] );
            UniformParameterPtr cubeSize = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_TEXTURE_SIZE, m_cubeSamplers[ i ] );
            if ( !cube || !cubeSize )
                return false;
            const UInt32 slot = SLOT_REFLECTION + i * 4;
            if ( m_isReflectionMixing && HasDiffuse() )
                stage.callFunction( "GUCEF_bakedReflectionMixing", { In( pixel ), In( irradiance ), In( slots[ slot + 3 ] ), Out( mixing ) } );
            else
                stage.assign( In( 1.0f ), Out( mixing ) );
            std::vector< Operand > operands;
            operands.push_back( In( pixel ) );
            operands.push_back( In( viewNormal ) );
            operands.push_back( reflectNormal ? In( reflectNormal ) : In( viewNormal ) );
            operands.push_back( coat ? In( coat ) : In( Ogre::Vector2( 0.0f, 1.0f ) ) );
            operands.push_back( In( viewPos ) );
            operands.push_back( In( invView ) );
            operands.push_back( In( cube ) );
            operands.push_back( In( cubeSize ).w() );
            operands.push_back( In( (Float32) m_mips[ i ] ) );
            for ( UInt32 s=0; s<3; ++s )
                operands.push_back( In( slots[ slot + s ] ) );
            operands.push_back( In( mixing ) );
            operands.push_back( In( indirectScale ).w() );
            operands.push_back( InOut( weight ) );
            // the reflection is specular light
            ParameterPtr specular = CPbrLightingSubRenderState::GetSplitSpecularOutput( *psMain );
            operands.push_back( InOut( specular ? specular : colour ).xyz() );
            stage.callFunction( "GUCEF_addBakedReflection", operands );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CBakedLightingSubRenderState::updateGpuProgramsParams( Ogre::Renderable* rend                   ,
                                                       const Ogre::Pass* pass                   ,
                                                       const Ogre::AutoParamDataSource* source  ,
                                                       const Ogre::LightList* lightList         )
{GUCEF_TRACE;

    // the sky light of the sky occlusion is not scaled here: the program scales the whole baked irradiance
    if ( !m_sharedParameters )
        return;
    for ( UInt32 i=0; i<CSkyAmbientSubRenderState::SharedConstantCount; ++i )
    {
        if ( m_sharedConstants[ i ] )
            m_sharedConstants[ i ]->setGpuParameter( m_sharedParameters->getFloatPointer( m_sharedIndices[ i ] ), 1, 4 );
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
