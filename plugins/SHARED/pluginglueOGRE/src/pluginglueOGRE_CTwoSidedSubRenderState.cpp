/*
 *  pluginglueOGRE: The sub render state that lights the back of a surface from its own side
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
#include "OgreShaderProgramSet.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"
#include "OgreShaderFFPRenderState.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATE_H
#include "pluginglueOGRE_CTwoSidedSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTWOSIDEDSUBRENDERSTATE_H ? */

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
CTwoSidedSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "GucefTwoSided";
    return name;
}

/*-------------------------------------------------------------------------*/

CTwoSidedSubRenderState::CTwoSidedSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTwoSidedSubRenderState::~CTwoSidedSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CTwoSidedSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CTwoSidedSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    // after the lighting, which declares the normal, and before the other states that read it
    return Ogre::RTShader::FFP_LIGHTING + 1;
}

/*-------------------------------------------------------------------------*/

void
CTwoSidedSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& /*rhs*/ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CTwoSidedSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* /*renderState*/, Ogre::Pass* srcPass, Ogre::Pass* /*dstPass*/ )
{GUCEF_TRACE;

    // the lighting is left out of an unlit pass as well
    return GUCEF_NULL != srcPass && srcPass->getLightingEnabled();
}

/*-------------------------------------------------------------------------*/

bool
CTwoSidedSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet )
        return false;
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == psProgram )
        return false;
    Function* psMain = psProgram->getMain();

    // the normal of a normal map is a local value, the normal of the vertices an input
    ParameterPtr viewNormal = psMain->getLocalParameter( Parameter::SPC_NORMAL_VIEW_SPACE );
    if ( !viewNormal )
        viewNormal = psMain->getInputParameter( Parameter::SPC_NORMAL_VIEW_SPACE );
    if ( !viewNormal )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTwoSidedSubRenderState: The lighting of the pass has no per pixel normal to turn" );
        return false;
    }
    ParameterPtr frontFacing = psMain->resolveInputParameter( Parameter::SPC_FRONT_FACING );
    UniformParameterPtr targetFlipped = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_RENDER_TARGET_FLIPPING );
    if ( !frontFacing || !targetFlipped )
        return false;
    psProgram->addDependency( "GucefTwoSided" );
    psMain->getStage( FFP_PS_PBR_LIGHTING_BEGIN - 1 ).callFunction( "GUCEF_TwoSided_Normal", { In( frontFacing ), In( targetFlipped ), InOut( viewNormal ) } );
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
