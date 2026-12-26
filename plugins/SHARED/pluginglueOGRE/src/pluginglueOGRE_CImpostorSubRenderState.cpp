/*
 *  pluginglueOGRE: The sub render state that draws an impostor from its atlas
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
#include "OgreShaderGenerator.h"
#include "OgreShaderFFPRenderState.h"
#include "OgreShaderProgramSet.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"
#include "OgreShaderRenderState.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#include "pluginglueOGRE_CTransformSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */

#include "pluginglueOGRE_CImpostorSubRenderState.h"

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

/** The varyings of the state: the point of the square and the camera in the space of the mesh, the normal matrix columns */
const int PointContent = Ogre::RTShader::Parameter::SPC_CUSTOM_CONTENT_BEGIN + 2180;
const int CameraContent = Ogre::RTShader::Parameter::SPC_CUSTOM_CONTENT_BEGIN + 2181;
const int NormalColumnContent = Ogre::RTShader::Parameter::SPC_CUSTOM_CONTENT_BEGIN + 2182;

/** A texture unit of 'pass' for the texture 'name': clamped, trilinear (the program selects the level, see GUCEF_Impostor_Level) */
void
AddUnit( Ogre::Pass& pass, const CORE::CString& name, bool isGamma )
{GUCEF_TRACE;

    Ogre::SamplerPtr sampler = Ogre::TextureManager::getSingleton().createSampler();
    sampler->setAddressingMode( Ogre::TAM_CLAMP );
    sampler->setFiltering( Ogre::FO_LINEAR, Ogre::FO_LINEAR, Ogre::FO_LINEAR );
    Ogre::TextureUnitState* unit = pass.createTextureUnitState();
    unit->setTextureName( name.C_String() );
    unit->setHardwareGammaEnabled( isGamma );
    unit->setSampler( sampler );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CImpostorSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName( "GUCEF_Impostor" );
    return typeName;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorSubRenderState::IsUnavailableParameter( const Ogre::String& name )
{GUCEF_TRACE;

    return "depth_offset" == name;
}

/*-------------------------------------------------------------------------*/

CImpostorSubRenderState::CImpostorSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_definition()
    , m_definitionResource()
    , m_isLit( false )
    , m_instanceTexCoord( 0 )
    , m_firstUnit( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CImpostorSubRenderState::~CImpostorSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CImpostorSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CImpostorSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    // after the texturing of Ogre took the texture units of the pass; the code goes into earlier stages of the programs
    return Ogre::RTShader::FFP_TEXTURING + 2;
}

/*-------------------------------------------------------------------------*/

void
CImpostorSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CImpostorSubRenderState& other = static_cast< const CImpostorSubRenderState& >( rhs );
    m_definition = other.m_definition;
    m_definitionResource = other.m_definitionResource;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorSubRenderState::setParameter( const Ogre::String& name, const Ogre::String& value )
{GUCEF_TRACE;

    if ( IsUnavailableParameter( name ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CImpostorSubRenderState: The parameter " << name << " is not available: the depth of the "
                         "normal/depth atlas is not written as the pixel depth" );
        return false;
    }
    if ( "definition" == name )
    {
        CORE::CDataNode document;
        CORE::CString problem;
        SFX::CImpostorDefinition definition;
        if ( !CMaterialGraphLibrary::LoadDocument( value, CORE::CString(), document, problem ) ||
             !definition.Deserialize( document, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CImpostorSubRenderState: The impostor definition " << value << " is refused: " << problem );
            return false;
        }
        m_definition = definition;
        m_definitionResource = value;
        return true;
    }
    if ( "frames" == name )
    {
        int frames = 0;
        if ( !Ogre::StringConverter::parse( value, frames ) || frames < 1 )
            return false;
        m_definition.SetFramesPerSide( (UInt32) frames );
        return true;
    }
    if ( "mapping" == name )
    {
        SFX::CImpostorMath::TMapping mapping = SFX::CImpostorMath::MAPPING_HEMI_OCTAHEDRAL;
        if ( !SFX::CImpostorMath::ParseMapping( value, mapping ) )
            return false;
        m_definition.SetMapping( mapping );
        return true;
    }
    if ( "centre" == name )
    {
        Ogre::Vector3 centre;
        if ( !Ogre::StringConverter::parse( value, centre ) )
            return false;
        m_definition.SetCentre( SFX::CImpostorMath::TVector3( centre.x, centre.y, centre.z ) );
        return true;
    }
    if ( "radius" == name )
    {
        Ogre::Real radius = 0;
        if ( !Ogre::StringConverter::parse( value, radius ) || !( radius > 0 ) )
            return false;
        m_definition.SetRadius( (Float32) radius );
        return true;
    }
    if ( "cutoff" == name )
    {
        Ogre::Real cutoff = 0;
        if ( !Ogre::StringConverter::parse( value, cutoff ) || cutoff < 0 || cutoff > 1 )
            return false;
        m_definition.SetAlphaCutoff( (Float32) cutoff );
        return true;
    }
    if ( "albedo" == name )
    {
        if ( value.empty() )
            return false;
        m_definition.SetAlbedoAlphaTexture( value );
        return true;
    }
    if ( "normal" == name )
    {
        m_definition.SetNormalDepthTexture( value );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    m_isLit = false;
    m_instanceTexCoord = 0;
    m_firstUnit = -1;
    if ( GUCEF_NULL == renderState || GUCEF_NULL == srcPass || GUCEF_NULL == dstPass )
        return false;
    CORE::CString problem;
    if ( !m_definition.IsValid( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CImpostorSubRenderState: The pass " << srcPass->getName() << " is made without the impostor: " << problem );
        return false;
    }
    if ( srcPass->getLightingEnabled() )
    {
        if ( GUCEF_NULL != renderState->getSubRenderState( CPbrLightingSubRenderState::GetTypeName() ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CImpostorSubRenderState: The pass " << srcPass->getName() << " is made without the impostor: "
                             "GucefPbrLighting does not take the normal of the impostor" );
            return false;
        }
        if ( GUCEF_NULL == renderState->getSubRenderState( Ogre::RTShader::SRS_PER_PIXEL_LIGHTING ) &&
             GUCEF_NULL == renderState->getSubRenderState( Ogre::RTShader::SRS_COOK_TORRANCE_LIGHTING ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CImpostorSubRenderState: The pass " << srcPass->getName() << " is made without the impostor: "
                             "a lit impostor needs per pixel or Cook Torrance lighting (the normal comes from the atlas per pixel)" );
            return false;
        }
        if ( m_definition.GetNormalDepthTexture().IsNULLOrEmpty() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CImpostorSubRenderState: The pass " << srcPass->getName() << " is made without the impostor: "
                             "it is lit and has no normal atlas" );
            return false;
        }
        m_isLit = true;
    }
    const CTransformSubRenderState* transform = static_cast< const CTransformSubRenderState* >( renderState->getSubRenderState( CTransformSubRenderState::GetTypeName() ) );
    if ( GUCEF_NULL != transform && transform->IsInstanced() )
        m_instanceTexCoord = transform->GetInstanceTexCoord();

    m_firstUnit = (Int32) dstPass->getNumTextureUnitStates();
    // the Cook Torrance lighting works with linear colours and encodes its result, the others take the colours as they are
    AddUnit( *dstPass, m_definition.GetAlbedoAlphaTexture(), m_isLit && GUCEF_NULL != renderState->getSubRenderState( Ogre::RTShader::SRS_COOK_TORRANCE_LIGHTING ) );
    if ( m_isLit )
        AddUnit( *dstPass, m_definition.GetNormalDepthTexture(), false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet || m_firstUnit < 0 )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == vsProgram || GUCEF_NULL == psProgram )
        return false;
    Function* vsMain = vsProgram->getMain();
    Function* psMain = psProgram->getMain();

    const SFX::CImpostorMath::TVector3& centre = m_definition.GetCentre();
    const Ogre::Vector4 params( centre.x, centre.y, centre.z, m_definition.GetRadius() );
    const Float32 texelsPerUnit = (Float32) m_definition.GetAtlasSize() / ( 2.0f * m_definition.GetRadius() * (Float32) m_definition.GetFramesPerSide() );
    const Ogre::Vector4 frames( (Ogre::Real) m_definition.GetFramesPerSide(), (Ogre::Real) m_definition.GetMapping(), m_definition.GetAlphaCutoff(), texelsPerUnit );

    // vertex program: the object to world matrix, the camera, the square facing it in place of the quad
    if ( 0 < m_instanceTexCoord )
    {
        vsProgram->addDependency( "GucefCommon" );
        vsProgram->addDependency( "GucefInstancing" );
    }
    vsProgram->addDependency( "GucefImpostor" );
    ParameterPtr world;
    FunctionStageRef vs = vsMain->getStage( FFP_VS_TRANSFORM - 2 );
    if ( 0 < m_instanceTexCoord )
    {
        ParameterPtr matrix = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + (int) m_instanceTexCoord, Ogre::GCT_MATRIX_3X4 );
        world = vsMain->resolveLocalParameter( Ogre::GCT_MATRIX_4X4, "gucefImpostorWorld" );
        if ( !matrix || !world )
            return false;
        vs.callFunction( "GUCEF_InstanceToMatrix", In( matrix ), Out( world ) );
    }
    else
    {
        world = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_WORLD_MATRIX );
    }
    UniformParameterPtr camera = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_CAMERA_POSITION );
    ParameterPtr uv = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0, Ogre::GCT_FLOAT2 );
    ParameterPtr position = vsMain->getLocalParameter( Parameter::SPC_POSITION_OBJECT_SPACE );
    if ( !position )
        position = vsMain->resolveInputParameter( Parameter::SPC_POSITION_OBJECT_SPACE );
    ParameterPtr vsPoint = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, (Parameter::Content) PointContent, Ogre::GCT_FLOAT3 );
    ParameterPtr vsCamera = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, (Parameter::Content) CameraContent, Ogre::GCT_FLOAT3 );
    if ( !world || !camera || !uv || !position || !vsPoint || !vsCamera )
        return false;
    vs.callFunction( "GUCEF_Impostor_Billboard", { In( world ), In( camera ).xyz(), In( params ), In( uv ), InOut( position ), Out( vsPoint ), Out( vsCamera ) } );

    // fragment program: the blended frames
    psProgram->addDependency( "GucefImpostor" );
    ParameterPtr psPoint = psMain->resolveInputParameter( vsPoint );
    ParameterPtr psCamera = psMain->resolveInputParameter( vsCamera );
    UniformParameterPtr albedoAtlas = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefImpostorAlbedo", m_firstUnit );
    ParameterPtr colour = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefImpostorColour" );
    ParameterPtr diffuse = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    if ( !psPoint || !psCamera || !albedoAtlas || !colour || !diffuse )
        return false;
    FunctionStageRef ps = psMain->getStage( FFP_PS_PRE_PROCESS + 1 );
    if ( m_isLit )
    {
        UniformParameterPtr normalAtlas = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefImpostorNormal", m_firstUnit + 1 );
        ParameterPtr normalOS = psMain->resolveLocalParameter( Ogre::GCT_FLOAT3, "gucefImpostorNormalOS" );
        ParameterPtr viewNormal = psMain->getLocalParameter( Parameter::SPC_NORMAL_VIEW_SPACE );
        if ( !viewNormal )
            viewNormal = psMain->getInputParameter( Parameter::SPC_NORMAL_VIEW_SPACE );
        UniformParameterPtr view = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_VIEW_MATRIX );
        if ( !normalAtlas || !normalOS || !view )
            return false;
        if ( !viewNormal )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CImpostorSubRenderState: The lighting of the pass has no per pixel normal to replace" );
            return false;
        }
        ParameterPtr vsColumns[ 3 ];
        ParameterPtr psColumns[ 3 ];
        for ( UInt32 c=0; c<3; ++c )
        {
            vsColumns[ c ] = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, (Parameter::Content) ( NormalColumnContent + (int) c ), Ogre::GCT_FLOAT3 );
            if ( !vsColumns[ c ] )
                return false;
            psColumns[ c ] = psMain->resolveInputParameter( vsColumns[ c ] );
            if ( !psColumns[ c ] )
                return false;
        }
        vs.callFunction( "GUCEF_Impostor_NormalMatrix", { In( world ), In( view ), Out( vsColumns[ 0 ] ), Out( vsColumns[ 1 ] ), Out( vsColumns[ 2 ] ) } );
        ps.callFunction( "GUCEF_Impostor_AlbedoNormal", { In( albedoAtlas ), In( normalAtlas ), In( params ), In( frames ), In( psPoint ), In( psCamera ),
                                                          Out( colour ), Out( normalOS ) } );
        psMain->getStage( FFP_PS_PRE_PROCESS + 2 ).callFunction( "GUCEF_Impostor_ViewNormal", { In( normalOS ), In( psColumns[ 0 ] ), In( psColumns[ 1 ] ),
                                                                                                In( psColumns[ 2 ] ), InOut( viewNormal ) } );
    }
    else
    {
        ps.callFunction( "GUCEF_Impostor_Albedo", { In( albedoAtlas ), In( params ), In( frames ), In( psPoint ), In( psCamera ), Out( colour ) } );
    }
    psMain->getStage( FFP_PS_TEXTURING + 1 ).callFunction( "GUCEF_Impostor_Apply", { In( colour ), In( frames ), InOut( diffuse ) } );
    return true;
}

/*-------------------------------------------------------------------------*/

const SFX::CImpostorDefinition&
CImpostorSubRenderState::GetDefinition( void ) const
{GUCEF_TRACE;

    return m_definition;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CImpostorSubRenderState::GetDefinitionResource( void ) const
{GUCEF_TRACE;

    return m_definitionResource;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorSubRenderState::IsLit( void ) const
{GUCEF_TRACE;

    return m_isLit;
}

/*-------------------------------------------------------------------------*/

bool
CImpostorSubRenderState::IsInstanced( void ) const
{GUCEF_TRACE;

    return 0 < m_instanceTexCoord;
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
