/*
 *  OgreNextPlugin_GucefTerrain: OgreNext plugin with the terrain renderer of GUCEF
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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTDEFINEDTERRAIN_H
#include "OgreNextPlugin_GucefTerrain_COgreNextDefinedTerrain.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTDEFINEDTERRAIN_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTDEFINEDTERRAIN_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINFACTORY_H
#include "OgreNextPlugin_GucefTerrain_COgreNextTerrainFactory.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINFACTORY_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINFACTORY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextTerrainFactory::COgreNextTerrainFactory( void )
    : CIOgreNextTerrainFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextTerrainFactory::~COgreNextTerrainFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIOgreNextTerrain*
COgreNextTerrainFactory::CreateTerrain( Ogre::SceneManager& sceneManager, const CTerrainDefinition& definition, const CORE::CString& resourceGroup, const Ogre::Vector3& origin, CORE::CString& problem )
{GUCEF_TRACE;

    COgreNextDefinedTerrain* const terrain = GUCEF_NEW COgreNextDefinedTerrain();
    if ( terrain->Create( sceneManager, definition, resourceGroup, origin, problem ) )
        return terrain;
    GUCEF_DELETE terrain;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTerrainFactory::DestroyTerrain( CIOgreNextTerrain* terrain )
{GUCEF_TRACE;

    GUCEF_DELETE terrain;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
