/*
 *  pluginglueOGRE: The sub render state that shows the baked texture of a groom on the head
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_CHairBakedSubRenderState.h"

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
CHairBakedSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "GucefHairBaked";
    return name;
}

/*-------------------------------------------------------------------------*/

CHairBakedSubRenderState::CHairBakedSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_texture()
    , m_samplerIndex( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHairBakedSubRenderState::~CHairBakedSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CHairBakedSubRenderState::SetTexture( const Ogre::String& name )
{GUCEF_TRACE;

    m_texture = name;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHairBakedSubRenderState::GetTexture( void ) const
{GUCEF_TRACE;

    return m_texture;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHairBakedSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CHairBakedSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    return Ogre::RTShader::FFP_FOG - 1;
}

/*-------------------------------------------------------------------------*/

void
CHairBakedSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    m_texture = static_cast< const CHairBakedSubRenderState& >( rhs ).m_texture;
}

/*-------------------------------------------------------------------------*/

bool
CHairBakedSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* /*srcPass*/, Ogre::Pass* dstPass )
{GUCEF_TRACE;

    m_samplerIndex = -1;
    if ( GUCEF_NULL == renderState || GUCEF_NULL == dstPass || m_texture.empty() )
        return false;
    Ogre::TextureUnitState* unit = dstPass->createTextureUnitState();
    unit->setTextureName( m_texture );
    unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
    m_samplerIndex = (int) dstPass->getNumTextureUnitStates() - 1;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairBakedSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet || m_samplerIndex < 0 )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == vsProgram || GUCEF_NULL == psProgram )
        return false;
    psProgram->addDependency( "GucefHairBaked" );
    Function* vsMain = vsProgram->getMain();
    Function* psMain = psProgram->getMain();

    ParameterPtr uv = vsMain->resolveInputParameter( Parameter::SPC_TEXTURE_COORDINATE0, Ogre::GCT_FLOAT2 );
    ParameterPtr vsOutUv = vsMain->resolveOutputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + 7, Ogre::GCT_FLOAT2 );
    ParameterPtr psUv = psMain->resolveInputParameter( vsOutUv );
    UniformParameterPtr sampler = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gucefHairBakedTexture", m_samplerIndex );
    ParameterPtr colour = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    if ( !uv || !vsOutUv || !psUv || !sampler || !colour )
        return false;
    vsMain->getStage( FFP_VS_TEXTURING ).assign( In( uv ), Out( vsOutUv ) );
    psMain->getStage( FFP_PS_FOG - 1 ).callFunction( "GUCEF_Hair_Baked", { In( sampler ), In( psUv ), InOut( colour ) } );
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
