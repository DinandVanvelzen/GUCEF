/*
 *  pluginglueOGRE: the look of a scene on screen: exposure, tonemapping, grading, fog, sky and sun for one scene manager and viewport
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "OgreCamera.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#include "pluginglueOGRE_CSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENELOOK_H ? */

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

CSceneLook::CSceneLook( void )
    : m_sceneManager( GUCEF_NULL )
    , m_viewport( GUCEF_NULL )
    , m_resourceGroup()
    , m_definition()
    , m_currentSettings()
    , m_gradingLut()
    , m_atmosphereLuts()
    , m_sky( GUCEF_NULL )
    , m_skyLight()
    , m_exposureFactory()
    , m_heightFogFactory()
    , m_currentEv100( 0.0f )
    , m_exposureOverrideEv100( 0.0f )
    , m_hasExposureOverride( false )
    , m_created( false )
{GUCEF_TRACE;

    m_sunDirection[ 0 ] = 0.0f;
    m_sunDirection[ 1 ] = 1.0f;
    m_sunDirection[ 2 ] = 0.0f;
    for ( UInt32 i=0; i<FEATURE_COUNT; ++i )
        m_features[ i ] = true;
}

/*-------------------------------------------------------------------------*/

CSceneLook::~CSceneLook()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::Create( Ogre::SceneManager* sceneManager, Ogre::Viewport* viewport, const CSceneLookDefinition& definition,
                    const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CSceneLook::Create: not implemented yet (WS21c)";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::Update( Float32 deltaSeconds, Ogre::Camera* camera )
{GUCEF_TRACE;

    if ( !m_created )
        return;

    // the parts that the sub work packages fill in are driven from here:
    //   WS21c: volume blend, exposure, grading bake;  WS21e1: sun, atmosphere tables, sky;  WS21e3: sky light capture
    Float32 cameraPosition[ 3 ] = { 0.0f, 0.0f, 0.0f };
    if ( GUCEF_NULL != camera )
    {
        const Ogre::Vector3& position = camera->getDerivedPosition();
        cameraPosition[ 0 ] = position.x;
        cameraPosition[ 1 ] = position.y;
        cameraPosition[ 2 ] = position.z;
    }

    CORE::CString problem;
    if ( m_definition.Blend( cameraPosition, m_currentSettings, problem ) )
    {
        m_gradingLut.Bake( m_currentSettings, problem );
        m_atmosphereLuts.Update( m_sunDirection, cameraPosition[ 1 ], 0.0f, problem );
        if ( GUCEF_NULL != m_sky )
            m_sky->SetSunDirection( m_sunDirection );
        if ( GUCEF_NULL != m_sky && m_skyLight.NeedsCapture( m_sunDirection, m_atmosphereLuts.GetRevision() ) )
            m_skyLight.Capture( *m_sky, cameraPosition, m_sunDirection, m_atmosphereLuts.GetRevision(), problem );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::AttachToScheme( const CORE::CString& schemeName, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CSceneLook::AttachToScheme: not implemented yet (WS21c)";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::SetExposureOverride( Float32 ev100 )
{GUCEF_TRACE;

    m_exposureOverrideEv100 = ev100;
    m_hasExposureOverride = true;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::ClearExposureOverride( void )
{GUCEF_TRACE;

    m_hasExposureOverride = false;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::SetSunDirection( const Float32 direction[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        m_sunDirection[ i ] = direction[ i ];
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::SetTimeOfDay( Float32 hours, Float32 latitudeDegrees, UInt32 dayOfYear, Float32 northAzimuth, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CSceneLook::SetTimeOfDay: not implemented yet (WS21c)";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::Enable( EFeature feature, bool enabled )
{GUCEF_TRACE;

    if ( (UInt32) feature < (UInt32) FEATURE_COUNT )
        m_features[ feature ] = enabled;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::IsEnabled( EFeature feature ) const
{GUCEF_TRACE;

    if ( (UInt32) feature < (UInt32) FEATURE_COUNT )
        return m_features[ feature ];
    return false;
}

/*-------------------------------------------------------------------------*/

Float32
CSceneLook::GetCurrentEv100( void ) const
{GUCEF_TRACE;

    return m_hasExposureOverride ? m_exposureOverrideEv100 : m_currentEv100;
}

/*-------------------------------------------------------------------------*/

const CLookSettings&
CSceneLook::GetCurrentSettings( void ) const
{GUCEF_TRACE;

    return m_currentSettings;
}

/*-------------------------------------------------------------------------*/

void
CSceneLook::Destroy( void )
{GUCEF_TRACE;

    m_skyLight.Destroy();
    m_atmosphereLuts.Destroy();
    m_sky = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
    m_viewport = GUCEF_NULL;
    m_created = false;
}

/*-------------------------------------------------------------------------*/

bool
CSceneLook::IsCreated( void ) const
{GUCEF_TRACE;

    return m_created;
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
