/*
 *  pluginglueOGRE: The sub render state of the per instance record of a mesh particle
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
#include "OgreRenderTarget.h"
#include "OgreAutoParamDataSource.h"
#include "OgreShaderProgramSet.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"
#include "OgreShaderFFPRenderState.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H
#include "pluginglueOGRE_CHdrRenderPath.h"
#define GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHDRRENDERPATH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATE_H
#include "pluginglueOGRE_CParticleInstanceSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATE_H ? */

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
CParticleInstanceSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String name = "GucefParticleInstance";
    return name;
}

/*-------------------------------------------------------------------------*/

UInt32
CParticleInstanceSubRenderState::GetHighestTexCoordSet( void )
{GUCEF_TRACE;

    return 7;
}

/*-------------------------------------------------------------------------*/

UInt32
CParticleInstanceSubRenderState::GetLastTexCoordSet( UInt32 firstSet, bool blend )
{GUCEF_TRACE;

    return firstSet + ( blend ? 5 : 4 );
}

/*-------------------------------------------------------------------------*/

CParticleInstanceSubRenderState::CParticleInstanceSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_firstSet( 1 )
    , m_blend( false )
    , m_hdrScale( 0.0f )
    , m_isLinearTexture( true )
    , m_isColourTracked( false )
    , m_scaleParam()
    , m_outputParam()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CParticleInstanceSubRenderState::~CParticleInstanceSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CParticleInstanceSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CParticleInstanceSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    // after the texturing of the fixed function: its parameters (texel, sampler, texture coordinate) are resolved by then
    return Ogre::RTShader::FFP_TEXTURING + 1;
}

/*-------------------------------------------------------------------------*/

void
CParticleInstanceSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    const CParticleInstanceSubRenderState& other = static_cast< const CParticleInstanceSubRenderState& >( rhs );
    m_firstSet = other.m_firstSet;
    m_blend = other.m_blend;
    m_hdrScale = other.m_hdrScale;
    m_isLinearTexture = other.m_isLinearTexture;
    m_isColourTracked = other.m_isColourTracked;
}

/*-------------------------------------------------------------------------*/

void CParticleInstanceSubRenderState::SetFirstTexCoordSet( UInt32 set ) { m_firstSet = set; }
UInt32 CParticleInstanceSubRenderState::GetFirstTexCoordSet( void ) const { return m_firstSet; }
void CParticleInstanceSubRenderState::SetBlend( bool blend ) { m_blend = blend; }
bool CParticleInstanceSubRenderState::IsBlend( void ) const { return m_blend; }
void CParticleInstanceSubRenderState::SetHdrScale( float scale ) { m_hdrScale = scale; }
float CParticleInstanceSubRenderState::GetHdrScale( void ) const { return m_hdrScale; }

/*-------------------------------------------------------------------------*/

