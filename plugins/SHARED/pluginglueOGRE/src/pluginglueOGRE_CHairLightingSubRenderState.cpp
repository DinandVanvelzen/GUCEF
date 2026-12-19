/*
 *  pluginglueOGRE: The hair lighting sub render state: the shading of hair strands as a run time shader system sub render state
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
#include "OgreStringConverter.h"
#include "OgreShaderProgram.h"
#include "OgreShaderProgramSet.h"
#include "OgreShaderFunction.h"
#include "OgreShaderFunctionAtom.h"
#include "OgreShaderFFPRenderState.h"
#include "OgreShaderRenderState.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H
#include "pluginglueOGRE_CHairRibbonSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRRIBBONSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#include "pluginglueOGRE_CTransformSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CHairLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHAIRLIGHTINGSUBRENDERSTATE_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ModelNames[] = { "marschner", "kajiyaKay" };

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHairLightingSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "GucefHairLighting";
    return name;
}

/*-------------------------------------------------------------------------*/

const char*
CHairLightingSubRenderState::GetModelName( EHairModel model )
{GUCEF_TRACE;

    return ModelNames[ HAIR_MODEL_KAJIYA_KAY == model ? 1 : 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CHairLightingSubRenderState::ParseModel( const Ogre::String& name, EHairModel& model )
{GUCEF_TRACE;

    if ( name == ModelNames[ 0 ] )
        model = HAIR_MODEL_MARSCHNER;
    else
    if ( name == ModelNames[ 1 ] )
        model = HAIR_MODEL_KAJIYA_KAY;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CHairLightingSubRenderState::CHairLightingSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_model( HAIR_MODEL_MARSCHNER )
    , m_roughness( 0.3f )
    , m_specular( 0.5f )
    , m_scatter( 1.0f )
    , m_backlit( 0.0f )
    , m_shift( 0.035f )
    , m_lightCount( 0 )
    , m_isUsingAreaLights( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHairLightingSubRenderState::~CHairLightingSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHairLightingSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CHairLightingSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    return Ogre::RTShader::FFP_LIGHTING;
}

/*-------------------------------------------------------------------------*/

void
CHairLightingSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CHairLightingSubRenderState& other = static_cast< const CHairLightingSubRenderState& >( rhs );
    m_model = other.m_model;
    m_roughness = other.m_roughness;
    m_specular = other.m_specular;
    m_scatter = other.m_scatter;
    m_backlit = other.m_backlit;
    m_shift = other.m_shift;
}

/*-------------------------------------------------------------------------*/

bool
CHairLightingSubRenderState::setParameter( const Ogre::String& name, const Ogre::String& value )
{GUCEF_TRACE;

    if ( "model" == name )
        return ParseModel( value, m_model );
    Ogre::Real number = 0.0f;
    if ( !Ogre::StringConverter::parse( value, number ) )
        return false;
    if ( "roughness" == name )
        return SetRoughness( (Float32) number );
    if ( "specular" == name )
        return SetSpecular( (Float32) number );
    if ( "scatter" == name )
        return SetScatter( (Float32) number );
    if ( "backlit" == name )
        return SetBacklit( (Float32) number );
    if ( "shift" == name )
        return SetShift( (Float32) number );
    return false;
}

/*-------------------------------------------------------------------------*/

CHairLightingSubRenderState::EHairModel
CHairLightingSubRenderState::GetModel( void ) const
{GUCEF_TRACE;

    return m_model;
}

/*-------------------------------------------------------------------------*/

Float32
CHairLightingSubRenderState::GetRoughness( void ) const
{GUCEF_TRACE;

    return m_roughness;
}

/*-------------------------------------------------------------------------*/

Float32
CHairLightingSubRenderState::GetSpecular( void ) const
{GUCEF_TRACE;

    return m_specular;
}

/*-------------------------------------------------------------------------*/

Float32
CHairLightingSubRenderState::GetScatter( void ) const
{GUCEF_TRACE;

    return m_scatter;
}

/*-------------------------------------------------------------------------*/

Float32
CHairLightingSubRenderState::GetBacklit( void ) const
{GUCEF_TRACE;

    return m_backlit;
}

/*-------------------------------------------------------------------------*/

Float32
CHairLightingSubRenderState::GetShift( void ) const
{GUCEF_TRACE;

    return m_shift;
}

/*-------------------------------------------------------------------------*/

void
CHairLightingSubRenderState::SetModel( EHairModel model )
{GUCEF_TRACE;

    m_model = model;
}

/*-------------------------------------------------------------------------*/

bool
CHairLightingSubRenderState::SetRoughness( Float32 roughness )
{GUCEF_TRACE;

    if ( !( roughness >= 0.001f && roughness <= 1.0f ) )
        return false;
    m_roughness = roughness;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairLightingSubRenderState::SetSpecular( Float32 specular )
{GUCEF_TRACE;

    if ( !( specular >= 0.0f ) )
        return false;
    m_specular = specular;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairLightingSubRenderState::SetScatter( Float32 scatter )
{GUCEF_TRACE;

    if ( !( scatter >= 0.0f ) )
        return false;
    m_scatter = scatter;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairLightingSubRenderState::SetBacklit( Float32 backlit )
{GUCEF_TRACE;

    if ( !( backlit >= 0.0f ) )
        return false;
    m_backlit = backlit;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairLightingSubRenderState::SetShift( Float32 shift )
{GUCEF_TRACE;

    if ( !( shift >= -0.5f && shift <= 0.5f ) )
        return false;
    m_shift = shift;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairLightingSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* /*dstPass*/ )
{GUCEF_TRACE;

    m_lightCount = 0;
    m_isUsingAreaLights = false;
    if ( GUCEF_NULL == renderState || GUCEF_NULL == srcPass )
        return false;
    if ( !srcPass->getLightingEnabled() )
        return false;

    // the lights as CookTorrance takes them
    const Ogre::int32 lightCount = renderState->getLightCount();
    m_lightCount = lightCount > 0 ? (UInt32) lightCount : 0;
    if ( srcPass->getIteratePerLight() )
        m_lightCount = (UInt32) srcPass->getLightCountPerIteration();
    if ( 0 == srcPass->getMaxSimultaneousLights() )
        m_lightCount = 0;
    m_isUsingAreaLights = m_lightCount > 0 && renderState->haveAreaLights();
    srcPass->setShadingMode( Ogre::SO_PHONG );
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::ParameterPtr
CHairLightingSubRenderState::AddPointColour( Ogre::RTShader::ProgramSet& programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    Function* vsMain = programSet.getCpuProgram( Ogre::GPT_VERTEX_PROGRAM )->getMain();
    Function* psMain = programSet.getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM )->getMain();
    ParameterPtr colour = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + (int) CHairRibbonSubRenderState::TEXCOORD_COLOUR, Ogre::GCT_FLOAT4 );
    ParameterPtr vsOutColour = vsMain->resolveOutputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + (int) CHairRibbonSubRenderState::TEXCOORD_COLOUR, Ogre::GCT_FLOAT4 );
    if ( !colour || !vsOutColour )
        return ParameterPtr();
    vsMain->getStage( FFP_VS_LIGHTING ).assign( In( colour ), Out( vsOutColour ) );
    return psMain->resolveInputParameter( vsOutColour );
}

/*-------------------------------------------------------------------------*/

bool
CHairLightingSubRenderState::AddLights( Ogre::RTShader::ProgramSet& programSet, UInt32 lightCount, bool isUsingAreaLights, EHairModel model,
                                        const Ogre::RTShader::ParameterPtr& viewTangent, const Ogre::RTShader::ParameterPtr& viewPos,
                                        const Ogre::RTShader::ParameterPtr& baseColour, const Ogre::RTShader::Operand& params0, const Ogre::RTShader::Operand& params1,
                                        const Ogre::RTShader::Operand& occlusion, const Ogre::RTShader::ParameterPtr& outDiffuse )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    Program* psProgram = programSet.getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    Function* psMain = psProgram->getMain();
    UniformParameterPtr sceneColour = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_DERIVED_SCENE_COLOUR );
    if ( !viewTangent || !viewPos || !baseColour || !outDiffuse || !sceneColour )
        return false;
    psProgram->addDependency( "GucefHairLighting" );
    psProgram->addPreprocessorDefines( "USE_LINEAR_COLOURS,LIGHT_COUNT=" + Ogre::StringConverter::toString( lightCount ) );
    if ( isUsingAreaLights )
        psProgram->addPreprocessorDefines( "GUCEF_HAIR_AREA_LIGHTS" );
    FunctionStageRef end = psMain->getStage( FFP_PS_PBR_LIGHTING_END );

    if ( lightCount > 0 )
    {
        const size_t count = (size_t) lightCount;
        // Ogre::RTShader::Function::callFunction takes a const std::vector< Operand >&
        std::vector< Operand > params;
        ParameterPtr shadowFactor = psMain->getLocalParameter( "lShadowFactor" );
        if ( shadowFactor )
            params.push_back( In( shadowFactor ) );
        params.push_back( In( viewTangent ) );
        params.push_back( In( viewPos ) );
        params.push_back( In( psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_LIGHT_POSITION_VIEW_SPACE_ARRAY, count ) ) );
        params.push_back( In( psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_LIGHT_DIFFUSE_COLOUR_POWER_SCALED_ARRAY, count ) ) );
        params.push_back( In( psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_LIGHT_ATTENUATION_ARRAY, count ) ) );
        params.push_back( In( psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_LIGHT_DIRECTION_VIEW_SPACE_ARRAY, count ) ) );
        params.push_back( In( psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_SPOTLIGHT_PARAMS_ARRAY, count ) ) );
        params.push_back( In( (Ogre::Real) model ) );
        params.push_back( In( baseColour ) );
        params.push_back( params0 );
        params.push_back( params1 );
        params.push_back( In( psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_CUSTOM, (size_t) CHairRibbonSubRenderState::GetShadowDensityCustomIndex() ) ) );
        params.push_back( InOut( outDiffuse ).xyz() );
        end.callFunction( "GUCEF_HAIR_Lights", params );
    }
    // Ogre::RTShader::Function::callFunction takes a const std::vector< Operand >&
    std::vector< Operand > ambient;
    ambient.push_back( In( sceneColour ) );
    ambient.push_back( In( baseColour ) );
    ambient.push_back( occlusion );
    ambient.push_back( InOut( outDiffuse ).xyz() );
    end.callFunction( "GUCEF_HAIR_Ambient", ambient );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairLightingSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    Function* vsMain = vsProgram->getMain();
    Function* psMain = psProgram->getMain();

    vsProgram->addPreprocessorDefines( "USE_LINEAR_COLOURS" );
    vsProgram->addDependency( "FFPLib_Transform" );
    psProgram->addDependency( "FFPLib_Transform" );
    psProgram->setUseLinearColours( true );

    // the vertex: the position in the view, the tangent of the strand in the view and the colour of the point
    FunctionStageRef vstage = vsMain->getStage( FFP_VS_LIGHTING );
    ParameterPtr position = vsMain->getLocalParameter( Parameter::SPC_POSITION_OBJECT_SPACE );
    if ( !position )
        position = vsMain->resolveInputParameter( Parameter::SPC_POSITION_OBJECT_SPACE );
    ParameterPtr tangent = vsMain->resolveInputParameter( Parameter::SPC_NORMAL_OBJECT_SPACE );
    UniformParameterPtr worldView = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_WORLDVIEW_MATRIX );
    UniformParameterPtr normalMatrix = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_NORMAL_MATRIX );
    ParameterPtr vsOutViewPos = vsMain->resolveOutputParameter( Parameter::SPC_POSITION_VIEW_SPACE );
    ParameterPtr vsOutTangent = vsMain->resolveOutputParameter( Parameter::SPC_NORMAL_VIEW_SPACE );
    if ( !position || !tangent || !worldView || !normalMatrix || !vsOutViewPos || !vsOutTangent )
        return false;
    vstage.callFunction( "FFP_Transform", In( worldView ), In( position ), Out( vsOutViewPos ) );
    vstage.callBuiltin( "mul", In( normalMatrix ), In( tangent ), Out( vsOutTangent ) );
    ParameterPtr pointColour = AddPointColour( *programSet );

    ParameterPtr viewPos = psMain->resolveInputParameter( vsOutViewPos );
    ParameterPtr viewTangent = psMain->resolveInputParameter( vsOutTangent );
    ParameterPtr outDiffuse = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    UniformParameterPtr diffuse = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_SURFACE_DIFFUSE_COLOUR );
    ParameterPtr baseColour = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefHairBaseColour" );
    if ( !viewPos || !viewTangent || !pointColour || !outDiffuse || !diffuse || !baseColour )
        return false;

    // the base colour: the diffuse colour of the pass times the colour of the stages before, times the colour of the point
    FunctionStageRef begin = psMain->getStage( FFP_PS_PBR_LIGHTING_BEGIN );
    begin.mul( In( diffuse ).xyz(), In( outDiffuse ).xyz(), Out( baseColour ) );
    begin.mul( In( baseColour ), In( pointColour ).xyz(), Out( baseColour ) );
    begin.mul( In( diffuse ).w(), In( outDiffuse ).w(), Out( outDiffuse ).w() );
    begin.assign( In( Ogre::Vector3( 0.0f ) ), Out( outDiffuse ).xyz() );

    return AddLights( *programSet, m_lightCount, m_isUsingAreaLights, m_model, viewTangent, viewPos, baseColour,
                      In( Ogre::Vector4( m_roughness, m_specular, m_scatter, m_backlit ) ), In( Ogre::Vector4( m_shift, 0.0f, 0.0f, 0.0f ) ),
                      In( 1.0f ), outDiffuse );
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
