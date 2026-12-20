/*
 *  pluginglueOGRE: the run time shader system sub render state for height fog, aerial perspective and cloud shadow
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

#include "OgreGpuProgramManager.h"
#include "OgreMaterial.h"
#include "OgrePass.h"
#include "OgreTechnique.h"
#include "OgreTextureUnitState.h"
#include "OgreShaderFFPRenderState.h"
#include "OgreShaderProgramSet.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#include "pluginglueOGRE_CCloudShadowSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#include "pluginglueOGRE_CHeightFogSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */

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

/** The indices of the shared constants, in the order of GucefHeightFog.glsl */
enum EConstant
{
    CONSTANT_FOG0 = 0,
    CONSTANT_FOG1,
    CONSTANT_FOG2,
    CONSTANT_FOG_COLOUR,
    CONSTANT_FOG_DIRECTIONAL,
    CONSTANT_SUN,
    CONSTANT_SUN_ILLUMINANCE,
    CONSTANT_AERIAL
};

/** The id of the world position that the vertex program hands to the fragment program, of this state only */
const int WorldPositionContent = Ogre::RTShader::Parameter::SPC_CUSTOM_CONTENT_BEGIN + 2101;

typedef GUCEF::map< Ogre::String, Ogre::TexturePtr > TSchemeTextureMap;

/** The aerial perspective tables of the material schemes */
TSchemeTextureMap&
GetSchemeTextures( void )
{GUCEF_TRACE;

    static TSchemeTextureMap textures;
    return textures;
}

/*-------------------------------------------------------------------------*/

