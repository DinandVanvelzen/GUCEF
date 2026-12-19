/*
 *  pluginglueOGRE: The sub render state that makes the camera facing ribbon of a hair strand on the GPU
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

#include "pluginglueOGRE_CHairRibbonSubRenderState.h"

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
CHairRibbonSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "GucefHairRibbon";
    return name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHairRibbonSubRenderState::GetShadowCasterSuffix( void )
{GUCEF_TRACE;

    static const Ogre::String suffix( "/haircaster" );
    return suffix;
}

/*-------------------------------------------------------------------------*/

UInt32
CHairRibbonSubRenderState::GetShadowDensityCustomIndex( void )
{GUCEF_TRACE;

    return 4200;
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

Ogre::MaterialPtr
CHairRibbonSubRenderState::EnsureShadowCaster( Ogre::Material& material, CORE::CString& problem )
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
    if ( material.getNumTechniques() < 1 || material.getTechnique( (unsigned short) 0 )->getNumPasses() < 1 )
    {
        problem = "the material " + CORE::CString( material.getName().c_str() ) + " has no pass";
        return Ogre::MaterialPtr();
    }

    caster = materials.create( casterName, material.getGroup() );
    Ogre::Pass* pass = caster->getTechnique( (unsigned short) 0 )->getPass( (unsigned short) 0 );
    pass->setLightingEnabled( false );
    const Ogre::Pass* sourcePass = material.getTechnique( (unsigned short) 0 )->getPass( (unsigned short) 0 );
    pass->setAlphaRejectSettings( sourcePass->getAlphaRejectFunction(), sourcePass->getAlphaRejectValue() );
    pass->setCullingMode( sourcePass->getCullingMode() );
    if ( Ogre::CMPF_ALWAYS_PASS != sourcePass->getAlphaRejectFunction() && sourcePass->getNumTextureUnitStates() > 0 )
        (*pass->createTextureUnitState()) = (*sourcePass->getTextureUnitState( 0 ));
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
    CHairRibbonSubRenderState* ribbon = static_cast< CHairRibbonSubRenderState* >( generator->createSubRenderState( GetTypeName() ) );
    ribbon->SetShadowCaster( true );
    casterState->addTemplateSubRenderState( ribbon );

    // a generated technique that exists already takes the caster when the shader generator makes it again
    generator->invalidateMaterial( Ogre::MSN_SHADERGEN, material );
    return caster;
}

/*-------------------------------------------------------------------------*/

CHairRibbonSubRenderState::CHairRibbonSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_isShadowCaster( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHairRibbonSubRenderState::~CHairRibbonSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHairRibbonSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CHairRibbonSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    return Ogre::RTShader::FFP_TRANSFORM + 1;
}

/*-------------------------------------------------------------------------*/

void
CHairRibbonSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    m_isShadowCaster = static_cast< const CHairRibbonSubRenderState& >( rhs ).m_isShadowCaster;
}

/*-------------------------------------------------------------------------*/

void
CHairRibbonSubRenderState::SetShadowCaster( bool isCaster )
{GUCEF_TRACE;

    m_isShadowCaster = isCaster;
}

/*-------------------------------------------------------------------------*/

bool
CHairRibbonSubRenderState::IsShadowCaster( void ) const
{GUCEF_TRACE;

    return m_isShadowCaster;
}

/*-------------------------------------------------------------------------*/

bool
CHairRibbonSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    if ( GUCEF_NULL == renderState || GUCEF_NULL == srcPass || GUCEF_NULL == dstPass )
        return false;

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
CHairRibbonSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    if ( GUCEF_NULL == vsProgram )
        return false;
    Function* vsMain = vsProgram->getMain();
    vsProgram->addDependency( "GucefHairRibbon" );

    ParameterPtr position = vsMain->resolveInputParameter( Parameter::SPC_POSITION_OBJECT_SPACE );
    ParameterPtr tangent = vsMain->resolveInputParameter( Parameter::SPC_NORMAL_OBJECT_SPACE );
    ParameterPtr strand = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + (int) TEXCOORD_STRAND, Ogre::GCT_FLOAT4 );
    UniformParameterPtr camera = vsProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_CAMERA_POSITION_OBJECT_SPACE );
    if ( !position || !tangent || !strand || !camera )
        return false;
    // before the transform of the position, so the transform and the lighting see the ribbon
    vsMain->getStage( FFP_VS_TRANSFORM - 1 ).callFunction( "GUCEF_Hair_Expand", { In( tangent ), In( strand ), In( camera ), InOut( position ) } );

    if ( m_isShadowCaster )
    {
        // the texels of the shadow map that the density drops: the position in the target of the shadow map decides, so the dither
        // pattern lies on the texels that the receivers filter
        Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
        if ( GUCEF_NULL == psProgram )
            return false;
        psProgram->addDependency( "GucefHairShadow" );
        Function* psMain = psProgram->getMain();
        ParameterPtr vsOutPosition = vsMain->resolveOutputParameter( Parameter::SPC_POSITION_PROJECTIVE_SPACE );
        ParameterPtr fragmentPosition = psMain->resolveInputParameter( vsOutPosition );
        UniformParameterPtr density = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_CUSTOM, (size_t) GetShadowDensityCustomIndex() );
        if ( !vsOutPosition || !fragmentPosition || !density )
            return false;
        psMain->getStage( FFP_PS_PRE_PROCESS ).callFunction( "GUCEF_Hair_ShadowDither", { In( fragmentPosition ), In( density ) } );
    }
    return true;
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
