/*
 *  pluginglueOGRE: The sub render state that decodes the high dynamic range colour of a particle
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

#include "OgreRenderTarget.h"
#include "OgrePass.h"
#include "OgreShaderProgramSet.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"
#include "OgreShaderFFPRenderState.h"
#include "OgreAutoParamDataSource.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H
#include "pluginglueOGRE_CHdrRenderPath.h"
#define GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATE_H
#include "pluginglueOGRE_CHdrColourSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHDRCOLOURSUBRENDERSTATE_H ? */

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
CHdrColourSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "GucefHdrColour";
    return name;
}

/*-------------------------------------------------------------------------*/

CHdrColourSubRenderState::CHdrColourSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_scale( 1.0f )
    , m_scaleParam()
    , m_outputParam()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHdrColourSubRenderState::~CHdrColourSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CHdrColourSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CHdrColourSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    return Ogre::RTShader::FFP_COLOUR + 1;
}

/*-------------------------------------------------------------------------*/

void
CHdrColourSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    m_scale = static_cast< const CHdrColourSubRenderState& >( rhs ).m_scale;
}

/*-------------------------------------------------------------------------*/

bool
CHdrColourSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* /*renderState*/, Ogre::Pass* srcPass, Ogre::Pass* /*dstPass*/ )
{GUCEF_TRACE;

    // the colour that is decoded is the vertex colour that the colour stage of the fixed function passes on, which it does for a pass that follows the vertex colour
    if ( GUCEF_NULL == srcPass || 0 == srcPass->getVertexColourTracking() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CHdrColourSubRenderState: gucef_hdr_colour is refused for a pass that does not follow the vertex colour (diffuse vertexcolour): there is no vertex colour to decode" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CHdrColourSubRenderState::SetScale( float scale )
{GUCEF_TRACE;

    m_scale = scale;
}

/*-------------------------------------------------------------------------*/

float
CHdrColourSubRenderState::GetScale( void ) const
{GUCEF_TRACE;

    return m_scale;
}

/*-------------------------------------------------------------------------*/

bool
CHdrColourSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet )
        return false;
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    if ( GUCEF_NULL == vsProgram )
        return false;
    Function* vsMain = vsProgram->getMain();

    vsProgram->addDependency( "GucefHdrColour" );
    ParameterPtr diffuse = vsMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    m_scaleParam = vsProgram->resolveParameter( Ogre::GCT_FLOAT1, "gucefHdrScale" );
    m_outputParam = vsProgram->resolveParameter( Ogre::GCT_FLOAT1, "gucefHdrOutput" );
    if ( !diffuse || !m_scaleParam || !m_outputParam )
        return false;

    // after the colour of the fixed function (which raises a vertex colour to the power 2.2 for a linear target)
    vsMain->getStage( FFP_VS_COLOUR + 10 ).callFunction( "GUCEF_hdrColourDecode", { In( diffuse ), In( m_scaleParam ), In( m_outputParam ), Out( diffuse ) } );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CHdrColourSubRenderState::updateGpuProgramsParams( Ogre::Renderable* /*rend*/, const Ogre::Pass* /*pass*/, const Ogre::AutoParamDataSource* source, const Ogre::LightList* /*lightList*/ )
{GUCEF_TRACE;

    if ( m_scaleParam )
        m_scaleParam->setGpuParameter( m_scale );
    if ( m_outputParam )
        m_outputParam->setGpuParameter( CHdrRenderPath::GetOutputUniform( GUCEF_NULL != source ? source->getCurrentRenderTarget() : GUCEF_NULL ) );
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
