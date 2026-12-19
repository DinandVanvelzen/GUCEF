/*
 *  pluginglueOGRE: The sub render state that skins a mesh with up to 16 influences per vertex on the GPU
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
#include "OgreMaterialManager.h"
#include "OgreTextureUnitState.h"
#include "OgreTextureManager.h"
#include "OgreStringConverter.h"
#include "OgreRenderable.h"
#include "OgreUserObjectBindings.h"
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#include "pluginglueOGRE_CTransformSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKINNINGPALETTETEXTURE_H
#include "pluginglueOGRE_CSkinningPaletteTexture.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKINNINGPALETTETEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKINNINGPALETTETEXTURE_H ? */

#include "pluginglueOGRE_CGucefSkinningSubRenderState.h"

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

const Ogre::String&
CGucefSkinningSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName( "GUCEF_Skinning" );
    return typeName;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CGucefSkinningSubRenderState::GetPaletteBaseKey( void )
{GUCEF_TRACE;

    static const Ogre::String key( "GucefSkinningPaletteBase" );
    return key;
}

/*-------------------------------------------------------------------------*/

void
CGucefSkinningSubRenderState::SetPaletteBase( Ogre::Renderable& renderable, UInt32 base )
{GUCEF_TRACE;

    renderable.getUserObjectBindings().setUserAny( GetPaletteBaseKey(), Ogre::Any( base ) );
}

/*-------------------------------------------------------------------------*/

void
CGucefSkinningSubRenderState::ClearPaletteBase( Ogre::Renderable& renderable )
{GUCEF_TRACE;

    renderable.getUserObjectBindings().eraseUserAny( GetPaletteBaseKey() );
}

/*-------------------------------------------------------------------------*/

