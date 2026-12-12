/*
 *  pluginglueOGRE: the look up textures of the atmosphere: transmittance, multiple scattering, sky view and aerial perspective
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#include "pluginglueOGRE_CAtmosphereLuts.h"
#define GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CATMOSPHERELUTS_H ? */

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

CAtmosphereLuts::CAtmosphereLuts( void )
    : m_sceneManager( GUCEF_NULL )
    , m_resourceGroup()
    , m_sky()
    , m_transmittance()
    , m_multiScattering()
    , m_skyView()
    , m_aerialPerspective()
    , m_revision( 0 )
    , m_created( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAtmosphereLuts::~CAtmosphereLuts()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereLuts::Create( Ogre::SceneManager* sceneManager, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CAtmosphereLuts::Create: not implemented yet (WS21e1)";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereLuts::SetAtmosphere( const CSceneLookDefinition::SSky& sky, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CAtmosphereLuts::SetAtmosphere: not implemented yet (WS21e1)";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereLuts::Update( const Float32 sunDirection[ 3 ], Float32 cameraAltitude, Float32 maxDistance, CORE::CString& problem )
{GUCEF_TRACE;

    problem = "CAtmosphereLuts::Update: not implemented yet (WS21e1)";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CAtmosphereLuts::Destroy( void )
{GUCEF_TRACE;

    m_transmittance.reset();
    m_multiScattering.reset();
    m_skyView.reset();
    m_aerialPerspective.reset();
    m_sceneManager = GUCEF_NULL;
    m_created = false;
}

/*-------------------------------------------------------------------------*/

bool
CAtmosphereLuts::IsCreated( void ) const
{GUCEF_TRACE;

    return m_created;
}

/*-------------------------------------------------------------------------*/

UInt32
CAtmosphereLuts::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CAtmosphereLuts::GetTransmittanceLut( void ) const
{GUCEF_TRACE;

    return m_transmittance;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CAtmosphereLuts::GetMultiScatteringLut( void ) const
{GUCEF_TRACE;

    return m_multiScattering;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CAtmosphereLuts::GetSkyViewLut( void ) const
{GUCEF_TRACE;

    return m_skyView;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CAtmosphereLuts::GetAerialPerspectiveAtlas( void ) const
{GUCEF_TRACE;

    return m_aerialPerspective;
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