bool
CParticleInstanceSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* /*renderState*/, Ogre::Pass* srcPass, Ogre::Pass* /*dstPass*/ )
{GUCEF_TRACE;

    if ( GUCEF_NULL == srcPass )
        return false;
    // a pass that follows the vertex colour has the colour stage of the fixed function pass the colour on; without it the colour of the particle is the whole colour
    m_isColourTracked = 0 != srcPass->getVertexColourTracking();
    // the fixed function raises the texel of a texture that is not hardware gamma corrected to the power 2.2 for a linear target
    m_isLinearTexture = srcPass->getNumTextureUnitStates() > 0 && !srcPass->getTextureUnitState( 0 )->isHardwareGammaEnabled();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CParticleInstanceSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    if ( GUCEF_NULL == programSet )
        return false;
    if ( GetLastTexCoordSet( m_firstSet, m_blend ) > GetHighestTexCoordSet() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CParticleInstanceSubRenderState: the record from texture coordinate set " << m_firstSet << " needs sets up to "
            << GetLastTexCoordSet( m_firstSet, m_blend ) << ", the highest is " << GetHighestTexCoordSet() );
        return false;
    }
    Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == vsProgram || GUCEF_NULL == psProgram )
        return false;
    Function* vsMain = vsProgram->getMain();
    Function* psMain = psProgram->getMain();

    vsProgram->addDependency( "GucefParticleInstance" );
    if ( m_hdrScale > 0.0f )
        vsProgram->addDependency( "GucefHdrColour" );

    const int first = Parameter::SPC_TEXTURE_COORDINATE0 + (int) m_firstSet;
    ParameterPtr rect = vsMain->resolveInputParameter( first + 3, Ogre::GCT_FLOAT4 );
    ParameterPtr colour = vsMain->resolveInputParameter( first + 4, Ogre::GCT_FLOAT4 );
    ParameterPtr uv = vsMain->resolveOutputParameter( Parameter::SPC_TEXTURE_COORDINATE0, Ogre::GCT_FLOAT2 );
    ParameterPtr diffuse = vsMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
    m_scaleParam = vsProgram->resolveParameter( Ogre::GCT_FLOAT1, "gucefInstanceHdrScale" );
    m_outputParam = vsProgram->resolveParameter( Ogre::GCT_FLOAT1, "gucefInstanceHdrOutput" );
    if ( !rect || !colour || !uv || !diffuse || !m_scaleParam || !m_outputParam )
        return false;

    if ( m_isColourTracked )
    {
        vsMain->getStage( FFP_VS_COLOUR + 10 ).callFunction( "GUCEF_particleInstanceColourTracked", { In( colour ), In( m_scaleParam ), In( m_outputParam ), In( diffuse ), Out( diffuse ) } );
    }
    else
    {
        // the colour stage of the fixed function writes no vertex colour for a pass that does not follow it: the colour of the particle is
        // the vertex colour and the fragment stage multiplies it into the colour of the pixel
        vsMain->getStage( FFP_VS_COLOUR + 10 ).callFunction( "GUCEF_particleInstanceColour", { In( colour ), In( m_scaleParam ), In( m_outputParam ), Out( diffuse ) } );
        ParameterPtr psDiffuseIn = psMain->resolveInputParameter( diffuse );
        ParameterPtr psDiffuseOut = psMain->resolveOutputParameter( Parameter::SPC_COLOR_DIFFUSE );
        if ( !psDiffuseIn || !psDiffuseOut )
            return false;
        psMain->getStage( FFP_PS_COLOUR_BEGIN + 10 ).mul( In( psDiffuseIn ), In( psDiffuseOut ), Out( psDiffuseOut ) );
    }

    if ( !m_blend )
    {
        vsMain->getStage( FFP_VS_TEXTURING + 10 ).callFunction( "GUCEF_particleInstanceUv", { In( rect ), InOut( uv ) } );
        return true;
    }

    ParameterPtr next = vsMain->resolveInputParameter( first + 5, Ogre::GCT_FLOAT4 );
    ParameterPtr vsUv2 = vsMain->resolveOutputParameter( Parameter::SPC_TEXTURE_COORDINATE0 + (int) GetHighestTexCoordSet() - 1, Ogre::GCT_FLOAT3 );
    ParameterPtr psUv2 = psMain->resolveInputParameter( vsUv2 );
    ParameterPtr texel = psMain->resolveLocalParameter( Ogre::GCT_FLOAT4, "texel_0" );
    UniformParameterPtr sampler = psProgram->resolveParameter( Ogre::GCT_SAMPLER2D, "gTextureSampler", 0 );
    if ( !next || !vsUv2 || !psUv2 || !texel || !sampler )
        return false;

    vsMain->getStage( FFP_VS_TEXTURING + 10 ).callFunction( "GUCEF_particleInstanceUvBlend", { In( rect ), In( next ), InOut( uv ), Out( vsUv2 ) } );
    psProgram->addDependency( "GucefParticleInstance" );
    psMain->getStage( FFP_PS_SAMPLING + 10 ).callFunction( m_isLinearTexture ? "GUCEF_particleBlendTexelLinear" : "GUCEF_particleBlendTexel", { In( sampler ), In( psUv2 ), InOut( texel ) } );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CParticleInstanceSubRenderState::updateGpuProgramsParams( Ogre::Renderable* /*rend*/, const Ogre::Pass* /*pass*/, const Ogre::AutoParamDataSource* source, const Ogre::LightList* /*lightList*/ )
{GUCEF_TRACE;

    if ( m_scaleParam )
        m_scaleParam->setGpuParameter( m_hdrScale );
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
