/*
 *  pluginglueOGRE: the run time shader system sub render state that transforms the vertices: instancing, per instance
 *  visible range and level of detail, dithered level of detail crossfade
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
#include "OgreGpuProgramManager.h"
#include "OgreStringConverter.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderFFPRenderState.h"
#include "OgreShaderProgramSet.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"
#include "OgreShaderRenderState.h"
#include "OgreTechnique.h"
#include "OgreMaterial.h"
#include "OgreSubEntity.h"
#include "OgreEntity.h"
#include "OgreMesh.h"
#include "OgreMeshManager.h"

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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#include "pluginglueOGRE_CMaterialParameterCollectionRegistry.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#include "pluginglueOGRE_CTransformSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CTransformSubRenderState::RangeParameterIndex;
const UInt32 CTransformSubRenderState::LodParameterIndex;
const UInt32 CTransformSubRenderState::SwayShapeParameterIndex;
const UInt32 CTransformSubRenderState::SwayWindParameterIndex;
const UInt32 CTransformSubRenderState::BoundsParameterIndex;
const UInt32 CTransformSubRenderState::SizeParameterIndex;
const UInt32 CTransformSubRenderState::DynamicParameterIndex;

namespace {

/** The ids of the values that the vertex program hands to the fragment program, of this state only */
const int LodFadeContent = Ogre::RTShader::Parameter::SPC_CUSTOM_CONTENT_BEGIN + 2131;
const int TintContent = Ogre::RTShader::Parameter::SPC_CUSTOM_CONTENT_BEGIN + 2132;

/** The highest texture coordinate index: 8 sets */
const UInt32 MaxTexCoord = 7;

/** The type of Ogre's hardware skinning state */
const char* const HardwareSkinningType = "SGX_HardwareSkinning";

typedef CMaterialGraphCompiler TCompiler;

/** The first sub render state of a type in a render state; NULL when there is none */
const Ogre::RTShader::SubRenderState*
FindSubRenderState( const Ogre::RTShader::RenderState* renderState, const Ogre::String& type )
{
    if ( GUCEF_NULL == renderState )
        return GUCEF_NULL;
    const Ogre::RTShader::SubRenderStateList& states = renderState->getSubRenderStates();
    for ( size_t i=0; i<states.size(); ++i )
        if ( states[ i ]->getType() == type )
            return states[ i ];
    return GUCEF_NULL;
}

/** Reads "<name>=<v0> [v1 v2 v3]"; false for another form */
bool
ParseGraphParameter( const Ogre::String& text, Ogre::String& name, CTransformSubRenderState::TFloatVector& values )
{
    const size_t at = text.rfind( '=' );
    if ( Ogre::String::npos == at || 0 == at )
        return false;
    name = text.substr( 0, at );
    values.clear();
    const Ogre::StringVector parts = Ogre::StringUtil::split( text.substr( at + 1 ), " \t," );
    for ( size_t i=0; i<parts.size(); ++i )
    {
        Float32 value = 0.0f;
        if ( !Ogre::StringConverter::parse( parts[ i ], value ) )
            return false;
        values.push_back( value );
    }
    return !values.empty() && values.size() <= 4;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CTransformSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName = "GUCEF_Transform";
    return typeName;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CTransformSubRenderState::GetInstanceFadeName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gucefInstanceFade";
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CTransformSubRenderState::GetInstanceRandomName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gucefInstanceRandom";
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CTransformSubRenderState::GetWorldPositionName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gucefWorldPosition";
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CTransformSubRenderState::GetObjectToWorldName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gucefObjectToWorld";
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CTransformSubRenderState::GetNormalToWorldName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "gucefNormalToWorld";
    return name;
}

/*-------------------------------------------------------------------------*/

CTransformSubRenderState::CTransformSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_instanceTexCoord( 0 )
    , m_instanceDataTexCoord( 0 )
    , m_graph()
    , m_graphParameters()
    , m_graphObject( GUCEF_NULL )
    , m_textureUnits()
    , m_skinning( GUCEF_NULL )
    , m_graphUniforms()
    , m_objectToWorldUniform()
    , m_isGraphApplied( false )
    , m_windDisableDistance( 0.0f )
    , m_isLodDithered( false )
    , m_isSwaying( false )
    , m_isLit( false )
    , m_setsPointSize( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTransformSubRenderState::~CTransformSubRenderState()
{GUCEF_TRACE;

    DestroySkinning();
}

/*-------------------------------------------------------------------------*/

void
CTransformSubRenderState::DestroySkinning( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_skinning && GUCEF_NULL != Ogre::RTShader::ShaderGenerator::getSingletonPtr() )
        Ogre::RTShader::ShaderGenerator::getSingleton().destroySubRenderState( m_skinning );
    m_skinning = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CTransformSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CTransformSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    // the order of FFP_Transform: a state of this order replaces it in a render state
    return Ogre::RTShader::FFP_TRANSFORM;
}

