/*
 *  pluginglueOGRE: the sub render state of the run time shader system that lights surfaces with the diffuse light of the sky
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

#include "OgrePass.h"
#include "OgreShaderFFPRenderState.h"
#include "OgreShaderProgramSet.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"
#include "OgreShaderRenderState.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyReflectionSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CBakedLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyAmbientSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H ? */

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

/** The id of the colour of the vertex that the vertex program hands to the fragment program, of this state only */
const int VertexAmbientContent = Ogre::RTShader::Parameter::SPC_CUSTOM_CONTENT_BEGIN + 2111;

/** The name of the local parameter with the material values of Ogre's Cook Torrance lighting */
const char* const PixelParameterName = "pixel";

/*-------------------------------------------------------------------------*/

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

/** The irradiance divided by pi of the harmonics for the unit direction ( x, y, z ) */
void
Irradiance( const MATH::CSphericalHarmonicsL2& radiance, Float32 x, Float32 y, Float32 z, Float32 ( &rgb )[ 3 ] )
{GUCEF_TRACE;

    radiance.EvaluateIrradiance( x, y, z, rgb );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CSkyAmbientSubRenderState::SharedConstantCount;
const UInt32 CSkyAmbientSubRenderState::SkyLightConstant;

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSkyAmbientSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName = "GucefSkyAmbient";
    return typeName;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSkyAmbientSubRenderState::GetSharedConstantName( UInt32 index )
{GUCEF_TRACE;

    static const Ogre::String names[ SharedConstantCount ] = { "gucefSkyShAr", "gucefSkyShAg", "gucefSkyShAb", "gucefSkyShBr",
                                                               "gucefSkyShBg", "gucefSkyShBb", "gucefSkyShC", "gucefSkyLight",
                                                               "gucefIndirectScale" };
    static const Ogre::String none;
    return index < SharedConstantCount ? names[ index ] : none;
}

/*-------------------------------------------------------------------------*/

Ogre::GpuSharedParametersPtr
CSkyAmbientSubRenderState::GetSharedParameters( void )
{GUCEF_TRACE;

    Ogre::GpuSharedParametersPtr parameters = CExposureSubRenderState::GetSharedParameters();
    if ( !parameters )
        return parameters;
    size_t physicalIndex = 0;
    if ( !FindConstantIndex( *parameters, GetSharedConstantName( 0 ), physicalIndex ) )
    {
        for ( UInt32 i=0; i<SharedConstantCount; ++i )
        {
            const Ogre::Real value = IndirectScaleConstant == i ? 1.0f : 0.0f;
            parameters->addConstantDefinition( GetSharedConstantName( i ), Ogre::GCT_FLOAT4 );
            parameters->setNamedConstant( GetSharedConstantName( i ), Ogre::Vector4( value, value, value, value ) );
        }
    }
    return parameters;
}

/*-------------------------------------------------------------------------*/

void
CSkyAmbientSubRenderState::GetIrradiancePolynomial( const MATH::CSphericalHarmonicsL2& radiance, Float32 constants[ 7 ][ 4 ] )
{GUCEF_TRACE;

    // E( n ) = A + B . n + Cxy x y + Cyz y z + Czz z z + Czx z x + D ( x x - y y ) on the unit sphere (z z stands in for
    // x x + y y + z z - 1 being 0): the axes give B ( odd part ), A + D, A - D, A + Czz ( even part ); the diagonals of
    // the coordinate planes give the mixed terms, ( E( s, s ) + E( -s, -s ) - E( s, -s ) - E( -s, s ) ) / 2 with s = 1 / sqrt 2
    const Float32 s = sqrtf( 0.5f );
    Float32 px[ 3 ], nx[ 3 ], py[ 3 ], ny[ 3 ], pz[ 3 ], nz[ 3 ];
    Irradiance( radiance, 1.0f, 0.0f, 0.0f, px );
    Irradiance( radiance, -1.0f, 0.0f, 0.0f, nx );
    Irradiance( radiance, 0.0f, 1.0f, 0.0f, py );
    Irradiance( radiance, 0.0f, -1.0f, 0.0f, ny );
    Irradiance( radiance, 0.0f, 0.0f, 1.0f, pz );
    Irradiance( radiance, 0.0f, 0.0f, -1.0f, nz );
    Float32 xy[ 4 ][ 3 ], yz[ 4 ][ 3 ], zx[ 4 ][ 3 ];
    const Float32 signs[ 4 ][ 2 ] = { { 1.0f, 1.0f }, { -1.0f, -1.0f }, { 1.0f, -1.0f }, { -1.0f, 1.0f } };
    for ( UInt32 i=0; i<4; ++i )
    {
        Irradiance( radiance, signs[ i ][ 0 ] * s, signs[ i ][ 1 ] * s, 0.0f, xy[ i ] );
        Irradiance( radiance, 0.0f, signs[ i ][ 0 ] * s, signs[ i ][ 1 ] * s, yz[ i ] );
        Irradiance( radiance, signs[ i ][ 1 ] * s, 0.0f, signs[ i ][ 0 ] * s, zx[ i ] );
    }
    for ( UInt32 c=0; c<3; ++c )
    {
        const Float32 evenX = 0.5f * ( px[ c ] + nx[ c ] );
        const Float32 evenY = 0.5f * ( py[ c ] + ny[ c ] );
        const Float32 evenZ = 0.5f * ( pz[ c ] + nz[ c ] );
        const Float32 a = 0.5f * ( evenX + evenY );
        const Float32 d = 0.5f * ( evenX - evenY );
        constants[ c ][ 0 ] = 0.5f * ( px[ c ] - nx[ c ] );
        constants[ c ][ 1 ] = 0.5f * ( py[ c ] - ny[ c ] );
        constants[ c ][ 2 ] = 0.5f * ( pz[ c ] - nz[ c ] );
        constants[ c ][ 3 ] = a;
        constants[ 3 + c ][ 0 ] = 0.5f * ( xy[ 0 ][ c ] + xy[ 1 ][ c ] - xy[ 2 ][ c ] - xy[ 3 ][ c ] );
        constants[ 3 + c ][ 1 ] = 0.5f * ( yz[ 0 ][ c ] + yz[ 1 ][ c ] - yz[ 2 ][ c ] - yz[ 3 ][ c ] );
        constants[ 3 + c ][ 2 ] = evenZ - a;
        constants[ 3 + c ][ 3 ] = 0.5f * ( zx[ 0 ][ c ] + zx[ 1 ][ c ] - zx[ 2 ][ c ] - zx[ 3 ][ c ] );
        constants[ 6 ][ c ] = d;
    }
    constants[ 6 ][ 3 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CSkyAmbientSubRenderState::EvaluateIrradiancePolynomial( const Float32 constants[ 7 ][ 4 ], Float32 x, Float32 y, Float32 z, Float32 rgb[ 3 ] )
{GUCEF_TRACE;

    const Float32 linear[ 4 ] = { x, y, z, 1.0f };
    const Float32 quadratic[ 4 ] = { x * y, y * z, z * z, z * x };
    for ( UInt32 c=0; c<3; ++c )
    {
        Float32 e = constants[ 6 ][ c ] * ( x * x - y * y );
        for ( UInt32 i=0; i<4; ++i )
            e += constants[ c ][ i ] * linear[ i ] + constants[ 3 + c ][ i ] * quadratic[ i ];
        rgb[ c ] = e > 0.0f ? e : 0.0f;
    }
}

/*-------------------------------------------------------------------------*/

bool
CSkyAmbientSubRenderState::SetSharedSkyLight( const MATH::CSphericalHarmonicsL2& radiance, Float32 intensity, Float32 reflectionLuminance )
{GUCEF_TRACE;

    Ogre::GpuSharedParametersPtr parameters = GetSharedParameters();
    if ( !parameters )
        return false;
    MATH::CSphericalHarmonicsL2 scaled = radiance;
    scaled.Scale( intensity );
    Float32 constants[ 7 ][ 4 ];
    GetIrradiancePolynomial( scaled, constants );
    for ( UInt32 i=0; i<7; ++i )
        parameters->setNamedConstant( GetSharedConstantName( i ), Ogre::Vector4( constants[ i ][ 0 ], constants[ i ][ 1 ], constants[ i ][ 2 ], constants[ i ][ 3 ] ) );
    parameters->setNamedConstant( GetSharedConstantName( SkyLightConstant ), Ogre::Vector4( reflectionLuminance, 1.0f, 0.0f, 0.0f ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkyAmbientSubRenderState::ClearSharedSkyLight( void )
{GUCEF_TRACE;

    Ogre::GpuSharedParametersPtr parameters = GetSharedParameters();
    if ( !parameters )
        return false;
    for ( UInt32 i=0; i<=SkyLightConstant; ++i )
        parameters->setNamedConstant( GetSharedConstantName( i ), Ogre::Vector4( 0, 0, 0, 0 ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkyAmbientSubRenderState::SetSharedIndirectScale( const Float32 diffuse[ 3 ], Float32 reflection )
{GUCEF_TRACE;

    Ogre::GpuSharedParametersPtr parameters = GetSharedParameters();
    if ( !parameters )
        return false;
    parameters->setNamedConstant( GetSharedConstantName( IndirectScaleConstant ), Ogre::Vector4( diffuse[ 0 ], diffuse[ 1 ], diffuse[ 2 ], reflection ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSkyAmbientSubRenderState::ApplyIndirectScale( UInt32 index, const Float32 indirectScale[ 4 ], Float32 values[ 4 ] )
{GUCEF_TRACE;

    // shAr, shAg, shAb, shBr, shBg, shBb hold one colour channel each, shC the three
    if ( index < 6 )
    {
        for ( UInt32 i=0; i<4; ++i )
            values[ i ] *= indirectScale[ index % 3 ];
    }
    else if ( 6 == index )
    {
        for ( UInt32 i=0; i<3; ++i )
            values[ i ] *= indirectScale[ i ];
    }
    else if ( SkyLightConstant == index )
    {
        values[ 0 ] *= indirectScale[ 3 ];
    }
}

/*-------------------------------------------------------------------------*/

bool
CSkyAmbientSubRenderState::GetSharedConstant( UInt32 index, Float32 values[ 4 ] )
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

CSkyAmbientSubRenderState::CSkyAmbientSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_sharedParameters()
    , m_isVertexColourAmbient( false )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<SharedConstantCount; ++i )
        m_sharedIndices[ i ] = 0;
}

/*-------------------------------------------------------------------------*/

CSkyAmbientSubRenderState::~CSkyAmbientSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSkyAmbientSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CSkyAmbientSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    // after the lighting states (FFP_LIGHTING, which also orders Ogre's Cook Torrance state) and the reflection
    // (FFP_LIGHTING + 10): its programs use their parameters. Not FFP_LIGHTING itself: a state of that order replaces the lighting.
    return Ogre::RTShader::FFP_LIGHTING + 20;
}

/*-------------------------------------------------------------------------*/

void
CSkyAmbientSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CSkyAmbientSubRenderState& other = static_cast< const CSkyAmbientSubRenderState& >( rhs );
    m_isVertexColourAmbient = other.m_isVertexColourAmbient;
}

/*-------------------------------------------------------------------------*/

bool
CSkyAmbientSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    m_isVertexColourAmbient = false;
    if ( GUCEF_NULL == renderState || GUCEF_NULL == srcPass || !srcPass->getLightingEnabled() )
        return false;
    // a material with its own environment lighting has its diffuse sky light in there, an unlit one takes no light
    if ( GUCEF_NULL != renderState->getSubRenderState( Ogre::RTShader::SRS_IMAGE_BASED_LIGHTING ) || CPbrLightingSubRenderState::IsUnlit( *renderState ) )
        return false;
    // a pass with baked diffuse light (a lightmap or light probes) has its sky light in there
    const Ogre::RTShader::SubRenderState* baked = renderState->getSubRenderState( CBakedLightingSubRenderState::GetTypeName() );
    if ( GUCEF_NULL != baked && static_cast< const CBakedLightingSubRenderState* >( baked )->HasDiffuse() )
        return false;
    m_isVertexColourAmbient = 0 != ( srcPass->getVertexColourTracking() & Ogre::TVC_AMBIENT );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkyAmbientSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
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

    m_sharedParameters = GetSharedParameters();
    if ( !m_sharedParameters )
        return false;
    // the polynomial; "gucefSkyLight" is for the reflection state
    for ( UInt32 i=0; i<SkyLightConstant; ++i )
    {
        if ( !FindConstantIndex( *m_sharedParameters, GetSharedConstantName( i ), m_sharedIndices[ i ] ) )
            return false;
        m_constants[ i ] = psProgram->resolveParameter( Ogre::GCT_FLOAT4, GetSharedConstantName( i ) );
        if ( !m_constants[ i ] )
            return false;
    }
    if ( !FindConstantIndex( *m_sharedParameters, GetSharedConstantName( IndirectScaleConstant ), m_sharedIndices[ IndirectScaleConstant ] ) )
        return false;
    psProgram->addDependency( "GucefSkyLight" );

    // the normal in view space: that of the lighting (a normal map writes a local one), else passed on by the vertex program.
    // The output of the vertex program is written here also when another state resolved it: the per pixel lighting without
    // lights declares it without writing it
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
    ParameterPtr worldNormal = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefSkyWorldNormal" );
    ParameterPtr colour = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    if ( !viewNormal || !invView || !worldNormal || !colour )
        return false;

    ParameterPtr pixel = psMain->getLocalParameter( PixelParameterName );
    if ( pixel )
    {
        // Cook Torrance: the diffuse layer in the lighting stage, after the reflection (FFP_PS_PBR_LIGHTING_BEGIN + 5) set pixel.dfg
        // the library also holds the reflection, which uses Ogre's image based lighting library
        psProgram->addDependency( "RTSLib_IBL" );
        psProgram->addDependency( "GucefSkyLightPbr" );
        // a sampler parameter is named after its suggested name plus its sampler index
        bool hasReflection = false;
        const Ogre::String& environmentName = CSkyReflectionSubRenderState::GetEnvironmentSamplerName();
        const UniformParameterList& parameters = psProgram->getParameters();
        for ( UniformParameterList::const_iterator p = parameters.begin(); p != parameters.end(); ++p )
        {
            if ( (*p)->getType() == Ogre::GCT_SAMPLERCUBE && 0 == (*p)->getName().compare( 0, environmentName.size(), environmentName ) )
            {
                hasReflection = true;
                break;
            }
        }
        FunctionStageRef stage = psMain->getStage( FFP_PS_PBR_LIGHTING_BEGIN + 6 );
        stage.callFunction( "GUCEF_skyWorldNormal", In( viewNormal ), In( invView ), Out( worldNormal ) );
        std::vector< Operand > operands;
        operands.push_back( In( pixel ) );
        operands.push_back( In( worldNormal ) );
        ParameterPtr coat = psMain->getLocalParameter( CPbrLightingSubRenderState::GetCoatName() );
        operands.push_back( coat ? In( coat ) : In( Ogre::Vector2( 0.0f, 1.0f ) ) );
        operands.push_back( In( hasReflection ? 1.0f : 0.0f ) );
        for ( UInt32 i=0; i<7; ++i )
            operands.push_back( In( m_constants[ i ] ) );
        operands.push_back( InOut( colour ).xyz() );
        stage.callFunction( "GUCEF_addSkyAmbientPbr", operands );
        return true;
    }

    // fixed function lighting: the lit colour is in the output colour after FFP_PS_COLOUR_BEGIN + 1 (per pixel lighting) and
    // goes into the texturing (FFP_PS_TEXTURING)
    ParameterPtr ambientColour;
    if ( m_isVertexColourAmbient )
    {
        // the colour of the vertex after the fixed function colour state made it linear (FFP_VS_COLOUR)
        ParameterPtr vsInColour = vsMain->resolveInputParameter( Parameter::SPC_COLOR_DIFFUSE );
        ParameterPtr vsOutColour = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, (Parameter::Content) VertexAmbientContent, Ogre::GCT_FLOAT4 );
        if ( !vsInColour || !vsOutColour )
            return false;
        vsMain->getStage( FFP_VS_COLOUR + 1 ).assign( In( vsInColour ), Out( vsOutColour ) );
        ambientColour = psMain->resolveInputParameter( vsOutColour );
    }
    else
    {
        ambientColour = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_SURFACE_AMBIENT_COLOUR );
    }
    if ( !ambientColour )
        return false;
    FunctionStageRef stage = psMain->getStage( FFP_PS_COLOUR_BEGIN + 2 );
    stage.callFunction( "GUCEF_skyWorldNormal", In( viewNormal ), In( invView ), Out( worldNormal ) );
    std::vector< Operand > operands;
    operands.push_back( In( worldNormal ) );
    operands.push_back( In( ambientColour ) );
    for ( UInt32 i=0; i<7; ++i )
        operands.push_back( In( m_constants[ i ] ) );
    operands.push_back( InOut( colour ) );
    stage.callFunction( "GUCEF_addSkyAmbient", operands );
    // the per pixel lighting keeps a copy of the lit colour as the diffuse colour of the texturing
    ParameterPtr diffuse = psMain->getLocalParameter( Parameter::SPC_COLOR_DIFFUSE );
    if ( diffuse )
        stage.assign( In( colour ), Out( diffuse ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSkyAmbientSubRenderState::updateGpuProgramsParams( Ogre::Renderable* rend                   ,
                                                    const Ogre::Pass* pass                   ,
                                                    const Ogre::AutoParamDataSource* source  ,
                                                    const Ogre::LightList* lightList         )
{GUCEF_TRACE;

    if ( !m_sharedParameters )
        return;
    const float* scale = m_sharedParameters->getFloatPointer( m_sharedIndices[ IndirectScaleConstant ] );
    for ( UInt32 i=0; i<SkyLightConstant; ++i )
    {
        if ( !m_constants[ i ] )
            continue;
        const float* source = m_sharedParameters->getFloatPointer( m_sharedIndices[ i ] );
        Float32 values[ 4 ] = { source[ 0 ], source[ 1 ], source[ 2 ], source[ 3 ] };
        ApplyIndirectScale( i, scale, values );
        m_constants[ i ]->setGpuParameter( values, 1, 4 );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSkyAmbientSubRenderState::IsVertexColourAmbient( void ) const
{GUCEF_TRACE;

    return m_isVertexColourAmbient;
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
