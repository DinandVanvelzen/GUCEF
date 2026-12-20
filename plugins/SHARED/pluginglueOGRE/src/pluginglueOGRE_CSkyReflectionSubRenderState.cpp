/*
 *  pluginglueOGRE: the sub render state of the run time shader system that adds the specular reflection of the sky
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

#include "OgreException.h"
#include "OgreGpuProgramManager.h"
#include "OgrePass.h"
#include "OgrePixelFormat.h"
#include "OgreTechnique.h"
#include "OgreTextureManager.h"
#include "OgreTextureUnitState.h"
#include "OgreShaderFFPRenderState.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderProgramSet.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"
#include "OgreShaderRenderState.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyAmbientSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYAMBIENTSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CBakedLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CBAKEDLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#include "pluginglueOGRE_CSkyReflectionSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKYREFLECTIONSUBRENDERSTATE_H ? */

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

typedef GUCEF::map< Ogre::String, Ogre::TexturePtr > TSchemeTextureMap;

/** The environment cubes of the material schemes */
TSchemeTextureMap&
GetSchemeTextures( void )
{GUCEF_TRACE;

    static TSchemeTextureMap textures;
    return textures;
}

/** The name of the local parameter with the material values of Ogre's Cook Torrance lighting */
const char* const PixelParameterName = "pixel";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CSkyReflectionSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName = "GucefSkyReflection";
    return typeName;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSkyReflectionSubRenderState::GetEnvironmentSamplerName( void )
{GUCEF_TRACE;

    static const Ogre::String samplerName = "gucefSkyEnvironment";
    return samplerName;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSkyReflectionSubRenderState::GetDfgTableName( void )
{GUCEF_TRACE;

    static const Ogre::String tableName = "dfgLUTmultiscatter.dds";
    return tableName;
}

/*-------------------------------------------------------------------------*/

void
CSkyReflectionSubRenderState::SetEnvironmentTexture( const Ogre::String& schemeName, const Ogre::TexturePtr& texture )
{GUCEF_TRACE;

    TSchemeTextureMap& textures = GetSchemeTextures();
    if ( texture )
        textures[ schemeName ] = texture;
    else
        textures.erase( schemeName );
}

/*-------------------------------------------------------------------------*/

Ogre::TexturePtr
CSkyReflectionSubRenderState::GetEnvironmentTexture( const Ogre::String& schemeName )
{GUCEF_TRACE;

    const TSchemeTextureMap& textures = GetSchemeTextures();
    TSchemeTextureMap::const_iterator i = textures.find( schemeName );
    if ( i == textures.end() )
        return Ogre::TexturePtr();
    return (*i).second;
}

/*-------------------------------------------------------------------------*/

CSkyReflectionSubRenderState::CSkyReflectionSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_skyLight()
    , m_sharedParameters()
    , m_skyLightIndex( 0 )
    , m_dfgSamplerIndex( -1 )
    , m_environmentSamplerIndex( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSkyReflectionSubRenderState::~CSkyReflectionSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSkyReflectionSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CSkyReflectionSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    // the order of Ogre's image based lighting state: after the Cook Torrance state made the "pixel" parameters
    return Ogre::RTShader::FFP_LIGHTING + 10;
}

/*-------------------------------------------------------------------------*/

void
CSkyReflectionSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CSkyReflectionSubRenderState& other = static_cast< const CSkyReflectionSubRenderState& >( rhs );
    m_dfgSamplerIndex = other.m_dfgSamplerIndex;
    m_environmentSamplerIndex = other.m_environmentSamplerIndex;
}

/*-------------------------------------------------------------------------*/

