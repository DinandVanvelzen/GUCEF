/*
 *  pluginglueOGRE: The sub render state that multiplies the surface with the diffuse colour of the pass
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATE_H
#include "pluginglueOGRE_CSurfaceFactorSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATE_H ? */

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
CSurfaceFactorSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "GucefSurfaceFactor";
    return name;
}

/*-------------------------------------------------------------------------*/

CSurfaceFactorSubRenderState::CSurfaceFactorSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_emissiveUnit()
    , m_emissiveUnitIndex( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSurfaceFactorSubRenderState::~CSurfaceFactorSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSurfaceFactorSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CSurfaceFactorSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    return Ogre::RTShader::FFP_TEXTURING + 1;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceFactorSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CSurfaceFactorSubRenderState& src = static_cast< const CSurfaceFactorSubRenderState& >( rhs );
    m_emissiveUnit = src.m_emissiveUnit;
    m_emissiveUnitIndex = src.m_emissiveUnitIndex;
}

/*-------------------------------------------------------------------------*/

void
CSurfaceFactorSubRenderState::SetEmissiveUnit( const Ogre::String& unitName )
{GUCEF_TRACE;

    m_emissiveUnit = unitName;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CSurfaceFactorSubRenderState::GetEmissiveUnit( void ) const
{GUCEF_TRACE;

    return m_emissiveUnit;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceFactorSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* /*renderState*/, Ogre::Pass* srcPass, Ogre::Pass* /*dstPass*/ )
{GUCEF_TRACE;

    if ( m_emissiveUnit.empty() )
        return true;
    if ( GUCEF_NULL == srcPass )
        return false;
    for ( unsigned short u=0; u<srcPass->getNumTextureUnitStates(); ++u )
        if ( m_emissiveUnit == srcPass->getTextureUnitState( u )->getName() )
        {
            m_emissiveUnitIndex = u;
            return true;
        }
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSurfaceFactorSubRenderState: the pass has no texture unit " << CORE::CString( m_emissiveUnit ) );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSurfaceFactorSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet )
        return false;
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == psProgram )
        return false;
    if ( !m_emissiveUnit.empty() )
    {
        // the lighting stage adds the emissive colour e to the lit colour and the unit adds its texel t: with the texel ( t - 1 ) e the sum is t e
        ParameterPtr texel = psProgram->getMain()->resolveLocalParameter( Ogre::GCT_FLOAT4, "texel_" + Ogre::StringConverter::toString( m_emissiveUnitIndex ) );
        UniformParameterPtr emissive = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_SURFACE_EMISSIVE_COLOUR );
        if ( !texel || !emissive )
            return false;
        const FunctionStageRef stage = psProgram->getMain()->getStage( FFP_PS_TEXTURING );
        stage.sub( In( texel ).xyz(), In( Ogre::Vector3( 1.0f, 1.0f, 1.0f ) ), Out( texel ).xyz() );
        stage.mul( In( texel ).xyz(), In( emissive ).xyz(), Out( texel ).xyz() );
        return true;
    }
    ParameterPtr surface = psProgram->getMain()->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    UniformParameterPtr factor = psProgram->resolveParameter( Ogre::GpuProgramParameters::ACT_SURFACE_DIFFUSE_COLOUR );
    if ( !surface || !factor )
        return false;
    psProgram->getMain()->getStage( FFP_PS_ALPHA_TEST - 5 ).mul( In( surface ), In( factor ), Out( surface ) );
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
