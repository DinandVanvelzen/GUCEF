/*
 *  pluginglueOGRE: physically based lighting of a surface as a run time shader system sub render state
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
#include "OgreMaterial.h"
#include "OgreLight.h"
#include "OgreTextureUnitState.h"
#include "OgreTextureManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreAutoParamDataSource.h"
#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgrePixelFormat.h"
#include "OgreSceneManager.h"
#include "OgreShaderGenerator.h"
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#include "pluginglueOGRE_CTransformSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#include "pluginglueOGRE_CMaterialGraphSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H
#include "pluginglueOGRE_CSubsurfaceSchemeSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACESCHEMESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H
#include "pluginglueOGRE_CSubsurfaceCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H
#include "pluginglueOGRE_CLightProfileBinder.h"
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACEPROFILELIBRARY_H
#include "pluginglueOGRE_CSubsurfaceProfileLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACEPROFILELIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACEPROFILELIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CLtcTextures.h"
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

typedef CMaterialGraphCompiler TCompiler;

/** The names of EShadingModel, in its order */
const char* const ShadingModelNames[] = { "defaultLit", "unlit", "subsurface", "twoSidedFoliage", "cloth", "clearCoat", "subsurfaceProfile", "hair" };
const UInt32 ShadingModelCount = (UInt32) ( sizeof( ShadingModelNames ) / sizeof( ShadingModelNames[ 0 ] ) );

/** The shading models of the material graph format that the state does not have, and why */
const char* const UnavailableModels[][ 2 ] =
{
    { "preintegratedSkin", "it needs the preintegrated skin lookup table of Unreal Engine, which is not available" },
    { "thinTranslucent", "it needs the transmittance blend of a translucent pass, which does not exist" },
    { "singleLayerWater", "it needs the scene colour and depth behind the water, which the lighting state does not have" },
    { "eye", "the eye model of Unreal Engine (iris normal, iris mask, caustics) has no implementation" },
    { "perPixel", "it needs the model switch on the output shadingModelId, which does not exist" }
};