bool
CGucefSkinningSubRenderState::GetPaletteBase( const Ogre::Renderable& renderable, UInt32& base )
{GUCEF_TRACE;

    const Ogre::Any& value = renderable.getUserObjectBindings().getUserAny( GetPaletteBaseKey() );
    if ( !value.has_value() )
        return false;
    const UInt32* found = Ogre::any_cast< UInt32 >( &value );
    if ( GUCEF_NULL == found )
        return false;
    base = *found;
    return true;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CGucefSkinningSubRenderState::GetShadowCasterSuffix( void )
{GUCEF_TRACE;

    static const Ogre::String suffix( "/skincaster" );
    return suffix;
}

/*-------------------------------------------------------------------------*/

namespace {

bool
EndsWith( const Ogre::String& text, const Ogre::String& suffix )
{GUCEF_TRACE;

    return text.size() >= suffix.size() && 0 == text.compare( text.size() - suffix.size(), suffix.size(), suffix );
}

}

/*-------------------------------------------------------------------------*/

void
CGucefSkinningSubRenderState::SetUpShadowCasterPass( const Ogre::Pass& source, Ogre::Pass& caster )
{GUCEF_TRACE;

    caster.setLightingEnabled( true );
    caster.setAmbient( Ogre::ColourValue::White );
    caster.setDiffuse( Ogre::ColourValue::Black );
    caster.setSpecular( Ogre::ColourValue::Black );
    caster.setSelfIllumination( Ogre::ColourValue::Black );
    caster.setFog( true );
    caster.setCullingMode( source.getCullingMode() );
    caster.setAlphaRejectSettings( source.getAlphaRejectFunction(), source.getAlphaRejectValue() );
    if ( Ogre::CMPF_ALWAYS_PASS != source.getAlphaRejectFunction() && source.getNumTextureUnitStates() > 0 )
    {
        Ogre::TextureUnitState* unit = caster.createTextureUnitState();
        (*unit) = (*source.getTextureUnitState( 0 ));
        unit->setColourOperationEx( Ogre::LBX_SOURCE2, Ogre::LBS_TEXTURE, Ogre::LBS_CURRENT );
    }
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
CGucefSkinningSubRenderState::EnsureShadowCaster( Ogre::Material& material, CORE::CString& problem )
{GUCEF_TRACE;

    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    if ( GUCEF_NULL == generator )
    {
        problem = "the run time shader system is not running";
        return Ogre::MaterialPtr();
    }
    const Ogre::String& casterSuffix = GetShadowCasterSuffix();
    if ( EndsWith( material.getName(), casterSuffix ) )
    {
        problem = "the material " + CORE::CString( material.getName().c_str() ) + " is a shadow caster itself";
        return Ogre::MaterialPtr();
    }
    const Ogre::String casterName = material.getName() + casterSuffix;
    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    Ogre::MaterialPtr caster = materials.getByName( casterName, material.getGroup() );
    if ( caster )
        return caster;

    // the first pass of the scheme that has the skinning
    const CGucefSkinningSubRenderState* skinning = GUCEF_NULL;
    unsigned short skinningPass = 0;
    if ( generator->hasShaderBasedTechnique( material, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, Ogre::MSN_SHADERGEN ) && material.getNumTechniques() > 0 )
    {
        const unsigned short passes = material.getTechnique( (unsigned short) 0 )->getNumPasses();
        for ( unsigned short p=0; p<passes && GUCEF_NULL == skinning; ++p )
        {
            const Ogre::RTShader::RenderState* state = generator->getRenderState( Ogre::MSN_SHADERGEN, material, p );
            if ( GUCEF_NULL != state )
            {
                skinning = static_cast< const CGucefSkinningSubRenderState* >( state->getSubRenderState( GetTypeName() ) );
                skinningPass = p;
            }
        }
    }
    if ( GUCEF_NULL == skinning )
    {
        problem = "the material " + CORE::CString( material.getName().c_str() ) + " has no GUCEF_Skinning in the render state of the shader generator scheme";
        return Ogre::MaterialPtr();
    }

    caster = materials.create( casterName, material.getGroup() );
    Ogre::Pass* pass = caster->getTechnique( (unsigned short) 0 )->getPass( (unsigned short) 0 );
    SetUpShadowCasterPass( *material.getTechnique( (unsigned short) 0 )->getPass( skinningPass ), *pass );
    caster->load();
    if ( !generator->createShaderBasedTechnique( *caster, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, Ogre::MSN_SHADERGEN ) )
    {
        problem = "the shader generator cannot make a technique of the shadow caster " + CORE::CString( casterName.c_str() );
        materials.remove( caster );
        return Ogre::MaterialPtr();
    }
    Ogre::RTShader::RenderState* casterState = generator->getRenderState( Ogre::MSN_SHADERGEN, *caster, 0 );
    if ( GUCEF_NULL == casterState )
    {
        problem = "the shadow caster " + CORE::CString( casterName.c_str() ) + " has no render state";
        materials.remove( caster );
        return Ogre::MaterialPtr();
    }
    Ogre::RTShader::SubRenderState* copy = generator->createSubRenderState( GetTypeName() );
    (*copy) = (*skinning);
    copy->setParameter( "normals", "false" );
    copy->setParameter( "tangents", "false" );
    casterState->addTemplateSubRenderState( copy );

    // a generated technique that exists already takes the caster when the shader generator makes it again
    generator->invalidateMaterial( Ogre::MSN_SHADERGEN, material );
    return caster;
}

/*-------------------------------------------------------------------------*/

CGucefSkinningSubRenderState::CGucefSkinningSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_influences( 4 )
    , m_sets()
    , m_skinNormals( true )
    , m_skinTangents( false )
    , m_paletteName( CSkinningPaletteTexture::GetDefaultName() )
    , m_paletteUnit( -1 )
    , m_instanceBaseTexCoord( 0 )
    , m_baseUniform()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGucefSkinningSubRenderState::~CGucefSkinningSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CGucefSkinningSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CGucefSkinningSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    // after the transform state (its graph may replace the position of the mesh, which is then skinned); the code goes into
    // the stage before the transform of the position
    return Ogre::RTShader::FFP_TRANSFORM + 1;
}

/*-------------------------------------------------------------------------*/

void
CGucefSkinningSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CGucefSkinningSubRenderState& other = static_cast< const CGucefSkinningSubRenderState& >( rhs );
    m_influences = other.m_influences;
    m_sets = other.m_sets;
    m_skinNormals = other.m_skinNormals;
    m_skinTangents = other.m_skinTangents;
    m_paletteName = other.m_paletteName;
}

/*-------------------------------------------------------------------------*/

bool
CGucefSkinningSubRenderState::setParameter( const Ogre::String& name, const Ogre::String& value )
{GUCEF_TRACE;

    if ( "influences" == name )
    {
        int influences = 0;
        if ( !Ogre::StringConverter::parse( value, influences ) || influences < 1 || influences > (int) CSkinningLayout::MaxInfluences )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGucefSkinningSubRenderState: " << value << " influences are refused: 1 to "
                             << (UInt32) CSkinningLayout::MaxInfluences << " are supported" );
            return false;
        }
        m_influences = (UInt32) influences;
        return true;
    }
    if ( "sets" == name )
    {
        CSkinningLayout::TSetVector sets;
        if ( !CSkinningLayout::Parse( value, sets ) )
            return false;
        m_sets = sets;
        return true;
    }
    if ( "normals" == name )
        return Ogre::StringConverter::parse( value, m_skinNormals );
    if ( "tangents" == name )
        return Ogre::StringConverter::parse( value, m_skinTangents );
    if ( "palette" == name )
    {
        if ( value.empty() )
            return false;
        m_paletteName = value;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGucefSkinningSubRenderState::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    return CSkinningLayout::IsValidSets( m_influences, m_sets, m_skinTangents, problem );
}

