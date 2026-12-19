/*
 *  pluginglueOGRE: the pixel stage of a material graph as a run time shader system sub render state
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
#include "OgreSubEntity.h"
#include "OgreEntity.h"
#include "OgreMesh.h"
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

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#include "pluginglueOGRE_CMaterialParameterCollectionRegistry.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#include "pluginglueOGRE_CTransformSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#include "pluginglueOGRE_CMaterialGraphSubRenderState.h"
#include "pluginglueOGRE_CSceneTextureCompositor.h"
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H ? */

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CMaterialGraphCompiler TCompiler;

/** The contents of the values passed from the vertex to the pixel program: + EPixelInput, the rows of the matrix after them */
const int InputContent = Ogre::RTShader::Parameter::SPC_CUSTOM_CONTENT_BEGIN + 2140;
const int MatrixRowContent = Ogre::RTShader::Parameter::SPC_CUSTOM_CONTENT_BEGIN + 2170;

/** The view of worldNormal (see GUCEF_MG_SurfaceView) */
const Int32 WorldNormalView = (Int32) TCompiler::PIXEL_OUTPUT_COUNT;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "GucefMaterialGraph";
    return name;
}

/*-------------------------------------------------------------------------*/

Ogre::String
CMaterialGraphSubRenderState::GetSurfaceName( CMaterialGraphCompiler::EPixelOutput output )
{GUCEF_TRACE;

    Ogre::String name = TCompiler::GetPixelOutputName( output );
    if ( !name.empty() )
        name[ 0 ] = (char) toupper( name[ 0 ] );
    return "gSurf" + name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphSubRenderState::GetSurfaceNormalName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gSurfNormalV";
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphSubRenderState::GetSurfaceTangentName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gSurfTangentV";
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphSubRenderState::GetSurfaceBitangentName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gSurfBitangentV";
    return name;
}

/*-------------------------------------------------------------------------*/

int
CMaterialGraphSubRenderState::GetSurfaceNormalStage( void )
{GUCEF_TRACE;

    return Ogre::RTShader::FFP_PS_SAMPLING + 2;
}

/*-------------------------------------------------------------------------*/

Int32
CMaterialGraphSubRenderState::GetViewIndex( const Ogre::String& view )
{GUCEF_TRACE;

    if ( "worldNormal" == view )
        return WorldNormalView;
    for ( Int32 k=0; k<(Int32) TCompiler::PIXEL_OUTPUT_COUNT; ++k )
        if ( view == TCompiler::GetPixelOutputName( (TCompiler::EPixelOutput) k ) )
            return k;
    return -1;
}

/*-------------------------------------------------------------------------*/

