/*
 *  pluginglueOGRE: The sub render state that samples a runtime virtual texture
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
#include "OgreTextureUnitState.h"
#include "OgreTextureManager.h"
#include "OgreStringConverter.h"
#include "OgreShaderFFPRenderState.h"
#include "OgreShaderProgramSet.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"
#include "OgreShaderRenderState.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H
#include "pluginglueOGRE_CRuntimeVirtualTexture.h"
#define GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#include "pluginglueOGRE_CCloudShadowSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H ? */

#include "pluginglueOGRE_CVirtualTextureSampleSubRenderState.h"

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

/** A texture unit of 'pass' for 'texture': clamped, linear, also between its mipmaps */
void
AddUnit( Ogre::Pass& pass, const Ogre::TexturePtr& texture )
{GUCEF_TRACE;

    Ogre::SamplerPtr sampler = Ogre::TextureManager::getSingleton().createSampler();
    sampler->setAddressingMode( Ogre::TAM_CLAMP );
    sampler->setFiltering( Ogre::FO_LINEAR, Ogre::FO_LINEAR, texture->getNumMipmaps() > 0 ? Ogre::FO_LINEAR : Ogre::FO_NONE );
    Ogre::TextureUnitState* unit = pass.createTextureUnitState();
    unit->setTexture( texture );
    unit->setSampler( sampler );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CVirtualTextureSampleSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName( "GucefVirtualTextureSample" );
    return typeName;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CVirtualTextureSampleSubRenderState::GetBaseColourName( void )
{GUCEF_TRACE;

    static const Ogre::String name( "gucefVtBaseColour" );
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CVirtualTextureSampleSubRenderState::GetWorldNormalName( void )
{GUCEF_TRACE;

    static const Ogre::String name( "gucefVtWorldNormal" );
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CVirtualTextureSampleSubRenderState::GetRoughnessMetallicName( void )
{GUCEF_TRACE;

    static const Ogre::String name( "gucefVtRoughnessMetallic" );
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CVirtualTextureSampleSubRenderState::GetWorldHeightName( void )
{GUCEF_TRACE;

    static const Ogre::String name( "gucefVtWorldHeight" );
    return name;
}

/*-------------------------------------------------------------------------*/

CVirtualTextureSampleSubRenderState::CVirtualTextureSampleSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_volume()
    , m_applyBaseColour( true )
    , m_applyNormal( false )
    , m_pbr( false )
    , m_surface( false )
    , m_height( false )
    , m_cookTorrance( false )
    , m_perPixelLighting( false )
    , m_levelCount( 0 )
    , m_firstUnit( -1 )
    , m_worldToVolume()
    , m_rectangles()
    , m_atlas()
    , m_params()
    , m_heightTransform()
    , m_volumeToWorldY()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVirtualTextureSampleSubRenderState::~CVirtualTextureSampleSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CVirtualTextureSampleSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CVirtualTextureSampleSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    // after the texturing of Ogre took the texture units of the pass
    return Ogre::RTShader::FFP_TEXTURING + 1;
}

/*-------------------------------------------------------------------------*/

void
CVirtualTextureSampleSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CVirtualTextureSampleSubRenderState& other = static_cast< const CVirtualTextureSampleSubRenderState& >( rhs );
    m_volume = other.m_volume;
    m_applyBaseColour = other.m_applyBaseColour;
    m_applyNormal = other.m_applyNormal;
    m_pbr = other.m_pbr;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualTextureSampleSubRenderState::setParameter( const Ogre::String& name, const Ogre::String& value )
{GUCEF_TRACE;

    if ( "volume" == name )
    {
        if ( value.empty() )
            return false;
        m_volume = value;
        return true;
    }
    if ( "apply_base_colour" == name )
        return Ogre::StringConverter::parse( value, m_applyBaseColour );
    if ( "apply_normal" == name )
        return Ogre::StringConverter::parse( value, m_applyNormal );
    if ( "use_pbr" == name )
        return Ogre::StringConverter::parse( value, m_pbr );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualTextureSampleSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    m_cookTorrance = GUCEF_NULL != renderState && GUCEF_NULL != renderState->getSubRenderState( Ogre::RTShader::SRS_COOK_TORRANCE_LIGHTING );
    m_perPixelLighting = m_cookTorrance || ( GUCEF_NULL != renderState && GUCEF_NULL != renderState->getSubRenderState( Ogre::RTShader::SRS_PER_PIXEL_LIGHTING ) );
    m_surface = false;
    m_height = false;
    m_levelCount = 0;
    m_firstUnit = -1;
    if ( GUCEF_NULL == srcPass || GUCEF_NULL == dstPass )
        return false;
    const CRuntimeVirtualTexture* volume = CRuntimeVirtualTexture::Find( m_volume );
    if ( GUCEF_NULL == volume )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CVirtualTextureSampleSubRenderState: There is no runtime virtual texture volume named \"" << m_volume <<
                         "\": the pass " << srcPass->getName() << " is made without it" );
        return false;
    }
    m_firstUnit = (Int32) dstPass->getNumTextureUnitStates();
    if ( volume->HasClipmap() && volume->GetAlbedoTexture() && volume->GetNormalTexture() )
    {
        AddUnit( *dstPass, volume->GetAlbedoTexture() );
        AddUnit( *dstPass, volume->GetNormalTexture() );
        m_surface = true;
        m_levelCount = volume->GetLevelCount();
    }
    if ( volume->GetHeightTexture() )
    {
        AddUnit( *dstPass, volume->GetHeightTexture() );
        m_height = true;
    }
    if ( !m_surface && !m_height )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CVirtualTextureSampleSubRenderState: The runtime virtual texture volume \"" << m_volume <<
                         "\" has neither a clipmap nor a height texture: the pass " << srcPass->getName() << " is made without it" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualTextureSampleSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet || m_firstUnit < 0 )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == vsProgram || GUCEF_NULL == psProgram )
        return false;
    Function* psMain = psProgram->getMain();

    psProgram->addDependency( "GucefVirtualTexture" );
    psProgram->addPreprocessorDefines( "GUCEF_VT_LEVELS=" + Ogre::StringConverter::toString( std::max( m_levelCount, (UInt32) 1 ) ) );
    ParameterPtr worldPosition = CCloudShadowSubRenderState::ResolveWorldPosition( *vsProgram, *psProgram );
    if ( !worldPosition )
        return false;

    m_worldToVolume = psProgram->resolveParameter( Ogre::GCT_MATRIX_4X4, "gucefVtWorldToVolume" );
    ParameterPtr volume = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefVtVolume" );
    ParameterPtr baseColour = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, GetBaseColourName() );
    ParameterPtr worldNormal = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, GetWorldNormalName() );
    ParameterPtr roughnessMetallic = psMain->resolveLocalParameter( Ogre::GCT_FLOAT2, GetRoughnessMetallicName() );
    ParameterPtr worldHeight = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, GetWorldHeightName() );
    if ( !m_worldToVolume || !volume || !baseColour || !worldNormal || !roughnessMetallic || !worldHeight )
        return false;

    FunctionStageRef stage = psMain->getStage( FFP_PS_PRE_PROCESS + 2 );
    stage.callFunction( "GUCEF_VT_VolumeCoordinates", { In( m_worldToVolume ), In( worldPosition ), Out( volume ) } );

    int unit = (int) m_firstUnit;
    if ( m_surface )
    {
        UniformParameterPtr albedoAtlas = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefVtAlbedo", unit++ );
        UniformParameterPtr normalAtlas = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefVtNormal", unit++ );
        m_rectangles = psProgram->resolveParameter( Ogre::GCT_FLOAT4, -1, (Ogre::uint16) Ogre::GPV_GLOBAL, "gucefVtRectangles", m_levelCount );
        m_atlas = psProgram->resolveParameter( Ogre::GCT_FLOAT4, -1, (Ogre::uint16) Ogre::GPV_GLOBAL, "gucefVtAtlas", m_levelCount );
        m_params = psProgram->resolveParameter( Ogre::GCT_FLOAT4, "gucefVtParams" );
        if ( !albedoAtlas || !normalAtlas || !m_rectangles || !m_atlas || !m_params )
            return false;
        stage.callFunction( "GUCEF_VT_SampleSurface", { In( albedoAtlas ), In( normalAtlas ), In( m_rectangles ), In( m_atlas ), In( m_params ), In( volume ),
                                                        Out( baseColour ), Out( worldNormal ), Out( roughnessMetallic ) } );
    }
    else
    {
        stage.assign( Ogre::Vector4( 0.0f ), baseColour );
        stage.assign( Ogre::Vector3( 0.0f, 1.0f, 0.0f ), worldNormal );
        stage.assign( Ogre::Vector2( 1.0f, 0.0f ), roughnessMetallic );
    }
    if ( m_height )
    {
        UniformParameterPtr heightTexture = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefVtHeight", unit++ );
        m_heightTransform = psProgram->resolveParameter( Ogre::GCT_FLOAT4, "gucefVtHeightTransform" );
        m_volumeToWorldY = psProgram->resolveParameter( Ogre::GCT_FLOAT4, "gucefVtVolumeToWorldY" );
        if ( !heightTexture || !m_heightTransform || !m_volumeToWorldY )
            return false;
        stage.callFunction( "GUCEF_VT_SampleWorldHeight", { In( heightTexture ), In( m_heightTransform ), In( m_volumeToWorldY ), In( volume ),
                                                            Out( worldHeight ) } );
    }
    else
    {
        stage.assign( In( 0.0f ), Out( worldHeight ) );
    }

    if ( m_surface && m_applyBaseColour )
    {
        ParameterPtr outDiffuse = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
        psMain->getStage( FFP_PS_TEXTURING + 1 ).callFunction( "GUCEF_VT_ApplyBaseColour", { In( baseColour ), InOut( outDiffuse ) } );
    }
    if ( m_surface && m_applyNormal && m_perPixelLighting )
    {
        ParameterPtr viewNormal = psMain->resolveLocalParameter( Parameter::SPC_NORMAL_VIEW_SPACE );
        UniformParameterPtr view = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_VIEW_MATRIX );
        psMain->getStage( FFP_PS_COLOUR_BEGIN + 1 ).callFunction( "GUCEF_VT_ApplyNormal", { In( baseColour ), In( worldNormal ), In( view ), InOut( viewNormal ) } );
    }
    if ( m_surface && m_pbr && m_cookTorrance )
    {
        // after the Cook Torrance lighting made its parameters (FFP_PS_PBR_LIGHTING_BEGIN), before it lights
        ParameterPtr ormParams = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "ormParams" );
        ParameterPtr baseColor = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "baseColor" );
        ParameterPtr pixelParams = psMain->resolveLocalStructParameter( "PixelParams", "pixel" );
        FunctionStageRef pbr = psMain->getStage( FFP_PS_PBR_LIGHTING_BEGIN + 1 );
        pbr.callFunction( "GUCEF_VT_ApplyRoughnessMetallic", { In( baseColour ), In( roughnessMetallic ), InOut( ormParams ) } );
        pbr.callFunction( "PBR_MakeParams", { In( baseColor ), In( ormParams ), InOut( pixelParams ) } );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CVirtualTextureSampleSubRenderState::updateGpuProgramsParams( Ogre::Renderable* /*rend*/                  ,
                                                              const Ogre::Pass* /*pass*/                   ,
                                                              const Ogre::AutoParamDataSource* /*source*/  ,
                                                              const Ogre::LightList* /*lightList*/         )
{GUCEF_TRACE;

    const CRuntimeVirtualTexture* volume = CRuntimeVirtualTexture::Find( m_volume );
    if ( GUCEF_NULL == volume )
        return;
    if ( m_worldToVolume )
        m_worldToVolume->setGpuParameter( volume->GetWorldToVolume() );
    if ( m_surface && m_rectangles && m_atlas && m_params && m_levelCount > 0 )
    {
        const CRuntimeVirtualTexture::TVector4Vector& rectangles = volume->GetLevelRectangles();
        const CRuntimeVirtualTexture::TVector4Vector& atlas = volume->GetLevelAtlas();
        if ( rectangles.size() >= m_levelCount && atlas.size() >= m_levelCount )
        {
            GUCEF::vector< float > values( (size_t) m_levelCount * 4 );
            for ( UInt32 l=0; l<m_levelCount; ++l )
                for ( UInt32 c=0; c<4; ++c )
                    values[ l*4 + c ] = (float) rectangles[ l ][ c ];
            m_rectangles->setGpuParameter( &values[ 0 ], m_levelCount );
            for ( UInt32 l=0; l<m_levelCount; ++l )
                for ( UInt32 c=0; c<4; ++c )
                    values[ l*4 + c ] = (float) atlas[ l ][ c ];
            m_atlas->setGpuParameter( &values[ 0 ], m_levelCount );
        }
        m_params->setGpuParameter( volume->GetSampleParameters() );
    }
    if ( m_height && m_heightTransform && m_volumeToWorldY )
    {
        m_heightTransform->setGpuParameter( volume->GetHeightTextureTransform() );
        const Ogre::Matrix4& toWorld = volume->GetVolumeToWorld();
        m_volumeToWorldY->setGpuParameter( Ogre::Vector4( toWorld[ 1 ][ 0 ], toWorld[ 1 ][ 1 ], toWorld[ 1 ][ 2 ], toWorld[ 1 ][ 3 ] ) );
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CVirtualTextureSampleSubRenderState::GetVolumeName( void ) const
{GUCEF_TRACE;

    return m_volume;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualTextureSampleSubRenderState::IsApplyingBaseColour( void ) const
{GUCEF_TRACE;

    return m_applyBaseColour;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualTextureSampleSubRenderState::IsApplyingNormal( void ) const
{GUCEF_TRACE;

    return m_applyNormal;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualTextureSampleSubRenderState::IsUsingPbr( void ) const
{GUCEF_TRACE;

    return m_pbr;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualTextureSampleSubRenderState::HasSurface( void ) const
{GUCEF_TRACE;

    return m_surface;
}

/*-------------------------------------------------------------------------*/

bool
CVirtualTextureSampleSubRenderState::HasWorldHeight( void ) const
{GUCEF_TRACE;

    return m_height;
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
