/*
 *  pluginglueOGRE: the run time shader system sub render state for the shadow of the clouds on lit surfaces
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
#include "OgreShaderFFPRenderState.h"
#include "OgreShaderProgramSet.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"
#include "OgreShaderRenderState.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#include "pluginglueOGRE_CCloudShadowSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CCLOUDSHADOWSUBRENDERSTATE_H ? */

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

/** The id of the world position that the vertex program hands to the fragment program for the cloud shadow */
const int WorldPositionContent = Ogre::RTShader::Parameter::SPC_CUSTOM_CONTENT_BEGIN + 2102;

/*-------------------------------------------------------------------------*/

/** The cloud shadow map of the process */
Ogre::TexturePtr&
GetTextureSlot( void )
{GUCEF_TRACE;

    static Ogre::TexturePtr texture;
    return texture;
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

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CCloudShadowSubRenderState::SharedConstantCount;

/*-------------------------------------------------------------------------*/

const Ogre::String&
CCloudShadowSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName = "GucefCloudShadow";
    return typeName;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CCloudShadowSubRenderState::GetSharedConstantName( UInt32 index )
{GUCEF_TRACE;

    static const Ogre::String names[ SharedConstantCount ] = { "gucefCloudShadow", "gucefCloudShadowCentre" };
    static const Ogre::String none;
    return index < SharedConstantCount ? names[ index ] : none;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CCloudShadowSubRenderState::GetSamplerName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gucefCloudShadowMap";
    return name;
}

/*-------------------------------------------------------------------------*/

Ogre::GpuSharedParametersPtr
CCloudShadowSubRenderState::GetSharedParameters( void )
{GUCEF_TRACE;

    Ogre::GpuSharedParametersPtr parameters = CExposureSubRenderState::GetSharedParameters();
    if ( !parameters )
        return parameters;
    size_t physicalIndex = 0;
    if ( !FindConstantIndex( *parameters, GetSharedConstantName( 0 ), physicalIndex ) )
    {
        for ( UInt32 i=0; i<SharedConstantCount; ++i )
        {
            parameters->addConstantDefinition( GetSharedConstantName( i ), Ogre::GCT_FLOAT4 );
            parameters->setNamedConstant( GetSharedConstantName( i ), Ogre::Vector4( 0, 0, 0, 0 ) );
        }
    }
    return parameters;
}

/*-------------------------------------------------------------------------*/

bool
CCloudShadowSubRenderState::SetSharedCloudShadow( bool isOn, Float32 bottomAltitude, Float32 extent, const Float32 centre[ 2 ], const Float32 sunDirection[ 3 ] )
{GUCEF_TRACE;

    Ogre::GpuSharedParametersPtr parameters = GetSharedParameters();
    if ( !parameters )
        return false;
    const bool on = isOn && extent > 0.0f && sunDirection[ 1 ] > 0.0f;
    parameters->setNamedConstant( GetSharedConstantName( 0 ), Ogre::Vector4( on ? 1.0f : 0.0f, bottomAltitude, extent > 0.0f ? 1.0f / extent : 0.0f, 0.0f ) );
    parameters->setNamedConstant( GetSharedConstantName( 1 ), Ogre::Vector4( centre[ 0 ], centre[ 1 ],
                                                                             on ? sunDirection[ 0 ] / sunDirection[ 1 ] : 0.0f,
                                                                             on ? sunDirection[ 2 ] / sunDirection[ 1 ] : 0.0f ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCloudShadowSubRenderState::GetSharedConstant( UInt32 index, Float32 values[ 4 ] )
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
CCloudShadowSubRenderState::SetSharedTexture( const Ogre::TexturePtr& texture )
{GUCEF_TRACE;

    GetTextureSlot() = texture;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CCloudShadowSubRenderState::GetSharedTexture( void )
{GUCEF_TRACE;

    return GetTextureSlot();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::ParameterPtr
CCloudShadowSubRenderState::ResolveWorldPosition( Ogre::RTShader::Program& vsProgram, Ogre::RTShader::Program& psProgram )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    vsProgram.addDependency( "GucefCloudShadow" );
    psProgram.addDependency( "GucefCloudShadow" );
    Function* vsMain = vsProgram.getEntryPointFunction();
    Function* psMain = psProgram.getEntryPointFunction();
    ParameterPtr clipPosition = vsMain->resolveOutputParameter( Parameter::SPC_POSITION_PROJECTIVE_SPACE );
    UniformParameterPtr invViewProj = vsProgram.resolveParameter( Ogre::GpuProgramParameters::ACT_INVERSE_VIEWPROJ_MATRIX );
    ParameterPtr vsWorldPosition = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, (Parameter::Content) WorldPositionContent, Ogre::GCT_FLOAT3 );
    if ( !clipPosition || !invViewProj || !vsWorldPosition )
        return ParameterPtr();
    vsMain->getStage( FFP_VS_FOG ).callFunction( "GUCEF_cloudShadowWorldPosition", In( invViewProj ), In( clipPosition ), Out( vsWorldPosition ) );
    ParameterPtr worldPosition = psMain->resolveInputParameter( vsWorldPosition );
    if ( worldPosition )
        worldPosition->setHighP( true );
    return worldPosition;
}

/*-------------------------------------------------------------------------*/

bool
CCloudShadowSubRenderState::ResolveConstants( Ogre::RTShader::Program& psProgram, Ogre::RTShader::UniformParameterPtr constants[ SharedConstantCount ] )
{GUCEF_TRACE;

    if ( !GetSharedParameters() )
        return false;
    for ( UInt32 i=0; i<SharedConstantCount; ++i )
    {
        constants[ i ] = psProgram.resolveParameter( Ogre::GCT_FLOAT4, GetSharedConstantName( i ) );
        if ( !constants[ i ] )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CCloudShadowSubRenderState::WriteConstants( const Ogre::RTShader::UniformParameterPtr constants[ SharedConstantCount ] )
{GUCEF_TRACE;

    Float32 values[ 4 ];
    for ( UInt32 i=0; i<SharedConstantCount; ++i )
    {
        if ( constants[ i ] && GetSharedConstant( i, values ) )
            constants[ i ]->setGpuParameter( values, 1, 4 );
    }
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::UniformParameterPtr
CCloudShadowSubRenderState::FindSampler( Ogre::RTShader::Program& psProgram )
{GUCEF_TRACE;

    const Ogre::String& prefix = GetSamplerName();
    const Ogre::RTShader::UniformParameterList& parameters = psProgram.getParameters();
    for ( size_t i=0; i<parameters.size(); ++i )
    {
        const Ogre::String& name = parameters[ i ]->getName();
        if ( Ogre::GCT_SAMPLER2D != parameters[ i ]->getType() || name.size() <= prefix.size() || 0 != name.compare( 0, prefix.size(), prefix ) )
            continue;
        // the generator appends the unit number to the name
        bool isNumbered = true;
        for ( size_t c=prefix.size(); c<name.size() && isNumbered; ++c )
            isNumbered = name[ c ] >= '0' && name[ c ] <= '9';
        if ( isNumbered )
            return parameters[ i ];
    }
    return Ogre::RTShader::UniformParameterPtr();
}

/*-------------------------------------------------------------------------*/

void
CCloudShadowSubRenderState::ApplyToShadowFactor( Ogre::RTShader::Program& psProgram                                         ,
                                                 const Ogre::RTShader::UniformParameterPtr& sampler                         ,
                                                 const Ogre::RTShader::UniformParameterPtr constants[ SharedConstantCount ] ,
                                                 const Ogre::RTShader::ParameterPtr& worldPosition                          ,
                                                 const Ogre::RTShader::ParameterPtr& shadowFactor                           )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    psProgram.getEntryPointFunction()->getStage( FFP_PS_COLOUR_BEGIN + 1 ).callFunction( "GUCEF_applyCloudShadow",
        { In( sampler ), In( constants[ 0 ] ), In( constants[ 1 ] ), In( worldPosition ), InOut( shadowFactor ), At( 0 ) } );
}

/*-------------------------------------------------------------------------*/

CCloudShadowSubRenderState::CCloudShadowSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_samplerIndex( -1 )
    , m_hasShadowMapping( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCloudShadowSubRenderState::~CCloudShadowSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CCloudShadowSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CCloudShadowSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    // before Ogre's shadow mapping (FFP_LIGHTING - 1), which then finds the shadow factor array of this state, and before
    // the lighting, which reads that array when it makes its programs
    return Ogre::RTShader::FFP_LIGHTING - 2;
}

/*-------------------------------------------------------------------------*/

void
CCloudShadowSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CCloudShadowSubRenderState& other = static_cast< const CCloudShadowSubRenderState& >( rhs );
    m_samplerIndex = other.m_samplerIndex;
    m_hasShadowMapping = other.m_hasShadowMapping;
}

/*-------------------------------------------------------------------------*/

bool
CCloudShadowSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    m_samplerIndex = -1;
    m_hasShadowMapping = false;
    const Ogre::TexturePtr& texture = GetSharedTexture();
    if ( !texture || GUCEF_NULL == renderState || GUCEF_NULL == srcPass || GUCEF_NULL == dstPass || !srcPass->getLightingEnabled() )
        return false;
    if ( srcPass->getUserObjectBindings().getUserAny( "Terrain" ).has_value() )
        return false;
    // the per pixel lighting of Ogre, its metal roughness lighting and that of GUCEF in a lit model take the sun light through the shadow factor
    const bool isGucefLit = GUCEF_NULL != renderState->getSubRenderState( CPbrLightingSubRenderState::GetTypeName() ) && !CPbrLightingSubRenderState::IsUnlit( *renderState );
    if ( GUCEF_NULL == renderState->getSubRenderState( Ogre::RTShader::SRS_PER_PIXEL_LIGHTING ) &&
         GUCEF_NULL == renderState->getSubRenderState( Ogre::RTShader::SRS_COOK_TORRANCE_LIGHTING ) && !isGucefLit )
        return false;
    m_hasShadowMapping = GUCEF_NULL != renderState->getSubRenderState( Ogre::RTShader::SRS_SHADOW_MAPPING );

    Ogre::TextureUnitState* unit = dstPass->createTextureUnitState();
    unit->setTexture( texture );
    unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
    unit->setTextureFiltering( Ogre::TFO_BILINEAR );
    m_samplerIndex = (Int32) dstPass->getNumTextureUnitStates() - 1;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CCloudShadowSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet || m_samplerIndex < 0 )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == vsProgram || GUCEF_NULL == psProgram )
        return false;
    Function* psMain = psProgram->getEntryPointFunction();

    if ( !ResolveConstants( *psProgram, m_constants ) )
        return false;
    UniformParameterPtr sampler = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, GetSamplerName(), m_samplerIndex );
    ParameterPtr worldPosition = ResolveWorldPosition( *vsProgram, *psProgram );
    if ( !sampler || !worldPosition )
        return false;

    // the shadow factor array of one light (the sun); the shadow mapping state finds it and declares its size, else 1 here
    ParameterPtr shadowFactor = psMain->getLocalParameter( "lShadowFactor" );
    if ( !shadowFactor )
    {
        shadowFactor = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "lShadowFactor", 1 );
        if ( !m_hasShadowMapping && Ogre::String::npos == psProgram->getPreprocessorDefines().find( "SHADOWLIGHT_COUNT" ) )
            psProgram->addPreprocessorDefines( "SHADOWLIGHT_COUNT=1" );
        psMain->getStage( FFP_PS_COLOUR_BEGIN - 1 ).assign( { In( 1 ), Out( shadowFactor ), At( 0 ) } );
    }
    ApplyToShadowFactor( *psProgram, sampler, m_constants, worldPosition, shadowFactor );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CCloudShadowSubRenderState::updateGpuProgramsParams( Ogre::Renderable* /*rend*/                  ,
                                                     const Ogre::Pass* /*pass*/                   ,
                                                     const Ogre::AutoParamDataSource* /*source*/  ,
                                                     const Ogre::LightList* /*lightList*/         )
{GUCEF_TRACE;

    WriteConstants( m_constants );
}

/*-------------------------------------------------------------------------*/

Int32
CCloudShadowSubRenderState::GetSamplerIndex( void ) const
{GUCEF_TRACE;

    return m_samplerIndex;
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