/** The physical index of a constant in the set, false when the set lacks it */
bool
FindConstantIndex( const Ogre::GpuSharedParameters& parameters, const Ogre::String& name, size_t& physicalIndex )
{GUCEF_TRACE;

    const Ogre::GpuConstantDefinitionMap& definitions = parameters.getConstantDefinitions().map;
    Ogre::GpuConstantDefinitionMap::const_iterator i = definitions.find( name );
    if ( i == definitions.end() )
        return false;
    physicalIndex = (*i).second.physicalIndex;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
SetConstant( UInt32 index, Float32 x, Float32 y, Float32 z, Float32 w )
{GUCEF_TRACE;

    Ogre::GpuSharedParametersPtr parameters = CHeightFogSubRenderState::GetSharedParameters();
    if ( !parameters )
        return false;
    parameters->setNamedConstant( CHeightFogSubRenderState::GetSharedConstantName( index ), Ogre::Vector4( x, y, z, w ) );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CHeightFogSubRenderState::SharedConstantCount;

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHeightFogSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName = "GucefHeightFog";
    return typeName;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHeightFogSubRenderState::GetSharedConstantName( UInt32 index )
{GUCEF_TRACE;

    static const Ogre::String names[ SharedConstantCount ] = { "gucefFog0", "gucefFog1", "gucefFog2", "gucefFogColour", "gucefFogDirectional",
                                                               "gucefSun", "gucefSunIlluminance", "gucefAerial" };
    static const Ogre::String none;
    return index < SharedConstantCount ? names[ index ] : none;
}

/*-------------------------------------------------------------------------*/

Ogre::GpuSharedParametersPtr
CHeightFogSubRenderState::GetSharedParameters( void )
{GUCEF_TRACE;

    Ogre::GpuSharedParametersPtr parameters = CExposureSubRenderState::GetSharedParameters();
    if ( !parameters )
        return parameters;
    size_t physicalIndex = 0;
    if ( !FindConstantIndex( *parameters, GetSharedConstantName( 0 ), physicalIndex ) )
    {
        // fog off, the sun straight up above the atmosphere without illuminance, no clouds, no aerial perspective
        const Ogre::Vector4 initial[ SharedConstantCount ] = { Ogre::Vector4( 0, 0, 0, 0 ), Ogre::Vector4( 0, 0, 1, 0 ), Ogre::Vector4( 0, 0, 0, 0 ),
                                                               Ogre::Vector4( 0, 0, 0, 0 ), Ogre::Vector4( 0, 0, 0, 4 ), Ogre::Vector4( 0, 1, 0, 1 ),
                                                               Ogre::Vector4( 0, 0, 0, 0 ), Ogre::Vector4( 0, 1, 0, 1 ) };
        for ( UInt32 i=0; i<SharedConstantCount; ++i )
        {
            parameters->addConstantDefinition( GetSharedConstantName( i ), Ogre::GCT_FLOAT4 );
            parameters->setNamedConstant( GetSharedConstantName( i ), initial[ i ] );
        }
    }
    return parameters;
}

/*-------------------------------------------------------------------------*/

bool
CHeightFogSubRenderState::SetSharedFog( const MATERIAL::CSceneLookDefinition::SFog& fog )
{GUCEF_TRACE;

    Float32 mode = 0.0f;
    switch ( fog.mode )
    {
        case MATERIAL::CSceneLookDefinition::FOGMODE_EXP: mode = 1.0f; break;
        case MATERIAL::CSceneLookDefinition::FOGMODE_EXP2: mode = 2.0f; break;
        case MATERIAL::CSceneLookDefinition::FOGMODE_LINEAR: mode = 3.0f; break;
        default: mode = 0.0f; break;
    }
    return SetConstant( CONSTANT_FOG0, fog.density, fog.heightFalloff, fog.height, mode ) &&
           SetConstant( CONSTANT_FOG1, fog.start, fog.end, fog.maxOpacity, fog.cutoffDistance ) &&
           SetConstant( CONSTANT_FOG2, fog.directionalStart, fog.secondDensity, fog.secondHeightFalloff, fog.height + fog.secondHeightOffset ) &&
           SetConstant( CONSTANT_FOG_COLOUR, fog.colour[ 0 ], fog.colour[ 1 ], fog.colour[ 2 ], 0.0f ) &&
           SetConstant( CONSTANT_FOG_DIRECTIONAL, fog.directionalInscattering[ 0 ], fog.directionalInscattering[ 1 ], fog.directionalInscattering[ 2 ],
                        fog.directionalExponent );
}

/*-------------------------------------------------------------------------*/

bool
CHeightFogSubRenderState::SetSharedSun( const Float32 direction[ 3 ], const Float32 illuminance[ 3 ], Float32 cloudTransmittance )
{GUCEF_TRACE;

    return SetConstant( CONSTANT_SUN, direction[ 0 ], direction[ 1 ], direction[ 2 ], cloudTransmittance ) &&
           SetConstant( CONSTANT_SUN_ILLUMINANCE, illuminance[ 0 ], illuminance[ 1 ], illuminance[ 2 ], 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
CHeightFogSubRenderState::GetSharedSun( Float32 direction[ 3 ], Float32 illuminance[ 3 ] )
{GUCEF_TRACE;

    Float32 sun[ 4 ], light[ 4 ];
    if ( !GetSharedConstant( CONSTANT_SUN, sun ) || !GetSharedConstant( CONSTANT_SUN_ILLUMINANCE, light ) )
        return false;
    for ( UInt32 c=0; c<3; ++c )
    {
        direction[ c ] = sun[ c ];
        illuminance[ c ] = light[ c ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHeightFogSubRenderState::SetSharedAerialPerspective( bool enabled, Float32 maxDistance, Float32 startDistance, Float32 distanceScale )
{GUCEF_TRACE;

    return SetConstant( CONSTANT_AERIAL, enabled ? 1.0f : 0.0f, maxDistance > 0.0f ? maxDistance : 1.0f, startDistance, distanceScale );
}

/*-------------------------------------------------------------------------*/

bool
CHeightFogSubRenderState::GetSharedConstant( UInt32 index, Float32 values[ 4 ] )
{GUCEF_TRACE;

    Ogre::GpuSharedParametersPtr parameters = GetSharedParameters();
    size_t physicalIndex = 0;
    if ( !parameters || index >= SharedConstantCount || !FindConstantIndex( *parameters, GetSharedConstantName( index ), physicalIndex ) )
        return false;
    const float* source = parameters->getFloatPointer( physicalIndex );
    for ( UInt32 i=0; i<4; ++i )
        values[ i ] = source[ i ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
CHeightFogSubRenderState::SetAerialPerspectiveTexture( const Ogre::String& schemeName, const Ogre::TexturePtr& texture )
{GUCEF_TRACE;

    TSchemeTextureMap& textures = GetSchemeTextures();
    if ( texture )
        textures[ schemeName ] = texture;
    else
        textures.erase( schemeName );
}

/*-------------------------------------------------------------------------*/

Ogre::TexturePtr
CHeightFogSubRenderState::GetAerialPerspectiveTexture( const Ogre::String& schemeName )
{GUCEF_TRACE;

    const TSchemeTextureMap& textures = GetSchemeTextures();
    TSchemeTextureMap::const_iterator i = textures.find( schemeName );
    if ( i == textures.end() )
        return Ogre::TexturePtr();
    return (*i).second;
}

/*-------------------------------------------------------------------------*/

CHeightFogSubRenderState::CHeightFogSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_sharedParameters()
    , m_aerialSamplerIndex( -1 )
    , m_isMultiplicative( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<SharedConstantCount; ++i )
        m_sharedIndices[ i ] = 0;
}

/*-------------------------------------------------------------------------*/

CHeightFogSubRenderState::~CHeightFogSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHeightFogSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CHeightFogSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    // the order of the fixed function fog: the shader generator lets a state of the orders FFP_TRANSFORM, FFP_COLOUR, FFP_LIGHTING,
    // FFP_TEXTURING and FFP_FOG replace the state of the same order that it links with, so this state takes the place of the
    // fixed function fog and leaves the texturing and the material graph (FFP_TEXTURING, which equals the stage FFP_PS_FOG) alone
    return Ogre::RTShader::FFP_FOG;
}

/*-------------------------------------------------------------------------*/

void
CHeightFogSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CHeightFogSubRenderState& other = static_cast< const CHeightFogSubRenderState& >( rhs );
    m_aerialSamplerIndex = other.m_aerialSamplerIndex;
}

/*-------------------------------------------------------------------------*/

bool
CHeightFogSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    m_isMultiplicative = CExposureSubRenderState::IsMultiplicative( srcPass );

    m_aerialSamplerIndex = -1;
    if ( GUCEF_NULL == srcPass || GUCEF_NULL == dstPass )
        return false;
    // a material that switches the fog off keeps it off
    if ( srcPass->getFogOverride() && Ogre::FOG_NONE == srcPass->getFogMode() )
        return false;

    const Ogre::Technique* technique = dstPass->getParent();
    if ( GUCEF_NULL != technique )
    {
        Ogre::TexturePtr atlas = GetAerialPerspectiveTexture( technique->getSchemeName() );
        if ( atlas )
        {
            Ogre::TextureUnitState* unit = dstPass->createTextureUnitState();
            unit->setTexture( atlas );
            unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
            unit->setTextureFiltering( Ogre::TFO_BILINEAR );
            m_aerialSamplerIndex = (Int32) dstPass->getNumTextureUnitStates() - 1;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHeightFogSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == vsProgram || GUCEF_NULL == psProgram )
        return false;

    m_sharedParameters = GetSharedParameters();
    if ( !m_sharedParameters )
        return false;
    for ( UInt32 i=0; i<SharedConstantCount; ++i )
    {
        if ( !FindConstantIndex( *m_sharedParameters, GetSharedConstantName( i ), m_sharedIndices[ i ] ) )
            return false;
    }

    vsProgram->addDependency( "GucefHeightFog" );
    psProgram->addDependency( "GucefHeightFog" );

    // the world position from the clip space position of the transform stage
    Function* vsMain = vsProgram->getEntryPointFunction();
    ParameterPtr clipPosition = vsMain->resolveOutputParameter( Parameter::SPC_POSITION_PROJECTIVE_SPACE );
    UniformParameterPtr invViewProj = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_INVERSE_VIEWPROJ_MATRIX );
    ParameterPtr vsWorldPosition = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, (Parameter::Content) WorldPositionContent, Ogre::GCT_FLOAT3 );
    if ( !clipPosition || !invViewProj || !vsWorldPosition )
        return false;
    vsMain->getStage( FFP_VS_FOG ).callFunction( "GUCEF_heightFogWorldPosition", In( invViewProj ), In( clipPosition ), Out( vsWorldPosition ) );

    Function* psMain = psProgram->getEntryPointFunction();
    ParameterPtr worldPosition = psMain->resolveInputParameter( vsWorldPosition );
    UniformParameterPtr cameraPosition = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_CAMERA_POSITION );
    ParameterPtr colour = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    if ( !worldPosition || !cameraPosition || !colour )
        return false;
    for ( UInt32 i=0; i<SharedConstantCount; ++i )
    {
        m_constants[ i ] = psProgram->resolveParameter( Ogre::GCT_FLOAT4, GetSharedConstantName( i ) );
        if ( !m_constants[ i ] )
            return false;
    }

    // the sun through the clouds: the mean of the cloud shadow map along the ray when the program reads the map
    UniformParameterPtr sun = m_constants[ CONSTANT_SUN ];
    ParameterPtr fogSun = sun;
    m_cloudShadowConstants[ 0 ].reset();
    m_cloudShadowConstants[ 1 ].reset();
    UniformParameterPtr cloudShadowMap = CCloudShadowSubRenderState::FindSampler( *psProgram );
    if ( cloudShadowMap )
    {
        if ( !CCloudShadowSubRenderState::ResolveConstants( *psProgram, m_cloudShadowConstants ) )
            return false;
        psProgram->addDependency( "GucefCloudShadow" );
        fogSun = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefFogSun" );
        std::vector< Operand > operands;
        operands.push_back( In( cloudShadowMap ) );
        operands.push_back( In( m_cloudShadowConstants[ 0 ] ) );
        operands.push_back( In( m_cloudShadowConstants[ 1 ] ) );
        operands.push_back( In( worldPosition ) );
        operands.push_back( In( cameraPosition ) );
        operands.push_back( In( sun ) );
        operands.push_back( In( m_constants[ CONSTANT_FOG1 ] ) );
        operands.push_back( Out( fogSun ) );
        psMain->getStage( FFP_PS_FOG + 1 ).callFunction( "GUCEF_cloudShadowFogSun", operands );
    }

    // a pass that writes the diffuse and the specular light apart (the subsurface pass) has the fog on the diffuse output as on a
    // colour; the fog is affine in the colour, f( c ) = c T + I, so the specular output gets f( s ) - f( 0 ) = s T: the transmittance
    // only, and the sum of the two outputs is the fogged colour of the pass written as a sum
    ParameterPtr specular = CPbrLightingSubRenderState::GetSplitSpecularOutput( *psMain );
    ParameterPtr fogged = colour;
    ParameterPtr foggedZero;
    if ( specular )
    {
        fogged = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefFogSpecular" );
        foggedZero = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefFogZero" );
        if ( !fogged || !foggedZero )
            return false;
        psMain->getStage( FFP_PS_FOG ).assign( In( specular ), Out( fogged ) );
        psMain->getStage( FFP_PS_FOG ).assign( In( Ogre::Vector4( 0.0f, 0.0f, 0.0f, 0.0f ) ), Out( foggedZero ) );
    }

    else
    if ( m_isMultiplicative )
    {
        // the colour multiplies what is behind it, which has its own fog: 1 + ( c - 1 ) T = f( c ) - f( 1 ) + 1
        foggedZero = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefFogZero" );
        if ( !foggedZero )
            return false;
        psMain->getStage( FFP_PS_FOG ).assign( In( Ogre::Vector4( 1.0f, 1.0f, 1.0f, 1.0f ) ), Out( foggedZero ) );
    }

    for ( UInt32 pass=0; pass<( foggedZero ? 2U : 1U ); ++pass )
    {
        const ParameterPtr& target = 0 == pass ? fogged : foggedZero;
        if ( 0 <= m_aerialSamplerIndex )
        {
            UniformParameterPtr atlas = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefAerialAtlas", m_aerialSamplerIndex );
            if ( !atlas )
                return false;
            // Ogre::RTShader::Function::callFunction takes a const std::vector< Operand >&
            std::vector< Operand > operands;
            operands.push_back( In( target ) );
            operands.push_back( In( worldPosition ) );
            operands.push_back( In( cameraPosition ) );
            operands.push_back( In( fogSun ) );
            operands.push_back( In( m_constants[ CONSTANT_SUN_ILLUMINANCE ] ) );
            operands.push_back( In( m_constants[ CONSTANT_AERIAL ] ) );
            operands.push_back( In( atlas ) );
            operands.push_back( Out( target ) );
            psMain->getStage( FFP_PS_FOG + 5 ).callFunction( "GUCEF_applyAerialPerspective", operands );
        }
        std::vector< Operand > operands;
        operands.push_back( In( target ) );
        operands.push_back( In( worldPosition ) );
        operands.push_back( In( cameraPosition ) );
        for ( UInt32 i=CONSTANT_FOG0; i<CONSTANT_SUN; ++i )
            operands.push_back( In( m_constants[ i ] ) );
        operands.push_back( In( fogSun ) );
        operands.push_back( Out( target ) );
        psMain->getStage( FFP_PS_FOG + 10 ).callFunction( "GUCEF_applyHeightFog", operands );
    }
    if ( specular )
        psMain->getStage( FFP_PS_FOG + 11 ).sub( In( fogged ).xyz(), In( foggedZero ).xyz(), Out( specular ).xyz() );
    else
    if ( m_isMultiplicative )
    {
        psMain->getStage( FFP_PS_FOG + 11 ).sub( In( colour ).xyz(), In( foggedZero ).xyz(), Out( colour ).xyz() );
        psMain->getStage( FFP_PS_FOG + 12 ).add( In( colour ).xyz(), In( Ogre::Vector3( 1.0f, 1.0f, 1.0f ) ), Out( colour ).xyz() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CHeightFogSubRenderState::updateGpuProgramsParams( Ogre::Renderable* rend                   ,
                                                   const Ogre::Pass* pass                   ,
                                                   const Ogre::AutoParamDataSource* source  ,
                                                   const Ogre::LightList* lightList         )
{GUCEF_TRACE;

    if ( !m_sharedParameters )
        return;
    for ( UInt32 i=0; i<SharedConstantCount; ++i )
    {
        if ( m_constants[ i ] )
            m_constants[ i ]->setGpuParameter( m_sharedParameters->getFloatPointer( m_sharedIndices[ i ] ), 1, 4 );
    }
    CCloudShadowSubRenderState::WriteConstants( m_cloudShadowConstants );
}

/*-------------------------------------------------------------------------*/

Int32
CHeightFogSubRenderState::GetAerialPerspectiveSamplerIndex( void ) const
{GUCEF_TRACE;

    return m_aerialSamplerIndex;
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
