/*
 *  pluginglueOGRE: applies the LOD hysteresis of meshes to the mesh LOD changes of Ogre entities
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLODHYSTERESISLISTENER_H
#include "pluginglueOGRE_CLodHysteresisListener.h"
#define GUCEF_PLUGINGLUE_OGRE_CLODHYSTERESISLISTENER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLODHYSTERESISLISTENER_H ? */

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

CLodHysteresisListener::CLodHysteresisListener( void )
    : Ogre::LodListener()
    , m_meshHysteresis()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLodHysteresisListener::~CLodHysteresisListener()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLodHysteresisListener::SetMeshHysteresis( const CORE::CString& meshName, Float32 hysteresis )
{GUCEF_TRACE;

    m_meshHysteresis[ meshName ] = hysteresis;
}

/*-------------------------------------------------------------------------*/

bool
CLodHysteresisListener::RemoveMeshHysteresis( const CORE::CString& meshName )
{GUCEF_TRACE;

    return 0 != m_meshHysteresis.erase( meshName );
}

/*-------------------------------------------------------------------------*/

Float32
CLodHysteresisListener::GetMeshHysteresis( const CORE::CString& meshName ) const
{GUCEF_TRACE;

    TMeshHysteresisMap::const_iterator i = m_meshHysteresis.find( meshName );
    return m_meshHysteresis.end() != i ? i->second : 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CLodHysteresisListener::prequeueEntityMeshLodChanged( Ogre::EntityMeshLodChangedEvent& evt )
{GUCEF_TRACE;

    (void) evt;
    return false;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
