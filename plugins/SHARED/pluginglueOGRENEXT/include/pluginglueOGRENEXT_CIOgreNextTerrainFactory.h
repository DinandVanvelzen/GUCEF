/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAINFACTORY_H
#define GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAINFACTORY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreCommon.h"
#include "OgreVector3.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAIN_H
#include "pluginglueOGRENEXT_CIOgreNextTerrain.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAIN_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAIN_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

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
 *  Makes terrains of definitions ("*.gupterrain.*"). A plugin, OgreNextPlugin_GucefTerrain for example, adds its factory to COgreNextTerrainFactories
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP CIOgreNextTerrainFactory
{
    public:

    CIOgreNextTerrainFactory( void );

    virtual ~CIOgreNextTerrainFactory();

    /**
     *  'origin' is the place in the world of the corner of the grid with the smallest column and row. The heights, pictures and graphs come from the
     *  resource group. NULL with 'problem' when the terrain cannot be made. The caller gives it to DestroyTerrain() before the scene manager goes
     */
    virtual CIOgreNextTerrain* CreateTerrain( Ogre::SceneManager& sceneManager     ,
                                              const CTerrainDefinition& definition ,
                                              const CORE::CString& resourceGroup   ,
                                              const Ogre::Vector3& origin          ,
                                              CORE::CString& problem               ) = 0;

    virtual void DestroyTerrain( CIOgreNextTerrain* terrain ) = 0;

    private:

    CIOgreNextTerrainFactory( const CIOgreNextTerrainFactory& src );              /**< not implemented */
    CIOgreNextTerrainFactory& operator=( const CIOgreNextTerrainFactory& src );   /**< not implemented */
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAINFACTORY_H ? */
