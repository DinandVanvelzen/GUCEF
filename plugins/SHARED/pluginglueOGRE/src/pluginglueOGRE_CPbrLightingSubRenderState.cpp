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
#include "OgreLight.h"
#include "OgreTextureUnitState.h"
#include "OgreAutoParamDataSource.h"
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

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H
#include "pluginglueOGRE_CLightProfileBinder.h"
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H ? */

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

typedef CMaterialGraphCompiler TCompiler;

/** The names of EShadingModel, in its order */
const char* const ShadingModelNames[] = { "defaultLit", "unlit", "subsurface", "twoSidedFoliage", "cloth" };
const UInt32 ShadingModelCount = (UInt32) ( sizeof( ShadingModelNames ) / sizeof( ShadingModelNames[ 0 ] ) );

/** The shading models of the material graph format that the state does not have, and why */
const char* const UnavailableModels[][ 2 ] =
{
    { "subsurfaceProfile", "it needs the screen space subsurface scattering pass of a subsurface profile, which does not exist" },
    { "preintegratedSkin", "it needs the preintegrated skin lookup table of Unreal Engine, which is not available" },
    { "clearCoat", "the clear coat of Unreal Engine (ClearCoatBxDF: the bottom layer lit through the refracted directions, absorption in the coat) has no exact implementation" },
    { "thinTranslucent", "it needs the transmittance blend of a translucent pass, which does not exist" },
    { "singleLayerWater", "it needs the scene colour and depth behind the water, which the lighting state does not have" },
    { "hair", "the hair model of Unreal Engine (Marschner R, TT and TRT lobes with its scatter terms) has no implementation" },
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
CPbrLightingSubRenderState::IsLitModel( EShadingModel model )
{GUCEF_TRACE;

    return SHADING_MODEL_UNLIT != model;
}

/*-------------------------------------------------------------------------*/

CPbrLightingSubRenderState::CPbrLightingSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_shadingModel( SHADING_MODEL_DEFAULT_LIT )
    , m_normalScale( 1.0f )
    , m_renderState( GUCEF_NULL )
    , m_lightCount( 0 )
    , m_isSurfaceFromGraph( false )
    , m_isUsingLightProfiles( false )
    , m_isAnisotropic( false )
    , m_profileSamplerIndex( -1 )
    , m_profiles()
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

bool
CPbrLightingSubRenderState::IsAnisotropic( void ) const
{GUCEF_TRACE;

    return m_isAnisotropic;
}

/*-------------------------------------------------------------------------*/

bool
CPbrLightingSubRenderState::IsSurfaceFromGraph( void ) const
{GUCEF_TRACE;

    return m_isSurfaceFromGraph;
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
    m_lightCount = 0;
    m_isUsingLightProfiles = false;
    m_profileSamplerIndex = -1;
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
    const bool isGucefLoop = hasModelTerms || m_isUsingLightProfiles || m_isAnisotropic;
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
    if ( m_isAnisotropic )
    {
        // the anisotropy of the graph and its frame in the view (GucefMaterialGraph)
        params.push_back( In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_ANISOTROPY ) ) );
        params.push_back( In( psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, CMaterialGraphSubRenderState::GetSurfaceTangentName() ) ) );
        params.push_back( In( psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, CMaterialGraphSubRenderState::GetSurfaceBitangentName() ) ) );
        psProgram->addPreprocessorDefines( "GUCEF_PBR_ANISOTROPY" );
    }
    params.push_back( In( pixel ) );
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
            << " takes its subsurface colour, opacity and cloth amount from a material graph: the pass has no loaded graph" );
        return false;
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
        begin.assign( In( Ogre::Vector3( 0.0f ) ), Out( outDiffuse ).xyz() );
        begin.assign( In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_OPACITY ) ), Out( outDiffuse ).w() );
        AddLights( *programSet, viewNormal, viewPos, pixel, outDiffuse, hasModelTerms );
        end.add( In( outDiffuse ).xyz(), In( SurfaceLocal( *psMain, TCompiler::PIXEL_OUTPUT_EMISSIVE ) ), Out( outDiffuse ).xyz() );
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

void
CPbrLightingSubRenderState::updateGpuProgramsParams( Ogre::Renderable* /*rend*/, const Ogre::Pass* /*pass*/, const Ogre::AutoParamDataSource* source,
                                                     const Ogre::LightList* lightList )
{GUCEF_TRACE;

    if ( !m_isUsingLightProfiles || !m_profiles || GUCEF_NULL == source )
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