CMaterialGraphSubRenderState::CMaterialGraphSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_graph()
    , m_graphParameters()
    , m_view()
    , m_graphObject( GUCEF_NULL )
    , m_textureUnits()
    , m_graphUniforms()
    , m_isGraphApplied( false )
    , m_hasExposure( false )
    , m_exposureUniform()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphSubRenderState::~CMaterialGraphSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CMaterialGraphSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    return Ogre::RTShader::FFP_TEXTURING;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CMaterialGraphSubRenderState& other = static_cast< const CMaterialGraphSubRenderState& >( rhs );
    m_graph = other.m_graph;
    m_graphParameters = other.m_graphParameters;
    m_view = other.m_view;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphSubRenderState::setParameter( const Ogre::String& name, const Ogre::String& value )
{GUCEF_TRACE;

    if ( "graph" == name )
    {
        if ( value.empty() )
            return false;
        m_graph = value;
        return true;
    }
    if ( "param" == name )
    {
        const size_t equals = value.find( '=' );
        if ( Ogre::String::npos == equals || 0 == equals )
            return false;
        const Ogre::StringVector words = Ogre::StringUtil::split( value.substr( equals + 1 ), " \t" );
        if ( words.empty() || words.size() > 4 )
            return false;
        TFloatVector values;
        for ( size_t i=0; i<words.size(); ++i )
        {
            Ogre::Real number = 0.0f;
            if ( !Ogre::StringConverter::parse( words[ i ], number ) )
                return false;
            values.push_back( (Float32) number );
        }
        m_graphParameters[ value.substr( 0, equals ) ] = values;
        return true;
    }
    if ( "view" == name )
    {
        if ( !value.empty() && GetViewIndex( value ) < 0 )
            return false;
        m_view = value;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    m_graphObject = GUCEF_NULL;
    m_isGraphApplied = false;
    m_hasExposure = false;
    m_exposureUniform.reset();
    if ( GUCEF_NULL == srcPass || m_graph.empty() )
        return false;
    if ( GUCEF_NULL != renderState )
    {
        const Ogre::RTShader::SubRenderStateList& states = renderState->getSubRenderStates();
        for ( size_t i=0; i<states.size(); ++i )
            if ( states[ i ]->getType() == CExposureSubRenderState::GetTypeName() )
                m_hasExposure = true;
    }
    CORE::CString problem;
    m_graphObject = COgreGlobal::Instance()->GetMaterialGraphLibrary().Get( m_graph, problem );
    if ( GUCEF_NULL == m_graphObject )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CMaterialGraphSubRenderState: The material graph " << m_graph << " is not applied: " << problem );
        return false;
    }
    UInt32 needs = 0;
    UInt32 sceneTextures = 0;
    CORE::CString::StringSet textures;
    if ( !TCompiler::GetPixelStageNeeds( *m_graphObject, needs, textures, problem, &sceneTextures ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CMaterialGraphSubRenderState: The material graph " << m_graph << " is not applied: " << problem );
        m_graphObject = GUCEF_NULL;
        return false;
    }
    m_textureUnits.clear();
    for ( unsigned short i=0; i<srcPass->getNumTextureUnitStates(); ++i )
        m_textureUnits[ srcPass->getTextureUnitState( i )->getName() ] = (UInt32) i;
    if ( 0 != sceneTextures )
    {
        // the opaque scene and its depth: the textures of the compositor of the viewport (CSceneTextureCompositor), which the pass reads
        // as texture units of its own; the depth is read texel by texel
        for ( UInt32 bit = TCompiler::SCENE_TEXTURE_COLOUR; bit <= (UInt32) TCompiler::SCENE_TEXTURE_DEPTH; bit <<= 1 )
        {
            if ( 0 == ( sceneTextures & bit ) || GUCEF_NULL == dstPass )
                continue;
            const bool isDepth = TCompiler::SCENE_TEXTURE_DEPTH == bit;
            Ogre::TextureUnitState* unit = dstPass->createTextureUnitState();
            unit->setName( TCompiler::GetSceneTextureUnitName( (TCompiler::ESceneTexture) bit ) );
            unit->setContentType( Ogre::TextureUnitState::CONTENT_COMPOSITOR );
            unit->setCompositorReference( CSceneTextureCompositor::GetCompositorName(), isDepth ? CSceneTextureCompositor::GetDepthTextureName() : CSceneTextureCompositor::GetColourTextureName() );
            unit->setTextureAddressingMode( Ogre::TAM_CLAMP );
            unit->setTextureFiltering( isDepth ? Ogre::TFO_NONE : Ogre::TFO_BILINEAR );
            m_textureUnits[ unit->getName() ] = (UInt32) ( dstPass->getNumTextureUnitStates() - 1 );
        }
        CSceneTextureCompositor::NoteSceneTextureMaterial();
    }
    for ( CORE::CString::StringSet::const_iterator i = textures.begin(); i != textures.end(); ++i )
    {
        if ( m_textureUnits.end() == m_textureUnits.find( *i ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CMaterialGraphSubRenderState: The material graph " << m_graph
                << " is not applied: the pass has no texture unit named " << *i );
            m_graphObject = GUCEF_NULL;
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphSubRenderState::CreateVertexPart( Ogre::RTShader::ProgramSet& programSet, UInt32 needs, CMaterialGraphCompiler::TInputMap& inputs )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    Program* vsProgram = programSet.getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet.getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    Function* vsMain = vsProgram->getEntryPointFunction();
    Function* psMain = psProgram->getEntryPointFunction();
    FunctionStageRef vstage = vsMain->getStage( FFP_VS_TEXTURING );
    FunctionStageRef pstage = psMain->getStage( FFP_PS_SAMPLING );

    // the values of GUCEF_Transform: they exist when it ran the same graph
    ParameterPtr worldPosition = vsMain->getLocalParameter( CTransformSubRenderState::GetWorldPositionName() );
    ParameterPtr objectToWorld = vsMain->getLocalParameter( CTransformSubRenderState::GetObjectToWorldName() );
    ParameterPtr normalToWorld = vsMain->getLocalParameter( CTransformSubRenderState::GetNormalToWorldName() );
    if ( !worldPosition || !objectToWorld || !normalToWorld )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CMaterialGraphSubRenderState: The material graph " << m_graph
            << " is not applied: the pass has no gucef_transform with the graph, which gives the pixel stage its vertex values" );
        return false;
    }
    vsProgram->addDependency( "GucefMaterialGraph" );

    // the world position, the normal and the tangent are always passed on: the lighting reads them
    ParameterPtr vsOut = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, InputContent + TCompiler::PIXEL_INPUT_WORLD_POSITION, Ogre::GCT_FLOAT4 );
    vstage.assign( In( worldPosition ), Out( vsOut ) );
    inputs[ TCompiler::PIXEL_INPUT_WORLD_POSITION ] = psMain->resolveInputParameter( vsOut );

    ParameterPtr normal = vsMain->resolveInputParameter( Parameter::SPC_NORMAL_OBJECT_SPACE );
    vsOut = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, InputContent + TCompiler::PIXEL_INPUT_NORMAL_WS, Ogre::GCT_FLOAT3 );
    vstage.callBuiltin( "GUCEF_MG_TransformDirection", In( normalToWorld ), In( normal ), Out( vsOut ) );
    inputs[ TCompiler::PIXEL_INPUT_NORMAL_WS ] = psMain->resolveInputParameter( vsOut );

    const bool hasTangent = 0 != ( needs & ( 1u << TCompiler::PIXEL_INPUT_TANGENT_WS ) ) ||
                            ( m_graphObject->tangentSpaceNormal && TCompiler::HasPixelOutput( *m_graphObject, TCompiler::PIXEL_OUTPUT_NORMAL ) ) ||
                            TCompiler::HasPixelOutput( *m_graphObject, TCompiler::PIXEL_OUTPUT_ANISOTROPY );
    ParameterPtr tangent4 = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefMgTangentWS" );
    if ( hasTangent )
    {
        ParameterPtr tangent = vsMain->resolveInputParameter( Parameter::SPC_TANGENT_OBJECT_SPACE, Ogre::GCT_FLOAT4 );
        ParameterPtr tangentWorld = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefMgTangentWorld" );
        vsOut = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, InputContent + TCompiler::PIXEL_INPUT_TANGENT_WS, Ogre::GCT_FLOAT4 );
        vstage.callBuiltin( "GUCEF_MG_TransformDirection", In( objectToWorld ), In( tangent ).xyz(), Out( tangentWorld ) );
        vstage.assign( In( tangentWorld ), Out( vsOut ).xyz() );
        vstage.assign( In( tangent ).w(), Out( vsOut ).w() );
        pstage.assign( In( psMain->resolveInputParameter( vsOut ) ), Out( tangent4 ) );
    }
    else
        pstage.assign( In( Ogre::Vector4( 0.0f, 0.0f, 0.0f, 1.0f ) ), Out( tangent4 ) );
    ParameterPtr tangent3 = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefMgTangent3" );
    pstage.assign( In( tangent4 ).xyz(), Out( tangent3 ) );
    inputs[ TCompiler::PIXEL_INPUT_TANGENT_WS ] = tangent3;

    if ( 0 != ( needs & ( 1u << TCompiler::PIXEL_INPUT_OBJECT_TO_WORLD ) ) )
    {
        ParameterPtr rows[ 3 ];
        ParameterPtr psRows[ 3 ];
        for ( int r=0; r<3; ++r )
        {
            rows[ r ] = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, MatrixRowContent + r, Ogre::GCT_FLOAT4 );
            psRows[ r ] = psMain->resolveInputParameter( rows[ r ] );
        }
        vstage.callFunction( "GUCEF_MG_MatrixRows", { In( objectToWorld ), Out( rows[ 0 ] ), Out( rows[ 1 ] ), Out( rows[ 2 ] ) } );
        ParameterPtr matrix = psMain->resolveLocalParameter( Ogre::GCT_MATRIX_4X4, "gucefMgObjectToWorld" );
        pstage.callBuiltin( "GUCEF_MG_MatrixFromRows", { In( psRows[ 0 ] ), In( psRows[ 1 ] ), In( psRows[ 2 ] ), Out( matrix ) } );
        inputs[ TCompiler::PIXEL_INPUT_OBJECT_TO_WORLD ] = matrix;
    }
    if ( 0 != ( needs & ( ( 1u << TCompiler::PIXEL_INPUT_INSTANCE_RANDOM ) | ( 1u << TCompiler::PIXEL_INPUT_INSTANCE_FADE ) ) ) )
    {
        ParameterPtr random = vsMain->getLocalParameter( CTransformSubRenderState::GetInstanceRandomName() );
        ParameterPtr fade = vsMain->getLocalParameter( CTransformSubRenderState::GetInstanceFadeName() );
        if ( !random || !fade )
            return false;
        vsOut = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, InputContent + TCompiler::PIXEL_INPUT_INSTANCE_RANDOM, Ogre::GCT_FLOAT2 );
        vstage.assign( In( random ), Out( vsOut ).x() );
        vstage.assign( In( fade ), Out( vsOut ).y() );
        ParameterPtr psIn = psMain->resolveInputParameter( vsOut );
        ParameterPtr psRandom = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefMgInstanceRandom" );
        ParameterPtr psFade = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefMgInstanceFade" );
        pstage.assign( In( psIn ).x(), Out( psRandom ) );
        pstage.assign( In( psIn ).y(), Out( psFade ) );
        inputs[ TCompiler::PIXEL_INPUT_INSTANCE_RANDOM ] = psRandom;
        inputs[ TCompiler::PIXEL_INPUT_INSTANCE_FADE ] = psFade;
    }
    if ( 0 != ( needs & ( ( 1u << TCompiler::PIXEL_INPUT_OBJECT_BOUNDS ) | ( 1u << TCompiler::PIXEL_INPUT_OBJECT_SIZE ) ) ) )
    {
        UniformParameterPtr bounds, size;
        m_graphUniforms.ResolveBounds( *psProgram, bounds, size );
        inputs[ TCompiler::PIXEL_INPUT_OBJECT_BOUNDS ] = bounds;
        inputs[ TCompiler::PIXEL_INPUT_OBJECT_SIZE ] = size;
    }
    if ( 0 != ( needs & ( 1u << TCompiler::PIXEL_INPUT_VERTEX_COLOUR ) ) )
    {
        ParameterPtr colour = vsMain->resolveInputParameter( Parameter::SPC_COLOR_DIFFUSE );
        vsOut = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, InputContent + TCompiler::PIXEL_INPUT_VERTEX_COLOUR, Ogre::GCT_FLOAT4 );
        vstage.assign( In( colour ), Out( vsOut ) );
        inputs[ TCompiler::PIXEL_INPUT_VERTEX_COLOUR ] = psMain->resolveInputParameter( vsOut );
    }
    for ( int set=0; set<8; ++set )
    {
        const int input = TCompiler::PIXEL_INPUT_TEXCOORD0 + set;
        if ( 0 == ( needs & ( 1u << input ) ) )
            continue;
        ParameterPtr uv = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + set, Ogre::GCT_FLOAT2 );
        vsOut = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, InputContent + input, Ogre::GCT_FLOAT2 );
        vstage.assign( In( uv ), Out( vsOut ) );
        inputs[ input ] = psMain->resolveInputParameter( vsOut );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphSubRenderState::ComposeRefraction( Ogre::RTShader::Program& psProgram, Ogre::RTShader::Function& psMain, const CMaterialGraphCompiler::TInputMap& inputs,
                                                 Ogre::RTShader::ParameterPtr refraction, Ogre::RTShader::UniformParameterPtr targetFlipped )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    // after the fog and the exposure of the lit colour: the opaque scene behind is fogged and exposed already
    FunctionStageRef compose = psMain.getStage( FFP_PS_FOG + 80 );
    TCompiler::TInputMap::const_iterator worldPosition = inputs.find( TCompiler::PIXEL_INPUT_WORLD_POSITION );
    ParameterPtr normalV = psMain.getLocalParameter( GetSurfaceNormalName() );
    if ( worldPosition == inputs.end() || !normalV )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CMaterialGraphSubRenderState: The material graph " << m_graph << " is not applied: the refraction needs the world position and the normal of the surface" );
        return false;
    }
    const UInt32 colourUnit = m_textureUnits[ TCompiler::GetSceneTextureUnitName( TCompiler::SCENE_TEXTURE_COLOUR ) ];
    const UInt32 depthUnit = m_textureUnits[ TCompiler::GetSceneTextureUnitName( TCompiler::SCENE_TEXTURE_DEPTH ) ];
    UniformParameterPtr colourSampler = psProgram.resolveParameter( Ogre::GCT_SAMPLER2D, (int) colourUnit, (Ogre::uint16) Ogre::GPV_GLOBAL, "gucefMgTexture" + Ogre::StringConverter::toString( colourUnit ) );
    UniformParameterPtr depthSampler = psProgram.resolveParameter( Ogre::GCT_SAMPLER2D, (int) depthUnit, (Ogre::uint16) Ogre::GPV_GLOBAL, "gucefMgTexture" + Ogre::StringConverter::toString( depthUnit ) );
    UniformParameterPtr view = psProgram.resolveParameter( Ogre::GpuProgramParameters::ACT_VIEW_MATRIX );
    UniformParameterPtr projection = psProgram.resolveParameter( Ogre::GpuProgramParameters::ACT_PROJECTION_MATRIX );
    ParameterPtr viewPosition = psMain.resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefMgViewPosition" );
    ParameterPtr ownUv = psMain.resolveLocalParameter( Ogre::GCT_FLOAT2, "gucefMgOwnUv" );
    ParameterPtr sceneDepth = psMain.resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefMgBehindDepth" );
    ParameterPtr behindUv = psMain.resolveLocalParameter( Ogre::GCT_FLOAT2, "gucefMgBehindUv" );
    ParameterPtr behind = psMain.resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefMgBehindColour" );
    ParameterPtr colour = psMain.resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    compose.callBuiltin( "GUCEF_MG_ViewPosition", In( (*worldPosition).second ).xyz(), In( view ), Out( viewPosition ) );
    compose.callBuiltin( "GUCEF_MG_ProjectToViewport", { In( viewPosition ), In( projection ), In( targetFlipped ), Out( ownUv ) } );
    compose.callBuiltin( "GUCEF_MG_SceneDepth", { In( depthSampler ), In( ownUv ), In( projection ), In( 1.0f ), Out( sceneDepth ) } );
    compose.callBuiltin( "GUCEF_MG_RefractedUv", { In( viewPosition ), In( normalV ), In( refraction ), In( sceneDepth ), In( projection ), In( targetFlipped ), Out( behindUv ) } );
    compose.callBuiltin( "GUCEF_MG_SceneColour", { In( colourSampler ), In( behindUv ), In( 1.0f ), Out( behind ) } );
    compose.callBuiltin( "GUCEF_MG_Refraction", In( colour ), In( behind ), Out( colour ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    m_isGraphApplied = false;
    m_graphUniforms.Clear();
    if ( GUCEF_NULL == programSet || GUCEF_NULL == m_graphObject )
        return false;
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    Function* psMain = psProgram->getEntryPointFunction();
    UInt32 needs = 0;
    CORE::CString::StringSet textures;
    CORE::CString problem;
    if ( !TCompiler::GetPixelStageNeeds( *m_graphObject, needs, textures, problem ) )
        return false;
    const bool hasRefraction = TCompiler::HasSurfaceRefraction( *m_graphObject );

    TCompiler::TInputMap inputs;
    if ( !CreateVertexPart( *programSet, needs, inputs ) )
        return false;
    psProgram->addDependency( "GucefMaterialGraph" );
    FunctionStageRef pstage = psMain->getStage( FFP_PS_SAMPLING );

    // the side of the face, for twoSidedSign and the normal of a two sided material
    ParameterPtr faceSign = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefMgFaceSign" );
    ParameterPtr frontFacing = psMain->resolveInputParameter( Parameter::SPC_FRONT_FACING );
    UniformParameterPtr targetFlipped = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_RENDER_TARGET_FLIPPING );
    pstage.callBuiltin( "GUCEF_MG_FaceSign", In( frontFacing ), In( targetFlipped ), Out( faceSign ) );
    inputs[ TCompiler::PIXEL_INPUT_TWO_SIDED_SIGN ] = faceSign;

    // the position of the fragment in pixels: the clip space position of the vertex program as the input of the pixel program
    if ( 0 != ( needs & ( 1u << TCompiler::PIXEL_INPUT_FRAG_COORD ) ) )
    {
        Function* vsMain = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM )->getEntryPointFunction();
        ParameterPtr vsPosition = vsMain->resolveOutputParameter( Parameter::SPC_POSITION_PROJECTIVE_SPACE );
        inputs[ TCompiler::PIXEL_INPUT_FRAG_COORD ] = psMain->resolveInputParameter( vsPosition );
    }

    TCompiler::TOutputMap outputs;
    for ( Int32 k=0; k<(Int32) TCompiler::PIXEL_OUTPUT_COUNT; ++k )
    {
        const TCompiler::EPixelOutput output = (TCompiler::EPixelOutput) k;
        outputs[ k ] = psMain->resolveLocalParameter( 3 == TCompiler::GetPixelOutputWidth( output ) ? Ogre::GCT_FLOAT3 : Ogre::GCT_FLOAT1, GetSurfaceName( output ) );
    }
    if ( hasRefraction )
        outputs[ (Int32) TCompiler::SURFACE_OUTPUT_REFRACTION ] = psMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefMgRefraction" );
    if ( !TCompiler::CompilePixelStage( *m_graphObject, *psProgram, *psMain, FFP_PS_SAMPLING, inputs, m_textureUnits, outputs, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CMaterialGraphSubRenderState: The material graph " << m_graph << " is not applied: " << problem );
        return false;
    }

    // the normal of the surface, in the world and in the view, after the outputs (the stage between them is that of the
    // normal scale of the lighting state, see GetSurfaceNormalStage)
    FunctionStageRef after = psMain->getStage( GetSurfaceNormalStage() );
    ParameterPtr normalWS = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gSurfNormalWS" );
    ParameterPtr normalV = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, GetSurfaceNormalName() );
    ParameterPtr tangent4 = psMain->getLocalParameter( "gucefMgTangentWS" );
    after.callBuiltin( "GUCEF_MG_SurfaceNormal", { In( outputs[ TCompiler::PIXEL_OUTPUT_NORMAL ] ), In( inputs[ TCompiler::PIXEL_INPUT_NORMAL_WS ] ), In( tangent4 ),
                                                   In( m_graphObject->tangentSpaceNormal ? 1.0f : 0.0f ), In( m_graphObject->twoSided ? 1.0f : 0.0f ), In( faceSign ), Out( normalWS ) } );
    UniformParameterPtr view = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_VIEW_MATRIX );
    after.callBuiltin( "GUCEF_MG_TransformDirection", In( view ), In( normalWS ), Out( normalV ) );

    // the frame of the anisotropy (Filament: T through the frame of the vertex, B = normalize( cross( geometric normal, T ) ))
    if ( TCompiler::HasPixelOutput( *m_graphObject, TCompiler::PIXEL_OUTPUT_ANISOTROPY ) )
    {
        ParameterPtr tangentWS = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gSurfTangentWS" );
        ParameterPtr bitangentWS = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gSurfBitangentWS" );
        after.callFunction( "GUCEF_MG_SurfaceAnisotropyFrame", { In( outputs[ TCompiler::PIXEL_OUTPUT_TANGENT ] ), In( inputs[ TCompiler::PIXEL_INPUT_NORMAL_WS ] ), In( tangent4 ),
                                                                 In( m_graphObject->tangentSpaceNormal ? 1.0f : 0.0f ), In( m_graphObject->twoSided ? 1.0f : 0.0f ), In( faceSign ),
                                                                 Out( tangentWS ), Out( bitangentWS ) } );
        after.callBuiltin( "GUCEF_MG_TransformDirection", In( view ), In( tangentWS ), Out( psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, GetSurfaceTangentName() ) ) );
        after.callBuiltin( "GUCEF_MG_TransformDirection", In( view ), In( bitangentWS ), Out( psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, GetSurfaceBitangentName() ) ) );
    }

    if ( "masked" == m_graphObject->blend )
        after.callFunction( "GUCEF_MG_Clip", { In( outputs[ TCompiler::PIXEL_OUTPUT_OPACITY_MASK ] ), In( m_graphObject->opacityMaskClip ) } );

    // the buffer view replaces the colour of the lighting
    const Int32 viewIndex = GetViewIndex( m_view );
    if ( viewIndex >= 0 )
    {
        ParameterPtr colour = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
        std::vector< Operand > args;
        args.push_back( In( (Ogre::Real) viewIndex ) );
        for ( Int32 k=0; k<(Int32) TCompiler::PIXEL_OUTPUT_COUNT; ++k )
            args.push_back( In( outputs[ k ] ) );
        args.push_back( In( normalWS ) );
        args.push_back( Out( colour ) );
        psMain->getStage( FFP_PS_PBR_LIGHTING_END + 1 ).callBuiltin( "GUCEF_MG_SurfaceView", args );
    }
    if ( hasRefraction && viewIndex < 0 && !ComposeRefraction( *psProgram, *psMain, inputs, outputs[ (Int32) TCompiler::SURFACE_OUTPUT_REFRACTION ], targetFlipped ) )
        return false;
    m_graphUniforms.Resolve( *m_graphObject, *psProgram );
    m_exposureUniform = psProgram->getParameterByName( "gucefMgExposure" );
    m_isGraphApplied = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphSubRenderState::updateGpuProgramsParams( Ogre::Renderable* rend, const Ogre::Pass* pass, const Ogre::AutoParamDataSource* source, const Ogre::LightList* lightList )
{GUCEF_TRACE;

    if ( !m_isGraphApplied || GUCEF_NULL == m_graphObject )
        return;

    m_graphUniforms.Update( *m_graphObject, m_graphParameters, rend );
    if ( m_exposureUniform )
        m_exposureUniform->setGpuParameter( m_hasExposure ? (Ogre::Real) CExposureSubRenderState::GetSharedExposure() : (Ogre::Real) 1.0 );
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphSubRenderState::GetGraph( void ) const
{GUCEF_TRACE;

    return m_graph;
}

/*-------------------------------------------------------------------------*/

const CMaterialGraphSubRenderState::TGraphParameterMap&
CMaterialGraphSubRenderState::GetGraphParameters( void ) const
{GUCEF_TRACE;

    return m_graphParameters;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMaterialGraphSubRenderState::GetView( void ) const
{GUCEF_TRACE;

    return m_view;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphSubRenderState::IsGraphLoaded( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_graphObject;
}

/*-------------------------------------------------------------------------*/

const MATERIAL::CMaterialGraph*
CMaterialGraphSubRenderState::GetGraphObject( void ) const
{GUCEF_TRACE;

    return m_graphObject;
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphSubRenderState::IsGraphApplied( void ) const
{GUCEF_TRACE;

    return m_isGraphApplied;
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