bool
CSkyReflectionSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    m_dfgSamplerIndex = -1;
    m_environmentSamplerIndex = -1;
    if ( GUCEF_NULL == renderState || GUCEF_NULL == srcPass || GUCEF_NULL == dstPass || !srcPass->getLightingEnabled() )
        return false;
    // the specular layer belongs to the metal roughness lighting, Ogre's or that of GUCEF (graph materials, gucef_lighting) in a
    // lit model; a material with its own environment keeps that one
    if ( ( GUCEF_NULL == renderState->getSubRenderState( Ogre::RTShader::SRS_COOK_TORRANCE_LIGHTING ) &&
           GUCEF_NULL == renderState->getSubRenderState( CPbrLightingSubRenderState::GetTypeName() ) ) ||
         CPbrLightingSubRenderState::IsUnlit( *renderState ) || CPbrLightingSubRenderState::IsHair( *renderState ) ||
         GUCEF_NULL != renderState->getSubRenderState( Ogre::RTShader::SRS_IMAGE_BASED_LIGHTING ) )
        return false;
    // the level of a cube is chosen in the fragment program: OpenGL ES 3 for GLSL ES
    if ( Ogre::RTShader::ShaderGenerator::getSingleton().getTargetLanguage() == "glsles" &&
         !Ogre::GpuProgramManager::getSingleton().isSyntaxSupported( "glsl300es" ) )
        return false;
    const Ogre::Technique* technique = dstPass->getParent();
    if ( GUCEF_NULL == technique )
        return false;
    Ogre::TexturePtr environment = GetEnvironmentTexture( technique->getSchemeName() );
    if ( !environment )
        return false;

    Ogre::TexturePtr dfgTable;
    try
    {
        dfgTable = Ogre::TextureManager::getSingleton().load( GetDfgTableName(), Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D, 0 );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSkyReflectionSubRenderState: The DFG table " << GetDfgTableName()
            << " of the run time shader system is not available, no sky reflection: " << e.getDescription() );
        return false;
    }

    Ogre::TextureUnitState* unit = dstPass->createTextureUnitState();
    unit->setTexture( dfgTable );
    unit->setNumMipmaps( 0 );
    unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
    m_dfgSamplerIndex = (Int32) dstPass->getNumTextureUnitStates() - 1;

    unit = dstPass->createTextureUnitState();
    unit->setTexture( environment );
    unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
    unit->setTextureFiltering( Ogre::TFO_TRILINEAR );
    // the capture holds linear floats; an 8 bit cube is sRGB encoded
    const Ogre::PixelFormat format = environment->getFormat();
    unit->setHardwareGammaEnabled( !Ogre::PixelUtil::isFloatingPoint( format ) && Ogre::PF_BC6H_UF16 != format && Ogre::PF_BC6H_SF16 != format );
    m_environmentSamplerIndex = (Int32) dstPass->getNumTextureUnitStates() - 1;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSkyReflectionSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet || m_environmentSamplerIndex < 0 || m_dfgSamplerIndex < 0 )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == vsProgram || GUCEF_NULL == psProgram )
        return false;
    Function* vsMain = vsProgram->getEntryPointFunction();
    Function* psMain = psProgram->getEntryPointFunction();

    ParameterPtr pixel = psMain->getLocalParameter( PixelParameterName );
    if ( !pixel )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSkyReflectionSubRenderState: The pass has no parameters of the Cook Torrance lighting" );
        return false;
    }

    m_sharedParameters = CSkyAmbientSubRenderState::GetSharedParameters();
    if ( !m_sharedParameters )
        return false;
    const Ogre::String& skyLightName = CSkyAmbientSubRenderState::GetSharedConstantName( CSkyAmbientSubRenderState::SkyLightConstant );
    const Ogre::GpuConstantDefinitionMap& definitions = m_sharedParameters->getConstantDefinitions().map;
    Ogre::GpuConstantDefinitionMap::const_iterator definition = definitions.find( skyLightName );
    if ( definition == definitions.end() )
        return false;
    m_skyLightIndex = (*definition).second.physicalIndex;
    m_skyLight = psProgram->resolveParameter( Ogre::GCT_FLOAT4, skyLightName );

    ParameterPtr vsOutViewPos = vsMain->resolveOutputParameter( Parameter::SPC_POSITION_VIEW_SPACE );
    ParameterPtr viewPos = psMain->resolveInputParameter( vsOutViewPos );
    ParameterPtr viewNormal = psMain->getLocalParameter( Parameter::SPC_NORMAL_VIEW_SPACE );
    if ( !viewNormal )
        viewNormal = psMain->resolveInputParameter( vsMain->resolveOutputParameter( Parameter::SPC_NORMAL_VIEW_SPACE ) );
    // the reflection is specular light: with the diffuse and the specular light written apart it goes to the specular output
    ParameterPtr colour = CPbrLightingSubRenderState::GetSplitSpecularOutput( *psMain );
    if ( !colour )
        colour = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    UniformParameterPtr dfgSampler = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefSkyDfgTable", m_dfgSamplerIndex );
    UniformParameterPtr environment = psProgram->resolveParameter( Ogre::GCT_SAMPLERCUBE, GetEnvironmentSamplerName(), m_environmentSamplerIndex );
    UniformParameterPtr environmentSize = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_TEXTURE_SIZE, m_environmentSamplerIndex );
    UniformParameterPtr invView = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_INVERSE_VIEW_MATRIX );
    if ( !m_skyLight || !viewPos || !viewNormal || !colour || !dfgSampler || !environment || !environmentSize || !invView )
        return false;

    psProgram->addDependency( "RTSLib_IBL" );
    psProgram->addDependency( "GucefSkyLight" );
    psProgram->addDependency( "GucefSkyLightPbr" );

    // between the parameters of the Cook Torrance state (FFP_PS_PBR_LIGHTING_BEGIN) and its lights, which use pixel.dfg
    // (FFP_PS_PBR_LIGHTING_END); the texture size w is the number of levels below the first, the level of roughness 1
    std::vector< Operand > operands;
    operands.push_back( InOut( pixel ) );
    operands.push_back( In( viewNormal ) );
    // the layers of the lighting state of a graph with anisotropy or a clear coat
    ParameterPtr reflectNormal = psMain->getLocalParameter( CPbrLightingSubRenderState::GetReflectNormalName() );
    ParameterPtr coat = psMain->getLocalParameter( CPbrLightingSubRenderState::GetCoatName() );
    operands.push_back( reflectNormal ? In( reflectNormal ) : In( viewNormal ) );
    operands.push_back( coat ? In( coat ) : In( Ogre::Vector2( 0.0f, 1.0f ) ) );
    operands.push_back( In( viewPos ) );
    operands.push_back( In( invView ) );
    operands.push_back( In( dfgSampler ) );
    operands.push_back( In( environment ) );
    operands.push_back( In( environmentSize ).w() );
    // a pass with baked reflection probes takes their weight off the sky
    ParameterPtr bakedWeight = psMain->getLocalParameter( CBakedLightingSubRenderState::GetReflectionWeightName() );
    if ( bakedWeight )
    {
        ParameterPtr skyShare = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefSkyReflectionShare" );
        ParameterPtr skyLight = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefSkyLightScaled" );
        if ( !skyShare || !skyLight )
            return false;
        FunctionStageRef stage = psMain->getStage( FFP_PS_PBR_LIGHTING_BEGIN + 5 );
        stage.sub( In( 1.0f ), In( bakedWeight ), Out( skyShare ) );
        stage.mul( In( m_skyLight ), In( skyShare ), Out( skyLight ) );
        operands.push_back( In( skyLight ) );
    }
    else
    {
        operands.push_back( In( m_skyLight ) );
    }
    operands.push_back( InOut( colour ).xyz() );
    psMain->getStage( FFP_PS_PBR_LIGHTING_BEGIN + 5 ).callFunction( "GUCEF_evaluateSkyReflection", operands );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSkyReflectionSubRenderState::updateGpuProgramsParams( Ogre::Renderable* rend                   ,
                                                       const Ogre::Pass* pass                   ,
                                                       const Ogre::AutoParamDataSource* source  ,
                                                       const Ogre::LightList* lightList         )
{GUCEF_TRACE;

    if ( !m_skyLight || !m_sharedParameters )
        return;
    // the reflection factor times the reflection intensity of the scene look
    const float* skyLight = m_sharedParameters->getFloatPointer( m_skyLightIndex );
    Float32 values[ 4 ] = { skyLight[ 0 ], skyLight[ 1 ], skyLight[ 2 ], skyLight[ 3 ] };
    const Ogre::GpuConstantDefinitionMap& definitions = m_sharedParameters->getConstantDefinitions().map;
    Ogre::GpuConstantDefinitionMap::const_iterator scale = definitions.find( CSkyAmbientSubRenderState::GetSharedConstantName( CSkyAmbientSubRenderState::IndirectScaleConstant ) );
    if ( scale != definitions.end() )
        CSkyAmbientSubRenderState::ApplyIndirectScale( CSkyAmbientSubRenderState::SkyLightConstant, m_sharedParameters->getFloatPointer( (*scale).second.physicalIndex ), values );
    m_skyLight->setGpuParameter( values, 1, 4 );
}

/*-------------------------------------------------------------------------*/

Int32
CSkyReflectionSubRenderState::GetEnvironmentSamplerIndex( void ) const
{GUCEF_TRACE;

    return m_environmentSamplerIndex;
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
