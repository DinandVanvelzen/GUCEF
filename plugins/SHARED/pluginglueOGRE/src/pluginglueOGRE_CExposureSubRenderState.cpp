/*
 *  pluginglueOGRE: the run time shader system sub render state that applies the exposure to the final colour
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

#include "OgreGpuProgramManager.h"
#include "OgreShaderFFPRenderState.h"
#include "OgreShaderProgramSet.h"
#include "OgrePass.h"
#include "OgreShaderProgram.h"
#include "OgreShaderFunction.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#include "pluginglueOGRE_CExposureSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEXPOSURESUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */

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

/** The defines of the shader generator for a linear target, added once */
void
AddLinearColourDefines( Ogre::RTShader::Program& program )
{GUCEF_TRACE;

    const Ogre::String& defines = program.getPreprocessorDefines();
    if ( Ogre::String::npos == defines.find( "USE_LINEAR_COLOURS" ) )
        program.addPreprocessorDefines( "USE_LINEAR_COLOURS" );
    if ( Ogre::String::npos == defines.find( "TARGET_CONSUMES_LINEAR" ) )
        program.addPreprocessorDefines( "TARGET_CONSUMES_LINEAR" );
    program.setUseLinearColours( true );
}

/*-------------------------------------------------------------------------*/

/** The physical index of 'gucefExposure' in the set, false when the set lacks it */
bool
FindExposureIndex( const Ogre::GpuSharedParameters& parameters, size_t& physicalIndex )
{GUCEF_TRACE;

    const Ogre::GpuConstantDefinitionMap& definitions = parameters.getConstantDefinitions().map;
    Ogre::GpuConstantDefinitionMap::const_iterator i = definitions.find( CExposureSubRenderState::GetExposureParameterName() );
    if ( i == definitions.end() )
        return false;
    physicalIndex = (*i).second.physicalIndex;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CExposureSubRenderState::GetTypeName( void )
{GUCEF_TRACE;

    static const Ogre::String typeName = "GucefExposure";
    return typeName;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CExposureSubRenderState::GetSharedParameterSetName( void )
{GUCEF_TRACE;

    static const Ogre::String setName = "GucefSceneLook";
    return setName;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CExposureSubRenderState::GetExposureParameterName( void )
{GUCEF_TRACE;

    static const Ogre::String parameterName = "gucefExposure";
    return parameterName;
}

/*-------------------------------------------------------------------------*/

Ogre::GpuSharedParametersPtr
CExposureSubRenderState::GetSharedParameters( void )
{GUCEF_TRACE;

    Ogre::GpuProgramManager* manager = Ogre::GpuProgramManager::getSingletonPtr();
    if ( GUCEF_NULL == manager )
        return Ogre::GpuSharedParametersPtr();

    Ogre::GpuSharedParametersPtr parameters;
    const Ogre::GpuProgramManager::SharedParametersMap& sets = manager->getAvailableSharedParameters();
    Ogre::GpuProgramManager::SharedParametersMap::const_iterator i = sets.find( GetSharedParameterSetName() );
    if ( i != sets.end() )
        parameters = (*i).second;
    else
        parameters = manager->createSharedParameters( GetSharedParameterSetName() );

    size_t physicalIndex = 0;
    if ( !FindExposureIndex( *parameters, physicalIndex ) )
    {
        parameters->addConstantDefinition( GetExposureParameterName(), Ogre::GCT_FLOAT1 );
        parameters->setNamedConstant( GetExposureParameterName(), (Ogre::Real) 1.0 );
    }
    return parameters;
}

/*-------------------------------------------------------------------------*/

bool
CExposureSubRenderState::SetSharedExposure( Ogre::Real exposure )
{GUCEF_TRACE;

    Ogre::GpuSharedParametersPtr parameters = GetSharedParameters();
    if ( !parameters )
        return false;
    parameters->setNamedConstant( GetExposureParameterName(), exposure );
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::Real
CExposureSubRenderState::GetSharedExposure( void )
{GUCEF_TRACE;

    Ogre::GpuSharedParametersPtr parameters = GetSharedParameters();
    size_t physicalIndex = 0;
    if ( !parameters || !FindExposureIndex( *parameters, physicalIndex ) )
        return (Ogre::Real) 1.0;
    return *parameters->getFloatPointer( physicalIndex );
}

/*-------------------------------------------------------------------------*/

bool
CExposureSubRenderState::IsMultiplicative( const Ogre::Pass* pass )
{GUCEF_TRACE;

    if ( GUCEF_NULL == pass )
        return false;
    const Ogre::SceneBlendFactor source = pass->getSourceBlendFactor();
    const Ogre::SceneBlendFactor destination = pass->getDestBlendFactor();
    return ( Ogre::SBF_DEST_COLOUR == source && Ogre::SBF_ZERO == destination ) || ( Ogre::SBF_ZERO == source && Ogre::SBF_SOURCE_COLOUR == destination );
}

/*-------------------------------------------------------------------------*/

CExposureSubRenderState::CExposureSubRenderState( void )
    : Ogre::RTShader::SubRenderState()
    , m_exposure()
    , m_sharedParameters()
    , m_exposureIndex( 0 )
    , m_isMultiplicative( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CExposureSubRenderState::~CExposureSubRenderState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CExposureSubRenderState::getType( void ) const
{GUCEF_TRACE;

    return GetTypeName();
}

/*-------------------------------------------------------------------------*/

int
CExposureSubRenderState::getExecutionOrder( void ) const
{GUCEF_TRACE;

    return Ogre::RTShader::FFP_PS_POST_PROCESS + 10;
}

/*-------------------------------------------------------------------------*/

void
CExposureSubRenderState::copyFrom( const Ogre::RTShader::SubRenderState& rhs )
{GUCEF_TRACE;

    // no settings of its own: every instance reads the same shared parameter set
}

/*-------------------------------------------------------------------------*/

bool
CExposureSubRenderState::preAddToRenderState( const Ogre::RTShader::RenderState* /*renderState*/, Ogre::Pass* srcPass, Ogre::Pass* /*dstPass*/ )
{GUCEF_TRACE;

    m_isMultiplicative = IsMultiplicative( srcPass );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CExposureSubRenderState::createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet )
{GUCEF_TRACE;

    if ( GUCEF_NULL == programSet )
        return false;
    Ogre::RTShader::Program* vsProgram = programSet->getCpuProgram( Ogre::GPT_VERTEX_PROGRAM );
    Ogre::RTShader::Program* psProgram = programSet->getCpuProgram( Ogre::GPT_FRAGMENT_PROGRAM );
    if ( GUCEF_NULL == vsProgram || GUCEF_NULL == psProgram )
        return false;

    m_sharedParameters = GetSharedParameters();
    if ( !m_sharedParameters || !FindExposureIndex( *m_sharedParameters, m_exposureIndex ) )
        return false;

    AddLinearColourDefines( *vsProgram );
    AddLinearColourDefines( *psProgram );
    m_exposure.reset();
    if ( m_isMultiplicative )
        return true;
    psProgram->addDependency( "GucefExposure" );

    Ogre::RTShader::Function* psMain = psProgram->getEntryPointFunction();
    m_exposure = psProgram->resolveParameter( Ogre::GCT_FLOAT1, GetExposureParameterName() );
    Ogre::RTShader::ParameterPtr colour = psMain->resolveOutputParameter( Ogre::RTShader::Parameter::SPC_COLOR_DIFFUSE );
    if ( !m_exposure || !colour )
        return false;

    // after the fog (FFP_PS_FOG, also the height fog) and before the colour transfer of the post process stage
    psMain->getStage( Ogre::RTShader::FFP_PS_FOG + 50 ).callFunction( "GUCEF_applyExposure",
                                                                   Ogre::RTShader::In( colour ),
                                                                   Ogre::RTShader::In( m_exposure ),
                                                                   Ogre::RTShader::Out( colour ) );
    // a pass that writes the diffuse and the specular light apart (CPbrLightingSubRenderState, the subsurface pass): the
    // exposure is a factor of both
    Ogre::RTShader::ParameterPtr specular = CPbrLightingSubRenderState::GetSplitSpecularOutput( *psMain );
    if ( specular )
    {
        psMain->getStage( Ogre::RTShader::FFP_PS_FOG + 50 ).callFunction( "GUCEF_applyExposure",
                                                                       Ogre::RTShader::In( specular ),
                                                                       Ogre::RTShader::In( m_exposure ),
                                                                       Ogre::RTShader::Out( specular ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CExposureSubRenderState::updateGpuProgramsParams( Ogre::Renderable* rend                   ,
                                                  const Ogre::Pass* pass                   ,
                                                  const Ogre::AutoParamDataSource* source  ,
                                                  const Ogre::LightList* lightList         )
{GUCEF_TRACE;

    if ( m_exposure && m_sharedParameters )
        m_exposure->setGpuParameter( *m_sharedParameters->getFloatPointer( m_exposureIndex ) );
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