/*-------------------------------------------------------------------------*/

bool
CGucefSkinningSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    m_paletteUnit = -1;
    if ( GUCEF_NULL == renderState || GUCEF_NULL == srcPass || GUCEF_NULL == dstPass )
        return false;
    CORE::CString problem;
    if ( !IsValid( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGucefSkinningSubRenderState: The pass " << srcPass->getName() << " is made without the skinning: " << problem );
        return false;
    }
    if ( GUCEF_NULL != renderState->getSubRenderState( Ogre::RTShader::SRS_HARDWARE_SKINNING ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGucefSkinningSubRenderState: The pass " << srcPass->getName() << " is made without the skinning: "
                         "the pass has the hardware skinning of Ogre as well, one of the two skins the vertex" );
        return false;
    }
    const CTransformSubRenderState* transform = static_cast< const CTransformSubRenderState* >( renderState->getSubRenderState( CTransformSubRenderState::GetTypeName() ) );
    // instanced: the palette base of an instance is its first instance attribute, after the three rows of its matrix
    m_instanceBaseTexCoord = 0;
    if ( GUCEF_NULL != transform && transform->IsInstanced() )
    {
        m_instanceBaseTexCoord = transform->GetInstanceTexCoord() + 3;
        if ( m_instanceBaseTexCoord >= (UInt32) CSkinningLayout::MaxTexCoordSets )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGucefSkinningSubRenderState: The pass " << srcPass->getName() << " is made without the skinning: "
                             "the instance matrix is on texture coordinate " << transform->GetInstanceTexCoord() << ", the palette base of the instance does not fit after it" );
            m_instanceBaseTexCoord = 0;
            return false;
        }
    }
    // the texture of the palette is in the group its owner gave it: any group
    const Ogre::TexturePtr palette = Ogre::TextureManager::getSingleton().getByName( m_paletteName.STL_String(), Ogre::RGN_AUTODETECT );
    if ( !palette )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CGucefSkinningSubRenderState: The pass " << srcPass->getName() << " is made without the skinning: "
                         "the palette texture " << m_paletteName << " does not exist (CSkinningPaletteTexture::CreateTexture())" );
        return false;
    }

    // the palette: one texel per matrix row, read without filtering
    Ogre::SamplerPtr sampler = Ogre::TextureManager::getSingleton().createSampler();
    sampler->setAddressingMode( Ogre::TAM_CLAMP );
    sampler->setFiltering( Ogre::FO_POINT, Ogre::FO_POINT, Ogre::FO_NONE );
    m_paletteUnit = (Int32) dstPass->getNumTextureUnitStates();
    Ogre::TextureUnitState* unit = dstPass->createTextureUnitState();
    unit->_setTexturePtr( palette );
    unit->setSampler( sampler );

    // the shadow caster of the material (EnsureShadowCaster()): only looked up here, it is not made while the generator validates
    Ogre::Technique* technique = dstPass->getParent();
    if ( GUCEF_NULL != technique && !technique->getShadowCasterMaterial() )
    {
        Ogre::Material* material = technique->getParent();
        const Ogre::String& casterSuffix = GetShadowCasterSuffix();
        if ( GUCEF_NULL != material && !EndsWith( material->getName(), casterSuffix ) )
        {
            Ogre::MaterialPtr caster = Ogre::MaterialManager::getSingleton().getByName( material->getName() + casterSuffix, material->getGroup() );
            if ( caster )
                technique->setShadowCasterMaterial( caster );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGucefSkinningSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet || m_paletteUnit < 0 )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    if ( GUCEF_NULL == vsProgram )
        return false;
    Function* vsMain = vsProgram->getMain();

    // marks the program as one that skins by itself, so Ogre does not skin the entity in software
    vsProgram->setSkeletalAnimationIncluded( true );
    vsProgram->addDependency( "GucefSkinning" );

    UniformParameterPtr palette = vsProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefSkinPalette", m_paletteUnit );
    // the first slot of the palette block: per renderable, or per instance when the transform is instanced
    ParameterPtr base;
    if ( 0 == m_instanceBaseTexCoord )
    {
        m_baseUniform = vsProgram->resolveParameter( Ogre::GCT_FLOAT1, -1, (Ogre::uint16) Ogre::GPV_PER_OBJECT, "gucefSkinPaletteBase" );
        base = m_baseUniform;
    }
    else
    {
        m_baseUniform.reset();
        base = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT1, "gucefSkinPaletteBase" );
    }
    ParameterPtr position = vsMain->resolveInputParameter( Parameter::SPC_POSITION_OBJECT_SPACE );
    ParameterPtr rows[ 3 ];
    rows[ 0 ] = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefSkinRow0" );
    rows[ 1 ] = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefSkinRow1" );
    rows[ 2 ] = vsMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "gucefSkinRow2" );
    if ( !palette || !base || !position || !rows[ 0 ] || !rows[ 1 ] || !rows[ 2 ] )
        return false;
    // the matrix of the vertex is made in the stage before the transform of the position, so the transform and the lighting see the skinned vertex
    FunctionStageRef stage = vsMain->getStage( FFP_VS_TRANSFORM - 1 );
    const Ogre::Real width = (Ogre::Real) CSkinningPaletteTexture::TextureWidth;
    if ( 0 != m_instanceBaseTexCoord )
    {
        ParameterPtr instanceBase = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + (int) m_instanceBaseTexCoord, Ogre::GCT_FLOAT4 );
        if ( !instanceBase )
            return false;
        stage.callFunction( "GUCEF_Skin_InstanceBase", { In( instanceBase ), Out( base ) } );
    }
    stage.callFunction( "GUCEF_Skin_Reset", { Out( rows[ 0 ] ), Out( rows[ 1 ] ), Out( rows[ 2 ] ) } );

    const UInt32 groups = CSkinningLayout::GetGroupCount( m_influences );
    for ( UInt32 g=0; g<groups; ++g )
    {
        ParameterPtr handles, weights;
        if ( 0 == g )
        {
            handles = vsMain->resolveInputParameter( Parameter::SPC_BLEND_INDICES, Ogre::GCT_FLOAT4 );
            weights = vsMain->resolveInputParameter( Parameter::SPC_BLEND_WEIGHTS, Ogre::GCT_FLOAT4 );
        }
        else
        {
            handles = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + (int) m_sets[ 2 * ( g - 1 ) ], Ogre::GCT_FLOAT4 );
            weights = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + (int) m_sets[ 2 * ( g - 1 ) + 1 ], Ogre::GCT_FLOAT4 );
        }
        if ( !handles || !weights )
            return false;
        stage.callFunction( "GUCEF_Skin_Accumulate", { In( palette ), In( width ), In( base ), In( handles ), In( weights ),
                                                       InOut( rows[ 0 ] ), InOut( rows[ 1 ] ), InOut( rows[ 2 ] ) } );
    }

    stage.callFunction( "GUCEF_Skin_ApplyPosition", { In( base ), In( rows[ 0 ] ), In( rows[ 1 ] ), In( rows[ 2 ] ), InOut( position ) } );
    if ( m_skinNormals )
    {
        ParameterPtr normal = vsMain->resolveInputParameter( Parameter::SPC_NORMAL_OBJECT_SPACE );
        if ( !normal )
            return false;
        stage.callFunction( "GUCEF_Skin_ApplyNormal", { In( base ), In( rows[ 0 ] ), In( rows[ 1 ] ), In( rows[ 2 ] ), InOut( normal ) } );
    }
    if ( m_skinTangents )
    {
        ParameterPtr tangent = vsMain->resolveInputParameter( Parameter::SPC_TANGENT_OBJECT_SPACE );
        if ( !tangent )
            return false;
        stage.callFunction( "GUCEF_Skin_ApplyTangent", { In( base ), In( rows[ 0 ] ), In( rows[ 1 ] ), In( rows[ 2 ] ), InOut( tangent ) } );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGucefSkinningSubRenderState::updateGpuProgramsParams( Ogre::Renderable* rend, const Ogre::Pass* /*pass*/, const Ogre::AutoParamDataSource* /*source*/, const Ogre::LightList* /*lightList*/ )
{GUCEF_TRACE;

    if ( !m_baseUniform || GUCEF_NULL == rend )
        return;
    UInt32 base = 0;
    // a renderable without a block is drawn in the bind pose: the slot -1 is no skinning to the program
    m_baseUniform->setGpuParameter( GetPaletteBase( *rend, base ) ? (Ogre::Real) base : (Ogre::Real) -1.0f );
}

/*-------------------------------------------------------------------------*/

UInt32
CGucefSkinningSubRenderState::GetInfluences( void ) const
{GUCEF_TRACE;

    return m_influences;
}

/*-------------------------------------------------------------------------*/

const CSkinningLayout::TSetVector&
CGucefSkinningSubRenderState::GetSets( void ) const
{GUCEF_TRACE;

    return m_sets;
}

/*-------------------------------------------------------------------------*/

bool
CGucefSkinningSubRenderState::GetSkinNormals( void ) const
{GUCEF_TRACE;

    return m_skinNormals;
}

/*-------------------------------------------------------------------------*/

bool
CGucefSkinningSubRenderState::GetSkinTangents( void ) const
{GUCEF_TRACE;

    return m_skinTangents;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGucefSkinningSubRenderState::GetPaletteName( void ) const
{GUCEF_TRACE;

    return m_paletteName;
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