/** The surface local of the graph state in the pixel program, of the width of the output */
Ogre::RTShader::ParameterPtr
SurfaceLocal( Ogre::RTShader::Function& psMain, TCompiler::EPixelOutput output )
{GUCEF_TRACE;

    return psMain.resolveLocalParameter( 3 == TCompiler::GetPixelOutputWidth( output ) ? Ogre::GCT_FLOAT3 : Ogre::GCT_FLOAT1,
                                         CMaterialGraphSubRenderState::GetSurfaceName( output ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CPbrLightingSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "GucefPbrLighting";
    return name;
}

/*-------------------------------------------------------------------------*/

const char*
CPbrLightingSubRenderState::GetShadingModelName( EShadingModel model )
{GUCEF_TRACE;

    return (UInt32) model < ShadingModelCount ? ShadingModelNames[ model ] : "";
}

/*-------------------------------------------------------------------------*/

const char*
CPbrLightingSubRenderState::GetReflectNormalName( void )
{GUCEF_TRACE;

    return "gucefPbrReflectNormal";
}

/*-------------------------------------------------------------------------*/

const char*
CPbrLightingSubRenderState::GetCoatName( void )
{GUCEF_TRACE;

    return "gucefPbrCoat";
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::ParseShadingModel( const Ogre::String& name, EShadingModel& model )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<ShadingModelCount; ++i )
    {
        if ( name == ShadingModelNames[ i ] )
        {
            model = (EShadingModel) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::IsUnavailableShadingModel( const Ogre::String& name, Ogre::String& reason )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) ( sizeof( UnavailableModels ) / sizeof( UnavailableModels[ 0 ] ) ); ++i )
    {
        if ( name == UnavailableModels[ i ][ 0 ] )
        {
            reason = UnavailableModels[ i ][ 1 ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::IsHair( const Ogre::RTShader::RenderState& renderState )
{GUCEF_TRACE;

    const Ogre::RTShader::SubRenderState* state = renderState.getSubRenderState( GetTypeName() );
    return GUCEF_NULL != state && SHADING_MODEL_HAIR == static_cast< const CPbrLightingSubRenderState* >( state )->GetShadingModel();
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::IsLitModel( EShadingModel model )
{GUCEF_TRACE;

    return SHADING_MODEL_UNLIT != model;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::IsUnlit( const Ogre::RTShader::RenderState& renderState )
{GUCEF_TRACE;

    const Ogre::RTShader::SubRenderState* state = renderState.getSubRenderState( GetTypeName() );
    return GUCEF_NULL != state && SHADING_MODEL_UNLIT == static_cast< const CPbrLightingSubRenderState* >( state )->GetShadingModel();
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::IsSplitSubsurface( const Ogre::RTShader::RenderState& renderState )
{GUCEF_TRACE;

    const Ogre::RTShader::SubRenderState* state = renderState.getSubRenderState( GetTypeName() );
    if ( GUCEF_NULL == state )
        return false;
    const CPbrLightingSubRenderState* lighting = static_cast< const CPbrLightingSubRenderState* >( state );
    return SHADING_MODEL_SUBSURFACE_PROFILE == lighting->GetShadingModel() && lighting->IsSplitOutput();
}

/*-------------------------------------------------------------------------*/

Ogre::RTShader::ParameterPtr
CPbrLightingSubRenderState::GetSplitSpecularOutput( Ogre::RTShader::Function& psMain )
{GUCEF_TRACE;

    return psMain.getOutputParameter( Ogre::RTShader::Parameter::SPC_COLOR_SPECULAR );
}

/*-------------------------------------------------------------------------*/

CPbrLightingSubRenderState::CPbrLightingSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_shadingModel( SHADING_MODEL_DEFAULT_LIT )
    , m_normalScale( 1.0f )
    , m_profileName()
    , m_splitOutput( false )
    , m_isSplit( false )
    , m_isSubsurfaceScheme( false )
    , m_isBlended( false )
    , m_profileSlot( 0 )
    , m_sss0( 0.0f, 0.0f, 0.0f, 0.0f )
    , m_sss1( 0.0f, 0.0f, 0.0f, 0.0f )
    , m_sss2( 0.0f, 0.0f, 0.0f, 0.0f )
    , m_specularOut()
    , m_renderState( GUCEF_NULL )
    , m_materialName()
    , m_lightCount( 0 )
    , m_isSurfaceFromGraph( false )
    , m_isUsingLightProfiles( false )
    , m_isAnisotropic( false )
    , m_profileSamplerIndex( -1 )
    , m_isUsingAreaLights( false )
    , m_isSkippingAreaLights( false )
    , m_ltcSamplerIndex( -1 )
    , m_profiles()
    , m_isUsingShadowThickness( false )
    , m_isWarpedShadowReported( false )
    , m_shadowTextureCount( 0 )
    , m_shadowDepthTerms()
    , m_shadowThickness()
    , m_hairModel( CHairLightingSubRenderState::HAIR_MODEL_MARSCHNER )
    , m_hairShift( 0.035f )
    , m_isHairUsingAreaLights( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPbrLightingSubRenderState::~CPbrLightingSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CPbrLightingSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CPbrLightingSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    return Ogre::RTShader::FFP_LIGHTING;
}

/*-------------------------------------------------------------------------*/

void
CPbrLightingSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CPbrLightingSubRenderState& other = static_cast< const CPbrLightingSubRenderState& >( rhs );
    m_shadingModel = other.m_shadingModel;
    m_normalScale = other.m_normalScale;
    m_profileName = other.m_profileName;
    m_splitOutput = other.m_splitOutput;
    m_hairModel = other.m_hairModel;
    m_hairShift = other.m_hairShift;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::setParameter( const Ogre::String& name, const Ogre::String& value )
{GUCEF_TRACE;

    if ( "model" == name )
        return ParseShadingModel( value, m_shadingModel );
    if ( "normal_scale" == name )
    {
        Ogre::Real scale = 1.0f;
        if ( !Ogre::StringConverter::parse( value, scale ) )
            return false;
        m_normalScale = (Float32) scale;
        return true;
    }
    if ( "profile" == name )
    {
        m_profileName = value;
        return true;
    }
    if ( "split" == name )
    {
        if ( "on" != value && "off" != value )
            return false;
        m_splitOutput = "on" == value;
        return true;
    }
    if ( "hair_model" == name )
        return CHairLightingSubRenderState::ParseModel( value, m_hairModel );
    if ( "hair_shift" == name )
    {
        Ogre::Real shift = 0.0f;
        return Ogre::StringConverter::parse( value, shift ) && SetHairShift( (Float32) shift );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CPbrLightingSubRenderState::SetShadingModel( EShadingModel model )
{GUCEF_TRACE;

    m_shadingModel = model;
}

/*-------------------------------------------------------------------------*/

CPbrLightingSubRenderState::EShadingModel
CPbrLightingSubRenderState::GetShadingModel( void ) const
{GUCEF_TRACE;

    return m_shadingModel;
}

/*-------------------------------------------------------------------------*/

void
CPbrLightingSubRenderState::SetNormalScale( Float32 scale )
{GUCEF_TRACE;

    m_normalScale = scale;
}

/*-------------------------------------------------------------------------*/

Float32
CPbrLightingSubRenderState::GetNormalScale( void ) const
{GUCEF_TRACE;

    return m_normalScale;
}

/*-------------------------------------------------------------------------*/

void
CPbrLightingSubRenderState::SetProfile( const Ogre::String& resourceName )
{GUCEF_TRACE;

    m_profileName = resourceName;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CPbrLightingSubRenderState::GetProfile( void ) const
{GUCEF_TRACE;

    return m_profileName;
}

/*-------------------------------------------------------------------------*/

void
CPbrLightingSubRenderState::SetSplitOutput( bool split )
{GUCEF_TRACE;

    m_splitOutput = split;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::IsSplitOutput( void ) const
{GUCEF_TRACE;

    return m_splitOutput;
}

/*-------------------------------------------------------------------------*/

void
CPbrLightingSubRenderState::SetHairModel( CHairLightingSubRenderState::EHairModel model )
{GUCEF_TRACE;

    m_hairModel = model;
}

/*-------------------------------------------------------------------------*/

CHairLightingSubRenderState::EHairModel
CPbrLightingSubRenderState::GetHairModel( void ) const
{GUCEF_TRACE;

    return m_hairModel;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::SetHairShift( Float32 shift )
{GUCEF_TRACE;

    if ( !( shift >= -0.5f && shift <= 0.5f ) )
        return false;
    m_hairShift = shift;
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CPbrLightingSubRenderState::GetHairShift( void ) const
{GUCEF_TRACE;

    return m_hairShift;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::IsAnisotropic( void ) const
{GUCEF_TRACE;

    return m_isAnisotropic;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::IsWritingSplitOutput( void ) const
{GUCEF_TRACE;

    return m_isSplit;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::IsSurfaceFromGraph( void ) const
{GUCEF_TRACE;

    return m_isSurfaceFromGraph;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::MakeShadowDepthTerms( const Ogre::Matrix4& textureViewProjection, Ogre::Vector4& terms )
{GUCEF_TRACE;

    // the third row of the matrix is P22 x ( the third row of the view ) + P23 x ( 0, 0, 0, 1 ), the fourth row minus the third row of the view
    // of a perspective projection and ( 0, 0, 0, 1 ) of an orthographic one
    const Ogre::Vector3 depthRow( textureViewProjection[ 2 ][ 0 ], textureViewProjection[ 2 ][ 1 ], textureViewProjection[ 2 ][ 2 ] );
    const Ogre::Vector3 wRow( textureViewProjection[ 3 ][ 0 ], textureViewProjection[ 3 ][ 1 ], textureViewProjection[ 3 ][ 2 ] );
    const Ogre::Real wLength = wRow.squaredLength();
    if ( wLength < 1.0e-12f )
    {
        // orthographic: the w of the position is 1
        if ( ::fabs( textureViewProjection[ 3 ][ 3 ] - 1.0f ) > 1.0e-4f || depthRow.squaredLength() < 1.0e-12f )
        {
            terms = Ogre::Vector4( 2.0f, 0.0f, 0.0f, 0.0f );
            return false;
        }
        terms = Ogre::Vector4( 0.0f, depthRow.length(), 0.0f, 0.0f );
        return true;
    }
    // perspective: the depth row has the direction of the w row
    if ( depthRow.crossProduct( wRow ).length() > 1.0e-4f * depthRow.length() * wRow.length() )
    {
        terms = Ogre::Vector4( 2.0f, 0.0f, 0.0f, 0.0f );
        return false;
    }
    const Ogre::Real p22 = -depthRow.dotProduct( wRow ) / wLength;
    const Ogre::Real p23 = textureViewProjection[ 2 ][ 3 ] + p22 * textureViewProjection[ 3 ][ 3 ];
    terms = Ogre::Vector4( 1.0f, p22, p23, 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::IsUsingShadowThickness( void ) const
{GUCEF_TRACE;

    return m_isUsingShadowThickness;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::FindShadowTextures( Ogre::RTShader::Program& psProgram, Ogre::RTShader::Function& psMain, TUniformParameterVector& samplers,
                                                TParameterVector& positions, CORE::CString& reason )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    samplers.clear();
    positions.clear();
    if ( !psMain.getLocalParameter( "lShadowFactor" ) )
    {
        reason = "the pass has no shadow mapping sub render state (script shadow_mapping, in a scene that has shadow textures when the programs are made)";
        return false;
    }
    const Ogre::SceneManager* sceneManager = ShaderGenerator::getSingleton().getActiveSceneManager();
    if ( GUCEF_NULL != sceneManager && !sceneManager->getShadowTextureConfigList().empty() &&
         Ogre::PCT_BYTE == Ogre::PixelUtil::getComponentType( sceneManager->getShadowTextureConfigList()[ 0 ].format ) )
    {
        reason = "the shadow textures of the scene are colour textures of 8 bits per channel, they hold the shadow factor and no depth";
        return false;
    }
    const Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
    if ( GUCEF_NULL != renderSystem && renderSystem->isReverseDepthBufferEnabled() )
    {
        reason = "the render system has a reversed depth buffer, which the thickness from the shadow maps does not support";
        return false;
    }
    const UniformParameterList& parameters = psProgram.getParameters();
    for ( UniformParameterList::const_iterator i = parameters.begin(); i != parameters.end(); ++i )
    {
        if ( 0 == (*i)->getName().compare( 0, 10, "shadow_map" ) )
            samplers.push_back( *i );
    }
    for ( size_t i=0; i<samplers.size(); ++i )
    {
        ParameterPtr position = psMain.getInputParameter( (Parameter::Content) ( Parameter::SPC_POSITION_LIGHT_SPACE0 + (int) i ) );
        if ( !position )
        {
            reason = "the position of a pixel in the space of a shadow camera is not an input of the pixel program";
            return false;
        }
        positions.push_back( position );
    }
    if ( samplers.empty() )
    {
        reason = "the shadow mapping sub render state has no shadow map in the pixel program";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::CanReadShadowThickness( Ogre::RTShader::Program& psProgram, Ogre::RTShader::Function& psMain, CORE::CString& reason ) const
{GUCEF_TRACE;

    TUniformParameterVector samplers;
    TParameterVector positions;
    return FindShadowTextures( psProgram, psMain, samplers, positions, reason );
}

/*-------------------------------------------------------------------------*/

void
CPbrLightingSubRenderState::AddShadowThickness( Ogre::RTShader::ProgramSet& programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    Program* psProgram = programSet.getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    Function* psMain = psProgram->getEntryPointFunction();
    TUniformParameterVector samplers;
    TParameterVector positions;
    CORE::CString reason;
    ParameterPtr shadowFactor = psMain->getLocalParameter( "lShadowFactor" );
    if ( !shadowFactor || !FindShadowTextures( *psProgram, *psMain, samplers, positions, reason ) )
        return;

    // the inverse size of the texture of each shadow map: the parameters of the shadow mapping state
    GUCEF::vector< UniformParameterPtr > inverseSizes;
    const UniformParameterList& parameters = psProgram->getParameters();
    for ( size_t s=0; s<samplers.size(); ++s )
    {
        UniformParameterPtr inverseSize;
        for ( UniformParameterList::const_iterator i = parameters.begin(); i != parameters.end() && !inverseSize; ++i )
        {
            if ( (*i)->isAutoConstantParameter() && Ogre::GpuProgramParameters::ACT_INVERSE_TEXTURE_SIZE == (*i)->getAutoConstantType() &&
                 (*i)->getAutoConstantIntData() == (Ogre::uint32) samplers[ s ]->getIndex() )
                inverseSize = *i;
        }
        if ( !inverseSize )
            inverseSize = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_INVERSE_TEXTURE_SIZE, (Ogre::uint32) samplers[ s ]->getIndex() );
        inverseSizes.push_back( inverseSize );
    }

    const size_t lights = std::max< size_t >( 1, shadowFactor->getSize() );
    m_shadowTextureCount = (UInt32) samplers.size();
    m_shadowDepthTerms = psProgram->resolveParameter( Ogre::GCT_FLOAT4, -1, (Ogre::uint16) Ogre::GPV_PER_OBJECT, "gucefShadowDepthTerms", samplers.size() );
    m_shadowThickness = psMain->resolveLocalParameter( Ogre::GCT_FLOAT2, "gucefShadowThickness", lights );
    FunctionStageRef stage = psMain->getStage( FFP_PS_PBR_LIGHTING_END );

    if ( samplers.size() < 2 || lights > 1 )
    {
        // a shadow map for each light, the order of the lights
        for ( size_t i=0; i<lights && i<samplers.size(); ++i )
        {
            // Ogre::RTShader::Function::callFunction takes a const std::vector< Operand >&
            std::vector< Operand > params;
            params.push_back( In( samplers[ i ] ) );
            params.push_back( In( inverseSizes[ i ] ).xy() );
            params.push_back( In( positions[ i ] ) );
            params.push_back( In( m_shadowDepthTerms ) );
            params.push_back( At( (int) i ) );
            if ( Ogre::GCT_SAMPLER2DARRAY == samplers[ i ]->getType() || Ogre::GCT_SAMPLER2DARRAYSHADOW == samplers[ i ]->getType() )
                params.push_back( In( (Ogre::Real) i ) );
            params.push_back( Out( m_shadowThickness ) );
            params.push_back( At( (int) i ) );
            stage.callFunction( "GUCEF_PBR_ShadowThickness", params );
        }
        return;
    }

    // the shadow maps of the splits of one light: the one that the depth of the pixel selects
    ParameterPtr depth = psMain->getLocalParameter( "fdepth" );
    UniformParameterPtr splitPoints;
    for ( UniformParameterList::const_iterator i = parameters.begin(); i != parameters.end(); ++i )
    {
        if ( 0 == (*i)->getName().compare( 0, 17, "pssm_split_points" ) )
            splitPoints = *i;
    }
    if ( !depth || !splitPoints )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderState: the material " << m_materialName << ": the shadow mapping state has no split points or depth parameter, the transmission has no thickness" );
        return;
    }
    // Ogre::RTShader::Function::callFunction takes a const std::vector< Operand >&
    std::vector< Operand > params;
    params.push_back( In( depth ) );
    params.push_back( In( splitPoints ) );
    for ( size_t i=0; i<samplers.size(); ++i )
    {
        params.push_back( In( positions[ i ] ) );
        params.push_back( In( samplers[ i ] ) );
        params.push_back( In( inverseSizes[ i ] ).xy() );
        params.push_back( In( m_shadowDepthTerms ) );
        params.push_back( At( (int) i ) );
    }
    params.push_back( Out( m_shadowThickness ) );
    params.push_back( At( 0 ) );
    stage.callFunction( "GUCEF_PBR_ShadowThickness_PSSM3", params );
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::IsUsingLightProfiles( void ) const
{GUCEF_TRACE;

    return m_isUsingLightProfiles;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    m_renderState = renderState;
    m_materialName.Clear();
    if ( GUCEF_NULL != srcPass && GUCEF_NULL != srcPass->getParent() && GUCEF_NULL != srcPass->getParent()->getParent() )
        m_materialName = srcPass->getParent()->getParent()->getName();
    m_isSubsurfaceScheme = GUCEF_NULL != dstPass && GUCEF_NULL != dstPass->getParent() &&
                           CSubsurfaceSchemeSubRenderState::IsSubsurfaceScheme( dstPass->getParent()->getSchemeName() );
    m_isBlended = GUCEF_NULL != srcPass && ( Ogre::SBF_ONE != srcPass->getSourceBlendFactor() || Ogre::SBF_ZERO != srcPass->getDestBlendFactor() );
    // the programs of the material are made again: what the pass refused of it is noted again by the states that make them
    if ( m_isSubsurfaceScheme )
        CSubsurfaceCompositor::ClearRefusedMaterial( m_materialName );
    m_lightCount = 0;
    m_isUsingLightProfiles = false;
    m_profileSamplerIndex = -1;
    m_isUsingAreaLights = false;
    m_isSkippingAreaLights = false;
    m_ltcSamplerIndex = -1;
    m_isHairUsingAreaLights = false;
    m_profiles.reset();
    if ( GUCEF_NULL == renderState || GUCEF_NULL == srcPass )
        return false;
    if ( SHADING_MODEL_UNLIT == m_shadingModel )
        return true;

    // the lights as CookTorrance takes them
    if ( !srcPass->getLightingEnabled() )
        return false;
    const Ogre::int32 lightCount = renderState->getLightCount();
    m_lightCount = lightCount > 0 ? (UInt32) lightCount : 0;
    if ( srcPass->getIteratePerLight() )
        m_lightCount = (UInt32) srcPass->getLightCountPerIteration();
    if ( 0 == srcPass->getMaxSimultaneousLights() )
        m_lightCount = 0;
    srcPass->setShadingMode( Ogre::SO_PHONG );

    // the hair integrates the rect lights in its own library: no tables, no light profiles
    if ( SHADING_MODEL_HAIR == m_shadingModel )
    {
        m_isHairUsingAreaLights = m_lightCount > 0 && renderState->haveAreaLights();
        return true;
    }

    // the atlas of the light profiles while the library holds profiles
    CLightProfileLibrary& profiles = COgreGlobal::Instance()->GetLightProfileLibrary();
    if ( m_lightCount > 0 && GUCEF_NULL != dstPass && profiles.HasProfiles() )
    {
        Ogre::TexturePtr atlas = profiles.GetAtlasTexture();
        if ( atlas )
        {
            Ogre::TextureUnitState* unit = dstPass->createTextureUnitState();
            unit->setTexture( atlas );
            unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
            unit->setTextureFiltering( Ogre::TFO_NONE );
            m_profileSamplerIndex = (Int32) dstPass->getNumTextureUnitStates() - 1;
            m_isUsingLightProfiles = true;
        }
    }

    // the tables of the rect area lights: the matrices, the BRDF terms and the clipped sphere, three texture units in a row
    if ( m_lightCount > 0 && GUCEF_NULL != dstPass && renderState->haveAreaLights() && SHADING_MODEL_DEFAULT_LIT != m_shadingModel )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderState: the scene has rect (area) lights: the shading model " << GetShadingModelName( m_shadingModel )
            << " has no linearly transformed cosines area light term (only defaultLit does), so the rect lights do not light it; a rect light is not lit as a point light" );
        m_isSkippingAreaLights = true;
    }
    else
    if ( m_lightCount > 0 && GUCEF_NULL != dstPass && renderState->haveAreaLights() )
    {
        CORE::CString problem;
        if ( CLtcTextures::Ensure( problem ) )
        {
            static const char* const names[ 3 ] = { CLtcTextures::MatrixTextureName, CLtcTextures::BrdfTextureName, CLtcTextures::SphereTextureName };
            for ( UInt32 i=0; i<3; ++i )
            {
                // by texture object: the tables live in the internal resource group, the material in its own
                Ogre::TextureUnitState* unit = dstPass->createTextureUnitState();
                unit->setTexture( Ogre::TextureManager::getSingleton().getByName( names[ i ], Ogre::RGN_INTERNAL ) );
                unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
                unit->setTextureFiltering( Ogre::TFO_BILINEAR );
                unit->setNumMipmaps( 0 );
            }
            m_ltcSamplerIndex = (Int32) dstPass->getNumTextureUnitStates() - 3;
            m_isUsingAreaLights = true;
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderState: the scene has rect (area) lights and their tables are not available, the rect lights do not light the pass: " << problem );
            m_isSkippingAreaLights = true;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPbrLightingSubRenderState::CreateViewPosition( Ogre::RTShader::ProgramSet& programSet, Ogre::RTShader::ParameterPtr& viewPos, Ogre::RTShader::ParameterPtr& viewNormal, bool needsNormal )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    Program* vsProgram = programSet.getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Function* vsMain = vsProgram->getEntryPointFunction();
    Function* psMain = programSet.getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM )->getEntryPointFunction();
    FunctionStageRef vstage = vsMain->getStage( FFP_VS_LIGHTING );
    vsProgram->addDependency( "FFPLib_Transform" );

    ParameterPtr vsOutViewPos = vsMain->resolveOutputParameter( Parameter::SPC_POSITION_VIEW_SPACE );
    ParameterPtr worldPosition = vsMain->getLocalParameter( CTransformSubRenderState::GetWorldPositionName() );
    ParameterPtr normalToWorld = vsMain->getLocalParameter( CTransformSubRenderState::GetNormalToWorldName() );
    ParameterPtr vsOutNormal;
    if ( needsNormal )
        vsOutNormal = vsMain->resolveOutputParameter( Parameter::SPC_NORMAL_VIEW_SPACE );
    if ( worldPosition && normalToWorld )
    {
        // GUCEF_Transform ran a graph: the vertex where it moved it, the normal through its matrices
        UniformParameterPtr view = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_VIEW_MATRIX );
        vstage.callFunction( "FFP_Transform", In( view ), In( worldPosition ), Out( vsOutViewPos ) );
        if ( needsNormal )
        {
            vsProgram->addDependency( "GucefMaterialGraph" );
            ParameterPtr normal = vsMain->resolveInputParameter( Parameter::SPC_NORMAL_OBJECT_SPACE );
            ParameterPtr normalWorld = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefPbrNormalWorld" );
            vstage.callBuiltin( "GUCEF_MG_TransformDirection", In( normalToWorld ), In( normal ), Out( normalWorld ) );
            vstage.callBuiltin( "GUCEF_MG_TransformDirection", In( view ), In( normalWorld ), Out( vsOutNormal ) );
        }
    }
    else
    {
        // as CookTorrance: the world view matrix and the normal matrix of the renderable
        ParameterPtr position = vsMain->getLocalParameter( Parameter::SPC_POSITION_OBJECT_SPACE );
        if ( !position )
            position = vsMain->resolveInputParameter( Parameter::SPC_POSITION_OBJECT_SPACE );
        UniformParameterPtr worldView = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_WORLDVIEW_MATRIX );
        vstage.callFunction( "FFP_Transform", In( worldView ), In( position ), Out( vsOutViewPos ) );
        if ( needsNormal )
        {
            ParameterPtr normal = vsMain->resolveInputParameter( Parameter::SPC_NORMAL_OBJECT_SPACE );
            UniformParameterPtr normalMatrix = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_NORMAL_MATRIX );
            vstage.callBuiltin( "mul", In( normalMatrix ), In( normal ), Out( vsOutNormal ) );
        }
    }
    viewPos = psMain->resolveInputParameter( vsOutViewPos );
    if ( needsNormal )
        viewNormal = psMain->resolveInputParameter( vsOutNormal );
}

/*-------------------------------------------------------------------------*/

void
CPbrLightingSubRenderState::AddLights( Ogre::RTShader::ProgramSet& programSet, const Ogre::RTShader::ParameterPtr& viewNormal, const Ogre::RTShader::ParameterPtr& viewPos,
                                       const Ogre::RTShader::ParameterPtr& pixel, const Ogre::RTShader::ParameterPtr& outDiffuse, bool hasModelTerms )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( 0 == m_lightCount )
        return;
    Program* psProgram = programSet.getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    Function* psMain = psProgram->getEntryPointFunction();
    const size_t count = (size_t) m_lightCount;
    UniformParameterPtr sceneColour = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_DERIVED_SCENE_COLOUR );
    UniformParameterPtr lightPos = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_LIGHT_POSITION_VIEW_SPACE_ARRAY, count );
    UniformParameterPtr lightDiffuse = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_LIGHT_DIFFUSE_COLOUR_POWER_SCALED_ARRAY, count );
    UniformParameterPtr pointParams = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_LIGHT_ATTENUATION_ARRAY, count );
    UniformParameterPtr spotParams = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_SPOTLIGHT_PARAMS_ARRAY, count );
    UniformParameterPtr lightDirView = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_LIGHT_DIRECTION_VIEW_SPACE_ARRAY, count );

    std::vector< Operand > params;
    // the inputs of other states that CookTorrance takes: froxel lights and the shadow factors
    ParameterPtr shadowFactor = psMain->getLocalParameter( "lShadowFactor" );
    if ( shadowFactor )
        params.push_back( In( shadowFactor ) );
    if ( m_isUsingShadowThickness && shadowFactor )
    {
        // the thickness of the object towards each light with a shadow map, before the light loop reads it
        AddShadowThickness( programSet );
        params.push_back( In( m_shadowThickness ) );
        psProgram->addPreprocessorDefines( "GUCEF_PBR_SHADOW_THICKNESS" );
    }
    ParameterPtr lights = psMain->getLocalParameter( "lights" );
    if ( lights )
        params.push_back( In( lights ) );
    params.push_back( In( viewNormal ) );
    params.push_back( In( viewPos ) );
    params.push_back( In( sceneColour ) );
    params.push_back( In( lightPos ) );
    params.push_back( In( lightDiffuse ) );
    params.push_back( In( pointParams ) );
    params.push_back( In( lightDirView ) );
    params.push_back( In( spotParams ) );
    if ( m_isUsingLightProfiles )
    {
        // the atlas, its size and per light (profile parameters, forward axis, horizontal axis) in view space
        UniformParameterPtr atlas = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefLightProfileAtlas", m_profileSamplerIndex );
        UniformParameterPtr atlasSize = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_TEXTURE_SIZE, (Ogre::uint32) m_profileSamplerIndex );
        m_profiles = psProgram->resolveParameter( Ogre::GCT_FLOAT4, -1, (Ogre::uint16) Ogre::GPV_PER_OBJECT, "gucefLightProfiles", 3 * count );
        params.push_back( In( atlas ) );
        params.push_back( In( atlasSize ) );
        params.push_back( In( m_profiles ) );
    }
    if ( m_isSkippingAreaLights )
        psProgram->addPreprocessorDefines( "GUCEF_PBR_SKIP_AREA_LIGHTS" );
    if ( m_isUsingAreaLights )
    {
        // the tables of the linearly transformed cosines of the rect lights
        params.push_back( In( psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefLtcMatrix", m_ltcSamplerIndex ) ) );
        params.push_back( In( psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefLtcBrdf", m_ltcSamplerIndex + 1 ) ) );
        params.push_back( In( psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefLtcSphere", m_ltcSamplerIndex + 2 ) ) );
        psProgram->addPreprocessorDefines( "GUCEF_PBR_AREA_LIGHTS" );
    }
    const bool isGucefLoop = hasModelTerms || m_isUsingLightProfiles || m_isAnisotropic || m_isUsingAreaLights || m_isSkippingAreaLights;
    if ( hasModelTerms )
    {
        // the terms of subsurface, twoSidedFoliage and cloth from the surface of the graph
        params.push_back( In( (Ogre::Real) m_shadingModel ) );
        params.push_back( In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_SUBSURFACE_COLOR ) ) );
        params.push_back( In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_OPACITY ) ) );
        params.push_back( In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_CUSTOM_DATA0 ) ) );
    }
    else
    if ( isGucefLoop )
    {
        // default lit through the loop of GucefPbr: no model terms
        params.push_back( In( (Ogre::Real) SHADING_MODEL_DEFAULT_LIT ) );
        params.push_back( In( Ogre::Vector3( 1.0f ) ) );
        params.push_back( In( 1.0f ) );
        params.push_back( In( 0.0f ) );
    }
    if ( isGucefLoop )
    {
        // the clear coat layer, and the thickness and the subsurface profile (constants of the profile) of the model subsurfaceProfile
        const bool isCoat = SHADING_MODEL_CLEAR_COAT == m_shadingModel;
        params.push_back( isCoat ? In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_CLEAR_COAT ) ) : In( 0.0f ) );
        params.push_back( isCoat ? In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_CLEAR_COAT_ROUGHNESS ) ) : In( 0.0f ) );
        params.push_back( SHADING_MODEL_SUBSURFACE_PROFILE == m_shadingModel ? In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_THICKNESS ) ) : In( 1.0f ) );
        params.push_back( In( m_sss0 ) );
        params.push_back( In( m_sss1 ) );
        params.push_back( In( m_sss2 ) );
    }
    if ( m_isAnisotropic )
    {
        // the anisotropy of the graph and its frame in the view (GucefMaterialGraph)
        params.push_back( In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_ANISOTROPY ) ) );
        params.push_back( In( psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, CMaterialGraphSubRenderState::GetSurfaceTangentName() ) ) );
        params.push_back( In( psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, CMaterialGraphSubRenderState::GetSurfaceBitangentName() ) ) );
        psProgram->addPreprocessorDefines( "GUCEF_PBR_ANISOTROPY" );
    }
    params.push_back( In( pixel ) );
    if ( m_isSplit )
    {
        params.push_back( InOut( m_specularOut ).xyz() );
        psProgram->addPreprocessorDefines( "GUCEF_PBR_SSS_SPLIT" );
    }
    params.push_back( InOut( outDiffuse ).xyz() );
    if ( m_isUsingLightProfiles )
        psProgram->addPreprocessorDefines( "GUCEF_PBR_LIGHT_PROFILES" );
    psMain->getStage( FFP_PS_PBR_LIGHTING_END ).callFunction( isGucefLoop ? "GUCEF_PBR_Lights" : "PBR_Lights", params );
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    m_isSurfaceFromGraph = false;
    m_isAnisotropic = false;
    m_isSplit = false;
    m_isUsingShadowThickness = false;
    m_isWarpedShadowReported = false;
    m_shadowTextureCount = 0;
    m_shadowDepthTerms.reset();
    m_shadowThickness.reset();
    m_specularOut.reset();
    if ( GUCEF_NULL == programSet )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    Function* psMain = psProgram->getEntryPointFunction();

    // the graph state of the pass, when its graph is loaded, gives the surface
    const CMaterialGraphSubRenderState* graphState = GUCEF_NULL;
    if ( GUCEF_NULL != m_renderState )
        graphState = static_cast< const CMaterialGraphSubRenderState* >( m_renderState->getSubRenderState( CMaterialGraphSubRenderState::GetTypeName() ) );
    m_isSurfaceFromGraph = GUCEF_NULL != graphState && graphState->IsGraphLoaded();
    const bool hasModelTerms = SHADING_MODEL_DEFAULT_LIT != m_shadingModel && SHADING_MODEL_UNLIT != m_shadingModel;
    if ( hasModelTerms && !m_isSurfaceFromGraph )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderState: the shading model " << GetShadingModelName( m_shadingModel )
            << " takes its subsurface colour, opacity and cloth amount from a material graph: the pass of the material " << m_materialName << " has no loaded graph" );
        return false;
    }

    // the subsurface profile of the model subsurfaceProfile: the lobes, the reflectance and the transmission as constants of the program
    const bool isProfile = SHADING_MODEL_SUBSURFACE_PROFILE == m_shadingModel;
    if ( !isProfile && ( !m_profileName.empty() || m_splitOutput ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderState: the options profile and split belong to the shading model subsurfaceProfile, not to " << GetShadingModelName( m_shadingModel ) );
        return false;
    }
    if ( isProfile )
    {
        CORE::CString resource = m_profileName.empty() ? graphState->GetGraphObject()->subsurfaceProfile : CORE::CString( m_profileName );
        MATERIAL::CSubsurfaceProfile profile;
        CORE::CString problem;
        CSubsurfaceProfileLibrary& library = COgreGlobal::Instance()->GetSubsurfaceProfileLibrary();
        if ( resource.IsNULLOrEmpty() || !library.Load( resource, problem ) || !library.GetProfile( resource, profile ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderState: the shading model subsurfaceProfile needs a subsurface profile (the graph's subsurfaceProfile or the option profile): "
                << ( resource.IsNULLOrEmpty() ? CORE::CString( "there is none" ) : problem ) );
            return false;
        }
        Float32 scales[ 3 ];
        profile.GetBurleyScales( scales );
        const bool hasThickness = TCompiler::HasPixelOutput( *graphState->GetGraphObject(), TCompiler::PIXEL_OUTPUT_THICKNESS );
        const bool hasMaterialThickness = hasThickness || "thin" == profile.transmissionMode;
        // the transmission mode regular without a thickness of the material: the thickness through the object comes from the shadow maps (Jimenez et al. 2010, "Real-Time Realistic Skin Translucency")
        if ( !hasMaterialThickness )
        {
            CORE::CString reason;
            m_isUsingShadowThickness = CanReadShadowThickness( *psProgram, *psMain, reason );
            if ( !m_isUsingShadowThickness )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderState: the subsurface profile " << resource << " has the transmission mode regular and the graph has no output thickness: "
                    "the thickness through the object is read from the shadow maps, which this pass cannot do, so the surface of the material " << m_materialName << " has no transmission: " << reason );
        }
        const bool hasTransmission = hasMaterialThickness || m_isUsingShadowThickness;
        m_sss0 = Ogre::Vector4( profile.roughness0, profile.roughness1, profile.lobeMix, profile.GetSpecularF0() );
        m_sss1 = Ogre::Vector4( scales[ 0 ], scales[ 1 ], scales[ 2 ], profile.thicknessRemap[ 0 ] );
        const Float32 on = hasTransmission ? 1.0f : 0.0f;
        m_sss2 = Ogre::Vector4( on * profile.transmissionTint[ 0 ], on * profile.transmissionTint[ 1 ], on * profile.transmissionTint[ 2 ], profile.thicknessRemap[ 1 ] );
        // the diffuse and the specular light apart: in the material scheme of the subsurface pass only. A material that wants it makes the compositor run
        if ( m_splitOutput )
            CSubsurfaceCompositor::NoteSplitMaterial();
        m_isSplit = m_splitOutput && m_isSubsurfaceScheme;
        if ( m_isSplit )
        {
            if ( m_isBlended || ( "opaque" != graphState->GetGraphObject()->blend && "masked" != graphState->GetGraphObject()->blend ) )
            {
                const CORE::CString reason = "the material has the option split on and blends with what is behind it (opacity below 1: blend " + graphState->GetGraphObject()->blend +
                    "): the subsurface pass has one layer per pixel, a translucent surface cannot scatter light in it";
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderState: the material " << m_materialName << ": " << reason );
                CSubsurfaceCompositor::NoteRefusedMaterial( m_materialName, reason );
                return false;
            }
            CORE::CString slotProblem;
            if ( !CSubsurfaceCompositor::AcquireProfileSlot( resource, profile, m_profileSlot, slotProblem ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderState: the material " << m_materialName << " cannot take part in the subsurface pass: " << slotProblem );
                CSubsurfaceCompositor::NoteRefusedMaterial( m_materialName, "the material cannot take part in the subsurface pass: " + slotProblem );
                return false;
            }
            m_specularOut = psMain->resolveOutputParameter( Parameter::SPC_COLOR_SPECULAR );
        }
    }
    else
    {
        m_sss0 = m_sss1 = m_sss2 = Ogre::Vector4( 0.0f, 0.0f, 0.0f, 0.0f );
    }

    if ( SHADING_MODEL_HAIR == m_shadingModel )
    {
        if ( 1.0f != m_normalScale )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderState: normal_scale " << m_normalScale << " has no meaning for the shading model hair (the normal of the hair is the tangent of the strand)" );
            return false;
        }
        return CreateHairPrograms( *programSet, *graphState );
    }

    // the normal scale of glTF on the tangent space normal output of the graph, before the graph state makes the normal
    // of the surface from it
    if ( 1.0f != m_normalScale )
    {
        if ( !m_isSurfaceFromGraph || !graphState->GetGraphObject()->tangentSpaceNormal )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderState: normal_scale " << m_normalScale
                << " scales the tangent space normal output of a material graph: the pass has no loaded graph with a tangent space normal" );
            return false;
        }
        psProgram->addDependency( "GucefMaterialGraph" );
        ParameterPtr normalOut = SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_NORMAL );
        psMain->getStage( CMaterialGraphSubRenderState::GetSurfaceNormalStage() - 1 ).callBuiltin( "GUCEF_MG_ScaleNormal", In( normalOut ), In( m_normalScale ), Out( normalOut ) );
    }
    m_isAnisotropic = m_isSurfaceFromGraph && SHADING_MODEL_DEFAULT_LIT == m_shadingModel &&
                      TCompiler::HasPixelOutput( *graphState->GetGraphObject(), TCompiler::PIXEL_OUTPUT_ANISOTROPY );
    if ( m_isUsingAreaLights && m_isAnisotropic )
    {
        // the fit is of the isotropic GGX BRDF
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderState: the scene has rect (area) lights: an anisotropic surface has no linearly transformed cosines "
            "area light term (the fit is of the isotropic GGX BRDF), so the rect lights do not light it; a rect light is not lit as a point light" );
        m_isUsingAreaLights = false;
        m_isSkippingAreaLights = true;
    }

    ParameterPtr outDiffuse = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    FunctionStageRef begin = psMain->getStage( FFP_PS_PBR_LIGHTING_BEGIN );
    FunctionStageRef end = psMain->getStage( FFP_PS_PBR_LIGHTING_END );

    if ( SHADING_MODEL_UNLIT == m_shadingModel )
    {
        if ( m_isSurfaceFromGraph )
        {
            // the emissive colour is linear, as that of defaultLit: written to the target as the lit colour is
            psProgram->addPreprocessorDefines( "USE_LINEAR_COLOURS" );
            psProgram->setUseLinearColours( true );
            begin.assign( In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_EMISSIVE ) ), Out( outDiffuse ).xyz() );
            begin.assign( In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_OPACITY ) ), Out( outDiffuse ).w() );
        }
        return true;
    }

    vsProgram->addPreprocessorDefines( "USE_LINEAR_COLOURS" );
    psProgram->addDependency( "FFPLib_Transform" );
    psProgram->addDependency( "GucefPbr" );
    psProgram->addPreprocessorDefines( "USE_LINEAR_COLOURS,LIGHT_COUNT=" + Ogre::StringConverter::toString( m_lightCount ) );
    psProgram->setUseLinearColours( true );

    ParameterPtr viewPos, viewNormal;
    CreateViewPosition( *programSet, viewPos, viewNormal, !m_isSurfaceFromGraph );
    ParameterPtr pixel = psMain->resolveLocalStructParameter( "PixelParams", "pixel" );

    if ( m_isSurfaceFromGraph )
    {
        viewNormal = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, CMaterialGraphSubRenderState::GetSurfaceNormalName() );
        begin.callFunction( "GUCEF_PBR_MakeParams", { In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_BASE_COLOR ) ),
                                                      In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_METALLIC ) ),
                                                      In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_SPECULAR ) ),
                                                      In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_ROUGHNESS ) ),
                                                      In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_AMBIENT_OCCLUSION ) ),
                                                      Out( pixel ) } );
        if ( SHADING_MODEL_CLEAR_COAT == m_shadingModel )
            begin.callFunction( "GUCEF_PBR_ApplyClearCoat", { In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_CLEAR_COAT ) ),
                                                              In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_CLEAR_COAT_ROUGHNESS ) ), InOut( pixel ) } );
        if ( SHADING_MODEL_CLEAR_COAT == m_shadingModel || m_isAnisotropic )
        {
            // the layers of the image based lighting states: the normal of the reflection of the base layer and the coat
            const bool isCoat = SHADING_MODEL_CLEAR_COAT == m_shadingModel;
            ParameterPtr reflectNormal = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, GetReflectNormalName() );
            ParameterPtr coat = psMain->resolveLocalParameter( Ogre::GCT_FLOAT2, GetCoatName() );
            begin.callFunction( "GUCEF_PBR_IblLayers", { In( viewNormal ), In( viewPos ),
                                                         isCoat ? In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_CLEAR_COAT ) ) : In( 0.0f ),
                                                         isCoat ? In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_CLEAR_COAT_ROUGHNESS ) ) : In( 0.0f ),
                                                         m_isAnisotropic ? In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_ANISOTROPY ) ) : In( 0.0f ),
                                                         m_isAnisotropic ? In( psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, CMaterialGraphSubRenderState::GetSurfaceTangentName() ) ) : In( Ogre::Vector3( 1.0f, 0.0f, 0.0f ) ),
                                                         m_isAnisotropic ? In( psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, CMaterialGraphSubRenderState::GetSurfaceBitangentName() ) ) : In( Ogre::Vector3( 0.0f, 1.0f, 0.0f ) ),
                                                         Out( reflectNormal ), Out( coat ) } );
        }
        if ( isProfile )
            begin.callFunction( "GUCEF_PBR_ApplyProfileReflectance", { In( m_sss0.w ), InOut( pixel ) } );
        begin.assign( In( Ogre::Vector3( 0.0f ) ), Out( outDiffuse ).xyz() );
        begin.assign( In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_OPACITY ) ), Out( outDiffuse ).w() );
        if ( m_isSplit )
        {
            begin.assign( In( Ogre::Vector3( 0.0f ) ), Out( m_specularOut ).xyz() );
            begin.assign( In( 1.0f + (Ogre::Real) m_profileSlot ), Out( m_specularOut ).w() );
        }
        AddLights( *programSet, viewNormal, viewPos, pixel, outDiffuse, hasModelTerms );
        end.add( In( m_isSplit ? m_specularOut : outDiffuse ).xyz(), In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_EMISSIVE ) ), Out( m_isSplit ? m_specularOut : outDiffuse ).xyz() );
        if ( m_isSplit )
        {
            // the view depth in metres for the blur of the subsurface pass; the exposure and the fog leave the alpha as it is
            end.sub( In( 0.0f ), In( viewPos ).z(), Out( outDiffuse ).w() );
        }
        return true;
    }

    // as CookTorrance without a metal roughness texture: the specular colour of the pass holds roughness and metallic
    UniformParameterPtr diffuse = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_SURFACE_DIFFUSE_COLOUR );
    UniformParameterPtr specular = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_SURFACE_SPECULAR_COLOUR );
    ParameterPtr baseColour = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefPbrBaseColour" );
    begin.mul( In( diffuse ).xyz(), In( outDiffuse ).xyz(), Out( baseColour ) );
    begin.mul( In( diffuse ).w(), In( outDiffuse ).w(), Out( outDiffuse ).w() );
    begin.assign( In( Ogre::Vector3( 0.0f ) ), Out( outDiffuse ).xyz() );
    begin.callFunction( "GUCEF_PBR_MakeParams", { In( baseColour ), In( specular ).y(), In( 0.5f ), In( specular ).x(), In( 1.0f ), Out( pixel ) } );
    AddLights( *programSet, viewNormal, viewPos, pixel, outDiffuse, false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::CreateHairPrograms( Ogre::RTShader::ProgramSet& programSet, const CMaterialGraphSubRenderState& graphState )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    Program* vsProgram = programSet.getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet.getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    Function* psMain = psProgram->getEntryPointFunction();

    vsProgram->addPreprocessorDefines( "USE_LINEAR_COLOURS" );
    psProgram->addDependency( "FFPLib_Transform" );
    psProgram->setUseLinearColours( true );

    // the vertex: the position in the view (where the graph moved it) and the tangent of the strand, which is the vertex normal
    ParameterPtr viewPos, viewTangent;
    CreateViewPosition( programSet, viewPos, viewTangent, true );
    ParameterPtr pointColour = CHairLightingSubRenderState::AddPointColour( programSet );
    ParameterPtr outDiffuse = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    ParameterPtr baseColour = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefHairBaseColour" );
    ParameterPtr params0 = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefHairParams0" );
    if ( !viewPos || !viewTangent || !pointColour || !outDiffuse || !baseColour || !params0 )
        return false;

    // the surface of the graph: the base colour times the colour of the point of the strand, (roughness, specular, scatter, backlit)
    FunctionStageRef begin = psMain->getStage( FFP_PS_PBR_LIGHTING_BEGIN );
    FunctionStageRef end = psMain->getStage( FFP_PS_PBR_LIGHTING_END );
    begin.mul( In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_BASE_COLOR ) ), In( pointColour ).xyz(), Out( baseColour ) );
    begin.assign( In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_ROUGHNESS ) ), Out( params0 ).x() );
    begin.assign( In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_SPECULAR ) ), Out( params0 ).y() );
    // the scatter and the backlit of a graph that has no such output are those of CHairLightingSubRenderState (1 and 0), not the defaults of the other models
    const MATERIAL::CMaterialGraph& graph = *graphState.GetGraphObject();
    begin.assign( TCompiler::HasPixelOutput( graph, TCompiler::PIXEL_OUTPUT_METALLIC ) ? In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_METALLIC ) ) : In( 1.0f ), Out( params0 ).z() );
    begin.assign( TCompiler::HasPixelOutput( graph, TCompiler::PIXEL_OUTPUT_CUSTOM_DATA0 ) ? In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_CUSTOM_DATA0 ) ) : In( 0.0f ), Out( params0 ).w() );
    begin.assign( In( Ogre::Vector3( 0.0f ) ), Out( outDiffuse ).xyz() );
    begin.assign( In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_OPACITY ) ), Out( outDiffuse ).w() );
    if ( !CHairLightingSubRenderState::AddLights( programSet, m_lightCount, m_isHairUsingAreaLights, m_hairModel, viewTangent, viewPos, baseColour,
                                                  In( params0 ), In( Ogre::Vector4( m_hairShift, 0.0f, 0.0f, 0.0f ) ),
                                                  In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_AMBIENT_OCCLUSION ) ), outDiffuse ) )
        return false;
    end.add( In( outDiffuse ).xyz(), In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_EMISSIVE ) ), Out( outDiffuse ).xyz() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPbrLightingSubRenderState::updateGpuProgramsParams( Ogre::Renderable* /*rend*/, const Ogre::Pass* /*pass*/, const Ogre::AutoParamDataSource* source,
                                                     const Ogre::LightList* lightList )
{GUCEF_TRACE;

    if ( GUCEF_NULL == source )
        return;

    // the projection of every shadow camera that a thickness is read from
    if ( m_shadowDepthTerms && m_shadowTextureCount > 0 )
    {
        GUCEF::vector< float > terms( (size_t) m_shadowTextureCount * 4, 0.0f );
        for ( size_t i=0; i<(size_t) m_shadowTextureCount; ++i )
        {
            Ogre::Vector4 term;
            if ( !MakeShadowDepthTerms( source->getTextureViewProjMatrix( i ), term ) && !m_isWarpedShadowReported )
            {
                m_isWarpedShadowReported = true;
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CPbrLightingSubRenderState: the material " << m_materialName << ": the shadow camera of shadow map " << i
                    << " is neither orthographic nor perspective (a warped shadow camera such as light space perspective shadow mapping with an adjust factor above 0): "
                    "its depth gives no thickness and the transmission through the object is zero for the lights that use it" );
            }
            for ( UInt32 c=0; c<4; ++c )
                terms[ i * 4 + c ] = term[ c ];
        }
        m_shadowDepthTerms->setGpuParameter( &terms[ 0 ], (size_t) m_shadowTextureCount, 4 );
    }

    if ( !m_isUsingLightProfiles || !m_profiles )
        return;

    // every light of the program gets its values each time: a light without a profile gets (0, 0, 0, 0), no profile
    CLightProfileLibrary& library = COgreGlobal::Instance()->GetLightProfileLibrary();
    const Ogre::Affine3& view = source->getViewMatrix();
    GUCEF::vector< float > values( (size_t) m_lightCount * 12, 0.0f );
    const size_t lights = GUCEF_NULL != lightList ? lightList->size() : 0;
    for ( size_t i=0; i<(size_t) m_lightCount && i<lights; ++i )
    {
        const Ogre::Light& light = *(*lightList)[ i ];
        CORE::CString profileName;
        if ( !CLightProfileBinder::GetBoundProfile( light, profileName ) || !library.GetShaderParameters( profileName, &values[ i * 12 ] ) )
            continue;
        const Ogre::Vector3 forward = view.linear() * light.getDerivedDirection();
        const Ogre::Node* node = light.getParentNode();
        const Ogre::Quaternion orientation = GUCEF_NULL != node ? node->_getDerivedOrientation() : Ogre::Quaternion::IDENTITY;
        const Ogre::Vector3 axis = view.linear() * ( orientation * Ogre::Vector3::UNIT_X );
        for ( UInt32 c=0; c<3; ++c )
        {
            values[ i * 12 + 4 + c ] = forward[ c ];
            values[ i * 12 + 8 + c ] = axis[ c ];
        }
    }
    m_profiles->setGpuParameter( &values[ 0 ], (size_t) m_lightCount * 3, 4 );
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
