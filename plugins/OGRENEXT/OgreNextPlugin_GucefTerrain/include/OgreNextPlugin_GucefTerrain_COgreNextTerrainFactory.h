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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINFACTORY_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINFACTORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAINFACTORY_H
#include "pluginglueOGRENEXT_CIOgreNextTerrainFactory.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAINFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAINFACTORY_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#include "OgreNextPlugin_GucefTerrain_macros.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes COgreNextDefinedTerrain objects for the users of COgreNextTerrainFactories
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_EXPORT_CPP COgreNextTerrainFactory : public CIOgreNextTerrainFactory
{
    public:

    COgreNextTerrainFactory( void );

    virtual ~COgreNextTerrainFactory();

    virtual CIOgreNextTerrain* CreateTerrain( Ogre::SceneManager& sceneManager     ,
                                              const CTerrainDefinition& definition ,
                                              const CORE::CString& resourceGroup   ,
                                              const Ogre::Vector3& origin          ,
                                              CORE::CString& problem               ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void DestroyTerrain( CIOgreNextTerrain* terrain ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextTerrainFactory( const COgreNextTerrainFactory& src );              /**< not implemented */
    COgreNextTerrainFactory& operator=( const COgreNextTerrainFactory& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTTERRAINFACTORY_H ? */
