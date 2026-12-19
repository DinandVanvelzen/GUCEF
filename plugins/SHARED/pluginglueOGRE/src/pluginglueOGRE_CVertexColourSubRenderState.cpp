/*
 *  pluginglueOGRE: The sub render state that multiplies the surface with the colour of the vertices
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

#include "OgreShaderProgramSet.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"
#include "OgreShaderFFPRenderState.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H
#include "pluginglueOGRE_CVertexColourSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H ? */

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

/** The content of the interpolant: one that no state of Ogre uses */
const int VertexColourContent = Ogre::RTShader::Parameter::SPC_CUSTOM_CONTENT_BEGIN + 2190;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CVertexColourSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "GucefVertexColour";
    return name;
}

/*-------------------------------------------------------------------------*/

CVertexColourSubRenderState::CVertexColourSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_isAlphaOnly( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVertexColourSubRenderState::~CVertexColourSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CVertexColourSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CVertexColourSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    return Ogre::RTShader::FFP_TEXTURING + 1;
}

/*-------------------------------------------------------------------------*/

void
CVertexColourSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    m_isAlphaOnly = static_cast< const CVertexColourSubRenderState& >( rhs ).m_isAlphaOnly;
}

/*-------------------------------------------------------------------------*/

void
CVertexColourSubRenderState::SetAlphaOnly( bool isAlphaOnly )
{GUCEF_TRACE;

    m_isAlphaOnly = isAlphaOnly;
}

/*-------------------------------------------------------------------------*/

bool
CVertexColourSubRenderState::IsAlphaOnly( void ) const
{GUCEF_TRACE;

    return m_isAlphaOnly;
}

/*-------------------------------------------------------------------------*/

bool
CVertexColourSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == vsProgram || GUCEF_NULL == psProgram )
        return false;
    Function* vsMain = vsProgram->getMain();
    Function* psMain = psProgram->getMain();

    // an interpolant of its own: the diffuse output of the vertex program holds the light of the lighting per vertex
    ParameterPtr vertexColour = vsMain->resolveInputParameter( Parameter::SPC_COLOR_DIFFUSE );
    ParameterPtr passedColour = vsMain->resolveOutputParameter( Parameter::SPS_TEXTURE_COORDINATES, -1, VertexColourContent, Ogre::GCT_FLOAT4 );
    if ( !vertexColour || !passedColour )
        return false;
    ParameterPtr pixelColour = psMain->resolveInputParameter( passedColour );
    ParameterPtr surface = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    if ( !pixelColour || !surface )
        return false;
    // before the colour stage, which decodes the input of a pass that follows the vertex colour
    vsMain->getStage( FFP_VS_COLOUR - 10 ).assign( In( vertexColour ), Out( passedColour ) );

    FunctionStageRef stage = psMain->getStage( FFP_PS_ALPHA_TEST - 5 );
    if ( m_isAlphaOnly )
        stage.mul( In( surface ).w(), In( pixelColour ).w(), Out( surface ).w() );
    else
        stage.mul( In( surface ), In( pixelColour ), Out( surface ) );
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
