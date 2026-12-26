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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAINFACTORY_H
#include "pluginglueOGRENEXT_CIOgreNextTerrainFactory.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAINFACTORY_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTTERRAINFACTORY_H ? */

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
 *  The factories of terrains that plugins have added: the last one that was added makes the terrains. Use with the line lock of the OgreNext line
 *  (COgreNextLineLockScope), which the plugin manager and the frames hold
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextTerrainFactories
{
    public:

    /** The factory stays that of the caller, who takes it out before it goes */
    static void Add( CIOgreNextTerrainFactory& factory );

    /** The terrains of the factory are to be destroyed before */
    static void Remove( CIOgreNextTerrainFactory& factory );

    /** NULL without a plugin for terrains */
    static CIOgreNextTerrainFactory* Get( void );

    private:

    typedef GUCEF::vector< CIOgreNextTerrainFactory* > TFactoryVector;

    static TFactoryVector& GetAll( void );

    COgreNextTerrainFactories( void );      /**< not implemented */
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H ? */