/*-------------------------------------------------------------------------*/

void
CTransformSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CTransformSubRenderState& other = static_cast< const CTransformSubRenderState& >( rhs );
    m_instanceTexCoord = other.m_instanceTexCoord;
    m_instanceDataTexCoord = other.m_instanceDataTexCoord;
    m_graph = other.m_graph;
    m_graphParameters = other.m_graphParameters;
    m_windDisableDistance = other.m_windDisableDistance;
    m_isLodDithered = other.m_isLodDithered;
    m_isSwaying = other.m_isSwaying;
    m_isLit = other.m_isLit;
    m_setsPointSize = other.m_setsPointSize;
}

/*-------------------------------------------------------------------------*/

bool
CTransformSubRenderState::setParameter( const Ogre::String& name, const Ogre::String& value )
{GUCEF_TRACE;

    if ( name == "instanced" || name == "instance_data" )
    {
        UInt32 texCoord = 0;
        if ( !Ogre::StringConverter::parse( value, texCoord ) || texCoord > MaxTexCoord )
            return false;
        if ( name == "instanced" )
            m_instanceTexCoord = texCoord;
        else
            m_instanceDataTexCoord = texCoord;
        return true;
    }
    if ( name == "graph" )
    {
        m_graph = value;
        return true;
    }
    if ( name == "graph_param" )
    {
        Ogre::String parameterName;
        TFloatVector values;
        if ( !ParseGraphParameter( value, parameterName, values ) )
            return false;
        m_graphParameters[ parameterName ] = values;
        return true;
    }
    if ( name == "wind_disable" )
    {
        Float32 metres = 0.0f;
        if ( !Ogre::StringConverter::parse( value, metres ) || metres < 0.0f )
            return false;
        m_windDisableDistance = metres;
        return true;
    }
    if ( name == "lod_dither" )
    {
        bool isDithered = false;
        if ( !Ogre::StringConverter::parse( value, isDithered ) )
            return false;
        m_isLodDithered = isDithered;
        return true;
    }
    if ( name == "sway" )
    {
        bool isSwaying = false;
        if ( !Ogre::StringConverter::parse( value, isSwaying ) )
            return false;
        m_isSwaying = isSwaying;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTransformSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    m_isLit = srcPass->getLightingEnabled();
    m_setsPointSize = srcPass->getPointSize() != 1.0f || srcPass->isPointAttenuationEnabled();

    // the texture units by name, for the textures that a graph samples in the vertex stage
    m_textureUnits.clear();
    for ( unsigned short i=0; i<srcPass->getNumTextureUnitStates(); ++i )
        m_textureUnits[ srcPass->getTextureUnitState( i )->getName() ] = (UInt32) i;

    // takes over the hardware skinning that this state replaces in the render state
    DestroySkinning();
    if ( !IsInstanced() )
    {
        const Ogre::RTShader::SubRenderState* skinningTemplate = FindSkinningTemplate( srcPass, dstPass );
        if ( GUCEF_NULL != skinningTemplate )
        {
            m_skinning = Ogre::RTShader::ShaderGenerator::getSingleton().createSubRenderState( skinningTemplate->getType() );
            *m_skinning = *skinningTemplate;
            if ( !m_skinning->preAddToRenderState( renderState, srcPass, dstPass ) )
                DestroySkinning();
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const Ogre::RTShader::SubRenderState*
CTransformSubRenderState::FindSkinningTemplate( Ogre::Pass* srcPass, Ogre::Pass* dstPass ) const
{GUCEF_TRACE;

    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    if ( GUCEF_NULL == generator || GUCEF_NULL == dstPass || GUCEF_NULL == dstPass->getParent() )
        return GUCEF_NULL;
    const Ogre::String& scheme = dstPass->getParent()->getSchemeName();
    if ( !generator->hasRenderState( scheme ) )
        return GUCEF_NULL;
    // the custom render state of the pass comes after the scheme render state, so it is the one that counts
    const Ogre::Material* material = srcPass->getParent()->getParent();
    const Ogre::RTShader::SubRenderState* found = FindSubRenderState( generator->getRenderState( scheme, *material, srcPass->getIndex() ), HardwareSkinningType );
    if ( GUCEF_NULL == found )
        found = FindSubRenderState( generator->getRenderState( scheme ), HardwareSkinningType );
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CTransformSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    if ( GUCEF_NULL == programSet )
        return false;
    m_isGraphApplied = false;
    m_graphObject = GUCEF_NULL;
    m_graphUniforms.Clear();
    m_objectToWorldUniform.reset();
    if ( !m_graph.empty() )
    {
        CORE::CString problem;
        m_graphObject = COgreGlobal::Instance()->GetMaterialGraphLibrary().Get( m_graph, problem );
        if ( GUCEF_NULL == m_graphObject )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTransformSubRenderState: The material graph " << m_graph
                << " is not applied: " << problem );
        }
    }
    if ( GUCEF_NULL != m_skinning && !m_skinning->createCpuSubPrograms( programSet ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTransformSubRenderState: The hardware skinning of the pass could not be made" );
        return false;
    }
    const bool isMade = IsInstanced() ? CreateInstancedTransform( *programSet ) : CreatePlainTransform( *programSet );
    return isMade && CreatePointSize( *programSet );
}

/*-------------------------------------------------------------------------*/

bool
CTransformSubRenderState::CreatePlainTransform( Ogre::RTShader::ProgramSet& programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    Program* vsProgram = programSet.getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    if ( GUCEF_NULL == vsProgram )
        return false;
    Function* vsMain = vsProgram->getEntryPointFunction();
    UniformParameterPtr world = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_WORLD_MATRIX );
    UniformParameterPtr viewProj = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_VIEWPROJ_MATRIX );
    ParameterPtr positionIn = vsMain->resolveInputParameter( Parameter::SPC_POSITION_OBJECT_SPACE );
    ParameterPtr positionOut = vsMain->resolveOutputParameter( Parameter::SPC_POSITION_PROJECTIVE_SPACE );
    ParameterPtr worldPos = vsMain->resolveLocalParameter( Parameter::SPC_POSITION_WORLD_SPACE, Ogre::GCT_FLOAT4 );
    if ( !world || !viewProj || !positionIn || !positionOut || !worldPos )
        return false;

    vsProgram->addDependency( "GucefCommon" );
    vsProgram->addDependency( "GucefInstancing" );
    FunctionStageRef stage = vsMain->getStage( FFP_VS_TRANSFORM );

    const bool hasGraph = GUCEF_NULL != m_graphObject;
    UniformParameterPtr normalMatrix;
    ParameterPtr random, fade;
    // the object to world matrix of the graph: the world matrix, but with hardware skinning in world space that is the
    // matrix of the first bone, so the transform of the node of the entity comes as a uniform per object
    ParameterPtr objectToWorld = world;
    if ( hasGraph && GUCEF_NULL != m_skinning && !Ogre::MeshManager::getBonesUseObjectSpace() )
    {
        m_objectToWorldUniform = vsProgram->resolveParameter( Ogre::GCT_MATRIX_4X4, -1, (Ogre::uint16) Ogre::GPV_PER_OBJECT, "gucefMgObjectToWorld" );
        if ( !m_objectToWorldUniform )
            return false;
        objectToWorld = m_objectToWorldUniform;
    }
    if ( hasGraph )
    {
        normalMatrix = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_INVERSE_TRANSPOSE_WORLD_MATRIX );
        random = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT1, GetInstanceRandomName() );
        fade = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT1, GetInstanceFadeName() );
        FunctionStageRef first = vsMain->getStage( FFP_VS_TRANSFORM - 1 );
        first.assign( In( 0.0f ), Out( random ) );
        first.assign( In( 1.0f ), Out( fade ) );
        if ( m_graphObject->outputs.end() != m_graphObject->outputs.find( "positionOS" ) )
        {
            // the graph output replaces the position in the space of the mesh, before the skinning
            ParameterPtr unskinnedWorld = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefGraphUnskinnedWorld" );
            ParameterPtr positionOS = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefGraphPositionOS" );
            first.callFunction( "GUCEF_ObjectToWorld", In( objectToWorld ), In( positionIn ), Out( unskinnedWorld ) );
            if ( !CompileGraphOutput( programSet, (Int32) TCompiler::VERTEX_OUTPUT_POSITION_OS, FFP_VS_TRANSFORM - 1, unskinnedWorld, objectToWorld,
                                      normalMatrix, random, fade, positionOS ) )
                return false;
            first.assign( In( positionOS ), Out( positionIn ).xyz() );
        }
    }

    stage.callFunction( "GUCEF_ObjectToWorld", In( world ), In( positionIn ), Out( worldPos ) );
    if ( hasGraph )
    {
        if ( m_graphObject->outputs.end() != m_graphObject->outputs.find( "worldPositionOffset" ) )
        {
            ParameterPtr offset = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefGraphOffset" );
            ParameterPtr pivot = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefGraphPivot" );
            ParameterPtr factor = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefGraphWindFactor" );
            UniformParameterPtr camera = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_LOD_CAMERA_POSITION );
            UniformParameterPtr inverseWorld = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_INVERSE_WORLD_MATRIX );
            if ( !offset || !pivot || !factor || !camera || !inverseWorld )
                return false;
            if ( !CompileGraphOutput( programSet, (Int32) TCompiler::VERTEX_OUTPUT_WORLD_POSITION_OFFSET, FFP_VS_TRANSFORM, worldPos, objectToWorld,
                                      normalMatrix, random, fade, offset ) )
                return false;
            stage.callBuiltin( "GUCEF_MG_Translation", In( objectToWorld ), Out( pivot ) );
            stage.callBuiltin( "GUCEF_MG_WindFactor", { In( pivot ), In( camera ).xyz(), In( m_windDisableDistance ), Out( factor ) } );
            stage.callFunction( "GUCEF_MG_ApplyOffset", { In( offset ), In( factor ), InOut( worldPos ) } );
            // the moved vertex in the space of the mesh for the states after this one, as Ogre's hardware skinning does
            stage.callBuiltin( "mul", inverseWorld, worldPos, positionIn );
        }
        ParameterPtr published = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT4, GetWorldPositionName() );
        stage.assign( In( worldPos ), Out( published ) );
        ParameterPtr publishedMatrix = vsMain->resolveLocalParameter( Ogre::GCT_MATRIX_4X4, GetObjectToWorldName() );
        ParameterPtr publishedNormalMatrix = vsMain->resolveLocalParameter( Ogre::GCT_MATRIX_4X4, GetNormalToWorldName() );
        stage.assign( In( objectToWorld ), Out( publishedMatrix ) );
        stage.assign( In( normalMatrix ), Out( publishedNormalMatrix ) );
        m_graphUniforms.Resolve( *m_graphObject, *vsProgram );
        m_isGraphApplied = true;
    }
    stage.callBuiltin( "mul", viewProj, worldPos, positionOut );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTransformSubRenderState::CreateInstancedTransform( Ogre::RTShader::ProgramSet& programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    ShaderGenerator& generator = ShaderGenerator::getSingleton();
    if ( generator.getTargetLanguage() == "glsles" && !Ogre::GpuProgramManager::getSingleton().isSyntaxSupported( "glsl300es" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTransformSubRenderState: Instanced drawing needs GLSL ES 3.0, the render system has an older version" );
        return false;
    }
    Program* vsProgram = programSet.getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet.getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == vsProgram || GUCEF_NULL == psProgram )
        return false;
    Function* vsMain = vsProgram->getEntryPointFunction();
    Function* psMain = psProgram->getEntryPointFunction();

    vsProgram->setInstancingIncluded( true );
    // prevents software skinning, which instancing does not support
    vsProgram->setSkeletalAnimationIncluded( true );
    if ( generator.getTargetLanguage() == "hlsl" )
    {
        // row major matrices, so the 3x4 matrix of the texture coordinates reads as in GLSL
        vsProgram->setUseColumnMajorMatrices( false );
    }
    vsProgram->addDependency( "GucefCommon" );
    vsProgram->addDependency( "GucefInstancing" );

    UniformParameterPtr wvp = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_WORLDVIEWPROJ_MATRIX );
    UniformParameterPtr camera = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_LOD_CAMERA_POSITION );
    UniformParameterPtr range = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_CUSTOM, (Ogre::uint32) RangeParameterIndex );
    UniformParameterPtr lodRange = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_CUSTOM, (Ogre::uint32) LodParameterIndex );
    ParameterPtr matrix = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + (int) m_instanceTexCoord, Ogre::GCT_MATRIX_3X4 );
    ParameterPtr positionIn = vsMain->resolveInputParameter( Parameter::SPC_POSITION_OBJECT_SPACE );
    ParameterPtr positionOut = vsMain->resolveOutputParameter( Parameter::SPC_POSITION_PROJECTIVE_SPACE );
    ParameterPtr fade = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT1, GetInstanceFadeName() );
    ParameterPtr random = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT1, GetInstanceRandomName() );
    ParameterPtr lodFade = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefInstanceLodFade" );
    if ( !wvp || !camera || !range || !lodRange || !matrix || !positionIn || !positionOut || !fade || !random || !lodFade )
        return false;

    FunctionStageRef stage = vsMain->getStage( FFP_VS_TRANSFORM );
    const bool hasGraph = GUCEF_NULL != m_graphObject;
    ParameterPtr objectToWorld;
    if ( hasGraph )
    {
        FunctionStageRef first = vsMain->getStage( FFP_VS_TRANSFORM - 1 );
        objectToWorld = vsMain->resolveLocalParameter( Ogre::GCT_MATRIX_4X4, "gucefGraphObjectToWorld" );
        first.callFunction( "GUCEF_InstanceToMatrix", In( matrix ), Out( objectToWorld ) );
        if ( m_graphObject->outputs.end() != m_graphObject->outputs.find( "positionOS" ) )
        {
            // the graph output replaces the position in the space of the mesh; the instance values are not known yet
            ParameterPtr meshWorld = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefGraphUnskinnedWorld" );
            ParameterPtr positionOS = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefGraphPositionOS" );
            ParameterPtr noRandom = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefGraphNoRandom" );
            ParameterPtr noFade = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefGraphNoFade" );
            first.assign( In( 0.0f ), Out( noRandom ) );
            first.assign( In( 1.0f ), Out( noFade ) );
            first.callFunction( "GUCEF_ObjectToWorld", In( objectToWorld ), In( positionIn ), Out( meshWorld ) );
            if ( !CompileGraphOutput( programSet, (Int32) TCompiler::VERTEX_OUTPUT_POSITION_OS, FFP_VS_TRANSFORM - 1, meshWorld, objectToWorld,
                                      objectToWorld, noRandom, noFade, positionOS ) )
                return false;
            first.assign( In( positionOS ), Out( positionIn ).xyz() );
        }
    }
    stage.callFunction( "GUCEF_InstanceTransform", { In( matrix ), InOut( positionIn ) } );
    if ( m_isLit )
    {
        ParameterPtr normal = vsMain->resolveInputParameter( Parameter::SPC_NORMAL_OBJECT_SPACE );
        if ( !normal )
            return false;
        stage.callFunction( "GUCEF_InstanceTransformNormal", { In( matrix ), InOut( normal ) } );
    }
    if ( m_isSwaying )
    {
        UniformParameterPtr swayShape = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_CUSTOM, (Ogre::uint32) SwayShapeParameterIndex );
        UniformParameterPtr swayWind = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_CUSTOM, (Ogre::uint32) SwayWindParameterIndex );
        if ( !swayShape || !swayWind )
            return false;
        stage.callFunction( "GUCEF_InstanceSway", { In( matrix ), In( camera ).xyz(), In( swayShape ), In( swayWind ), InOut( positionIn ) } );
    }
    if ( !hasGraph )
    {
        stage.callFunction( "GUCEF_InstanceCull", { In( matrix ), In( camera ).xyz(), In( range ), In( lodRange ),
                                                    InOut( positionIn ), Out( fade ), Out( lodFade ), Out( random ) } );
    }
    else
    {
        ParameterPtr visible = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefInstanceVisible" );
        stage.callFunction( "GUCEF_InstanceVisibility", { In( matrix ), In( camera ).xyz(), In( range ), In( lodRange ),
                                                          Out( visible ), Out( fade ), Out( lodFade ), Out( random ) } );
        if ( m_graphObject->outputs.end() != m_graphObject->outputs.find( "worldPositionOffset" ) )
        {
            ParameterPtr offset = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefGraphOffset" );
            ParameterPtr pivot = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefGraphPivot" );
            ParameterPtr factor = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefGraphWindFactor" );
            // the normal of a lit pass is in the world already
            ParameterPtr normalMatrix;
            if ( !m_isLit )
                normalMatrix = objectToWorld;
            if ( !CompileGraphOutput( programSet, (Int32) TCompiler::VERTEX_OUTPUT_WORLD_POSITION_OFFSET, FFP_VS_TRANSFORM, positionIn, objectToWorld,
                                      normalMatrix, random, fade, offset ) )
                return false;
            stage.callBuiltin( "GUCEF_MG_Translation", In( objectToWorld ), Out( pivot ) );
            stage.callBuiltin( "GUCEF_MG_WindFactor", { In( pivot ), In( camera ).xyz(), In( m_windDisableDistance ), Out( factor ) } );
            stage.callFunction( "GUCEF_MG_ApplyOffset", { In( offset ), In( factor ), InOut( positionIn ) } );
        }
        ParameterPtr published = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT4, GetWorldPositionName() );
        stage.assign( In( positionIn ), Out( published ) );
        // the normal input of a lit pass is in the world already (GUCEF_InstanceTransformNormal)
        ParameterPtr publishedMatrix = vsMain->resolveLocalParameter( Ogre::GCT_MATRIX_4X4, GetObjectToWorldName() );
        ParameterPtr publishedNormalMatrix = vsMain->resolveLocalParameter( Ogre::GCT_MATRIX_4X4, GetNormalToWorldName() );
        stage.assign( In( objectToWorld ), Out( publishedMatrix ) );
        vsProgram->addDependency( "GucefMaterialGraph" );
        if ( m_isLit )
            stage.callBuiltin( "GUCEF_MG_IdentityMatrix", In( 1.0f ), Out( publishedNormalMatrix ) );
        else
            stage.assign( In( objectToWorld ), Out( publishedNormalMatrix ) );
        stage.callFunction( "GUCEF_InstanceCollapse", { In( visible ), InOut( positionIn ) } );
        m_graphUniforms.Resolve( *m_graphObject, *vsProgram );
        m_isGraphApplied = true;
    }
    // the world matrix of an instanced renderable is the identity: the world view projection is the view projection
    stage.callBuiltin( "mul", wvp, positionIn, positionOut );

    if ( 0 < m_instanceDataTexCoord )
    {
        ParameterPtr data = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + (int) m_instanceDataTexCoord, Ogre::GCT_FLOAT4 );
        ParameterPtr vsOutTint = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, TintContent, Ogre::GCT_FLOAT3 );
        if ( !data || !vsOutTint )
            return false;
        stage.callFunction( "GUCEF_InstanceData", { In( data ), InOut( random ), Out( vsOutTint ) } );
        ParameterPtr tint = psMain->resolveInputParameter( vsOutTint );
        ParameterPtr colour = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
        if ( !tint || !colour )
            return false;
        psProgram->addDependency( "GucefCommon" );
        psProgram->addDependency( "GucefInstancing" );
        psMain->getStage( FFP_PS_COLOUR_END + 1 ).callFunction( "GUCEF_InstanceTint", { In( tint ), InOut( colour ) } );
    }

    if ( m_isLodDithered )
    {
        ParameterPtr vsOutLodFade = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, LodFadeContent, Ogre::GCT_FLOAT1 );
        if ( !vsOutLodFade )
            return false;
        stage.assign( In( lodFade ), Out( vsOutLodFade ) );
        ParameterPtr fragmentLodFade = psMain->resolveInputParameter( vsOutLodFade );
        ParameterPtr fragCoord = psMain->resolveInputParameter( positionOut );
        if ( !fragmentLodFade || !fragCoord )
            return false;
        psProgram->addDependency( "GucefCommon" );
        psProgram->addDependency( "GucefInstancing" );
        psMain->getStage( FFP_PS_PRE_PROCESS + 1 ).callFunction( "GUCEF_LodDither", { In( fragCoord ).xy(), In( fragmentLodFade ) } );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTransformSubRenderState::CreatePointSize( Ogre::RTShader::ProgramSet& programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    // as FFP_Transform: the size of point sprites from the eye space depth; Direct3D 11 has no point size
    if ( !m_setsPointSize || ShaderGenerator::getSingleton().getTargetLanguage() == "hlsl" )
        return true;
    Program* vsProgram = programSet.getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Function* vsMain = vsProgram->getEntryPointFunction();
    UniformParameterPtr pointParams = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_POINT_PARAMS );
    ParameterPtr positionOut = vsMain->resolveOutputParameter( Parameter::SPC_POSITION_PROJECTIVE_SPACE );
    ParameterPtr pointSize = vsMain->resolveOutputParameter( Parameter::SPC_POINTSPRITE_SIZE );
    if ( !pointParams || !positionOut || !pointSize )
        return false;
    vsProgram->addDependency( "FFPLib_Transform" );
    vsMain->getStage( FFP_VS_TRANSFORM ).callFunction( "FFP_DerivePointSize", pointParams, In( positionOut ).w(), pointSize );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTransformSubRenderState::SetInstanceTexCoord( UInt32 texCoord )
{GUCEF_TRACE;

    m_instanceTexCoord = texCoord <= MaxTexCoord ? texCoord : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTransformSubRenderState::GetInstanceTexCoord( void ) const
{GUCEF_TRACE;

    return m_instanceTexCoord;
}

/*-------------------------------------------------------------------------*/

bool
CTransformSubRenderState::IsInstanced( void ) const
{GUCEF_TRACE;

    return 0 < m_instanceTexCoord;
}

/*-------------------------------------------------------------------------*/

void
CTransformSubRenderState::SetInstanceDataTexCoord( UInt32 texCoord )
{GUCEF_TRACE;

    m_instanceDataTexCoord = texCoord <= MaxTexCoord ? texCoord : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CTransformSubRenderState::GetInstanceDataTexCoord( void ) const
{GUCEF_TRACE;

    return m_instanceDataTexCoord;
}

/*-------------------------------------------------------------------------*/

void
CTransformSubRenderState::SetGraph( const Ogre::String& graph )
{GUCEF_TRACE;

    m_graph = graph;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CTransformSubRenderState::GetGraph( void ) const
{GUCEF_TRACE;

    return m_graph;
}

/*-------------------------------------------------------------------------*/

void
CTransformSubRenderState::SetWindDisableDistance( Float32 metres )
{GUCEF_TRACE;

    m_windDisableDistance = metres > 0.0f ? metres : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CTransformSubRenderState::GetWindDisableDistance( void ) const
{GUCEF_TRACE;

    return m_windDisableDistance;
}

/*-------------------------------------------------------------------------*/

void
CTransformSubRenderState::SetLodDither( bool isDithered )
{GUCEF_TRACE;

    m_isLodDithered = isDithered;
}

/*-------------------------------------------------------------------------*/

bool
CTransformSubRenderState::IsLodDithered( void ) const
{GUCEF_TRACE;

    return m_isLodDithered;
}

/*-------------------------------------------------------------------------*/

void
CTransformSubRenderState::SetSway( bool isSwaying )
{GUCEF_TRACE;

    m_isSwaying = isSwaying;
}

/*-------------------------------------------------------------------------*/

bool
CTransformSubRenderState::IsSwaying( void ) const
{GUCEF_TRACE;

    return m_isSwaying;
}

/*-------------------------------------------------------------------------*/

bool
CTransformSubRenderState::CompileGraphOutput( Ogre::RTShader::ProgramSet& programSet, Int32 output, int stage, const Ogre::RTShader::ParameterPtr& worldPosition,
                                              const Ogre::RTShader::ParameterPtr& objectToWorld, const Ogre::RTShader::ParameterPtr& normalMatrix,
                                              const Ogre::RTShader::ParameterPtr& random, const Ogre::RTShader::ParameterPtr& fade, Ogre::RTShader::ParameterPtr out )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    Program* vsProgram = programSet.getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Function* vsMain = vsProgram->getEntryPointFunction();
    const TCompiler::EVertexOutput vertexOutput = (TCompiler::EVertexOutput) output;
    UInt32 needs = 0;
    CORE::CString::StringSet textures;
    CORE::CString problem;
    if ( !TCompiler::GetVertexStageNeeds( *m_graphObject, vertexOutput, needs, textures, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTransformSubRenderState: The material graph " << m_graph << " is not applied: " << problem );
        return false;
    }

    FunctionStageRef code = vsMain->getStage( stage );
    TCompiler::TInputMap inputs;
    inputs[ TCompiler::VERTEX_INPUT_WORLD_POSITION ] = worldPosition;
    inputs[ TCompiler::VERTEX_INPUT_OBJECT_TO_WORLD ] = objectToWorld;
    inputs[ TCompiler::VERTEX_INPUT_INSTANCE_RANDOM ] = random;
    inputs[ TCompiler::VERTEX_INPUT_INSTANCE_FADE ] = fade;
    if ( 0 != ( needs & ( 1u << TCompiler::VERTEX_INPUT_NORMAL_WS ) ) )
    {
        ParameterPtr normal = vsMain->resolveInputParameter( Parameter::SPC_NORMAL_OBJECT_SPACE );
        if ( !normal )
            return false;
        if ( normalMatrix )
        {
            ParameterPtr normalWorld = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefGraphNormal" + Ogre::StringConverter::toString( stage ) );
            code.callBuiltin( "GUCEF_MG_TransformDirection", In( normalMatrix ), In( normal ), Out( normalWorld ) );
            normal = normalWorld;
        }
        inputs[ TCompiler::VERTEX_INPUT_NORMAL_WS ] = normal;
    }
    if ( 0 != ( needs & ( 1u << TCompiler::VERTEX_INPUT_TANGENT_WS ) ) )
    {
        ParameterPtr tangent = vsMain->resolveInputParameter( Parameter::SPC_TANGENT_OBJECT_SPACE );
        ParameterPtr tangentWorld = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefGraphTangent" + Ogre::StringConverter::toString( stage ) );
        if ( !tangent || !tangentWorld )
            return false;
        code.callBuiltin( "GUCEF_MG_TransformDirection", In( objectToWorld ), In( tangent ).xyz(), Out( tangentWorld ) );
        inputs[ TCompiler::VERTEX_INPUT_TANGENT_WS ] = tangentWorld;
    }
    if ( 0 != ( needs & ( ( 1u << TCompiler::VERTEX_INPUT_OBJECT_BOUNDS ) | ( 1u << TCompiler::VERTEX_INPUT_OBJECT_SIZE ) ) ) )
    {
        // per renderable values: the variability makes the render system upload them for every object
        UniformParameterPtr bounds, size;
        m_graphUniforms.ResolveBounds( *vsProgram, bounds, size );
        inputs[ TCompiler::VERTEX_INPUT_OBJECT_BOUNDS ] = bounds;
        inputs[ TCompiler::VERTEX_INPUT_OBJECT_SIZE ] = size;
    }
    const Ogre::String prefix = TCompiler::VERTEX_OUTPUT_POSITION_OS == vertexOutput ? "gucefMgP" : "gucefMgW";
    if ( !TCompiler::CompileVertexStage( *m_graphObject, vertexOutput, *vsProgram, *vsMain, stage, inputs, m_textureUnits, prefix, out, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTransformSubRenderState: The material graph " << m_graph << " is not applied: " << problem );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTransformSubRenderState::updateGpuProgramsParams( Ogre::Renderable* rend, const Ogre::Pass* pass, const Ogre::AutoParamDataSource* source, const Ogre::LightList* lightList )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_skinning )
        m_skinning->updateGpuProgramsParams( rend, pass, source, lightList );
    if ( !m_isGraphApplied || GUCEF_NULL == m_graphObject )
        return;

    // the transform of the node of a skinned entity (the world matrix is that of a bone)
    if ( m_objectToWorldUniform && GUCEF_NULL != rend )
    {
        const Ogre::SubEntity* subEntity = dynamic_cast< const Ogre::SubEntity* >( rend );
        if ( GUCEF_NULL != subEntity )
            m_objectToWorldUniform->setGpuParameter( (const Ogre::Matrix4&) subEntity->getParent()->_getParentNodeFullTransform() );
        else
        {
            // another renderable: its first world transform
            GUCEF::vector< Ogre::Matrix4 > transforms( rend->getNumWorldTransforms() > 0 ? rend->getNumWorldTransforms() : 1, Ogre::Matrix4::IDENTITY );
            rend->getWorldTransforms( &transforms[ 0 ] );
            m_objectToWorldUniform->setGpuParameter( transforms[ 0 ] );
        }
    }

    m_graphUniforms.Update( *m_graphObject, m_graphParameters, rend, (Float32) CExposureSubRenderState::GetSharedExposure() );
}

/*-------------------------------------------------------------------------*/

void
CTransformSubRenderState::SetGraphParameter( const Ogre::String& name, const TFloatVector& values )
{GUCEF_TRACE;

    if ( values.empty() )
        m_graphParameters.erase( name );
    else
        m_graphParameters[ name ] = values;
}

/*-------------------------------------------------------------------------*/

const CTransformSubRenderState::TGraphParameterMap&
CTransformSubRenderState::GetGraphParameters( void ) const
{GUCEF_TRACE;

    return m_graphParameters;
}

/*-------------------------------------------------------------------------*/

bool
CTransformSubRenderState::IsGraphApplied( void ) const
{GUCEF_TRACE;

    return m_isGraphApplied;
}

/*-------------------------------------------------------------------------*/

bool
CTransformSubRenderState::IsSkinningTakenOver( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_skinning;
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
