/*
 *  pluginglueOGRE: The bloom pass of the scene look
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

#include "OgreMaterial.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreGpuProgramParams.h"
#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H
#include "pluginglueOGRE_CSceneLookBloom.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOKBLOOM_H ? */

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

/** The parameters of the fragment program of the first pass, NULL when there is none */
static Ogre::GpuProgramParametersSharedPtr
GetFragmentParameters( const Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    if ( !material )
        return Ogre::GpuProgramParametersSharedPtr();
    Ogre::Technique* technique = material->getBestTechnique();
    if ( GUCEF_NULL == technique || technique->getNumPasses() < 1 || !technique->getPass( 0 )->hasFragmentProgram() )
        return Ogre::GpuProgramParametersSharedPtr();
    return technique->getPass( 0 )->getFragmentProgramParameters();
}

/*-------------------------------------------------------------------------*/

const char*
CSceneLookBloom::GetCompositorName( void )
{GUCEF_TRACE;

    return "GucefSceneLook/Bloom";
}

/*-------------------------------------------------------------------------*/

CSceneLookBloom::CSceneLookBloom( void )
    : Ogre::CompositorInstance::Listener()
    , m_instance( GUCEF_NULL )
    , m_settings( GUCEF_NULL )
    , m_isKernelWarned( false )
    , m_exposure( 1.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneLookBloom::~CSceneLookBloom()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSceneLookBloom::Attach( Ogre::CompositorInstance* instance, const MATERIAL::CLookSettings* settings )
{GUCEF_TRACE;

    m_instance = instance;
    m_settings = settings;
    if ( GUCEF_NULL != m_instance )
        m_instance->addListener( this );
}

/*-------------------------------------------------------------------------*/

void
CSceneLookBloom::SetExposure( Float32 exposure )
{GUCEF_TRACE;

    m_exposure = exposure > 0.0f ? exposure : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CSceneLookBloom::GetExposure( void ) const
{GUCEF_TRACE;

    return m_exposure;
}

/*-------------------------------------------------------------------------*/

void
CSceneLookBloom::Detach( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_instance )
        m_instance->removeListener( this );
    m_instance = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CSceneLookBloom::Release( void )
{GUCEF_TRACE;

    m_instance = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Float32
CSceneLookBloom::GetLuminance( Float32 r, Float32 g, Float32 b )
{GUCEF_TRACE;

    return 0.3f * r + 0.59f * g + 0.11f * b;
}

/*-------------------------------------------------------------------------*/

Float32
CSceneLookBloom::GetPrefilterAmount( Float32 luminance, Float32 threshold )
{GUCEF_TRACE;

    if ( threshold <= -1.0f )
        return 1.0f;
    const Float32 amount = ( luminance - threshold ) * 0.5f;
    return amount < 0.0f ? 0.0f : ( amount > 1.0f ? 1.0f : amount );
}

/*-------------------------------------------------------------------------*/

void
CSceneLookBloom::notifyMaterialSetup( Ogre::uint32 passId, Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    if ( PASSID_UP != passId && PASSID_COMPOSITE != passId )
        return;
    Ogre::GpuProgramParametersSharedPtr parameters = GetFragmentParameters( material );
    if ( !parameters )
        return;
    // a sampler that is bound in the source is no parameter
    parameters->setIgnoreMissingParams( true );
    try
    {
        parameters->setNamedConstant( PASSID_UP == passId ? "fineTex" : "sceneTex", (int) 0 );
        parameters->setNamedConstant( PASSID_UP == passId ? "coarseTex" : "bloomTex", (int) 1 );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLookBloom: The samplers of compositor pass " << (UInt32) passId << " cannot be set: " << e.getDescription() );
    }
    parameters->setIgnoreMissingParams( false );
}

/*-------------------------------------------------------------------------*/

void
CSceneLookBloom::notifyMaterialRender( Ogre::uint32 passId, Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_settings )
        return;
    Ogre::GpuProgramParametersSharedPtr parameters = GetFragmentParameters( material );
    if ( !parameters )
        return;
    try
    {
        if ( PASSID_PREFILTER == passId )
        {
            parameters->setNamedConstant( "bloomParams", Ogre::Vector4( m_settings->m_bloomThreshold, m_exposure, 0.0f, 0.0f ) );
            if ( 0 != m_settings->m_bloomKernel && !m_isKernelWarned )
            {
                m_isKernelWarned = true;
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLookBloom: bloomKernel " << m_settings->m_bloomKernel << " (bloom by convolution with a kernel texture) is not drawn, the standard bloom is" );
            }
        }
        else
        if ( PASSID_UP == passId )
        {
            const Float32 scatter = m_settings->m_bloomScatter < 0.0f ? 0.0f : ( m_settings->m_bloomScatter > 1.0f ? 1.0f : m_settings->m_bloomScatter );
            parameters->setNamedConstant( "bloomParams", Ogre::Vector4( scatter, 0.0f, 0.0f, 0.0f ) );
        }
        else
        if ( PASSID_COMPOSITE == passId )
        {
            parameters->setNamedConstant( "bloomTint", Ogre::Vector4( m_settings->m_bloomTint[ 0 ] * m_settings->m_bloomIntensity, m_settings->m_bloomTint[ 1 ] * m_settings->m_bloomIntensity,
                                                                      m_settings->m_bloomTint[ 2 ] * m_settings->m_bloomIntensity, m_exposure ) );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSceneLookBloom: The parameters of compositor pass " << (UInt32) passId << " cannot be set: " << e.getDescription() );
    }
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
