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

#include "OgreAbiUtils.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H
#include "pluginglueOGRENEXT_COgreNextTerrainFactories.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTTERRAINFACTORIES_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTGUCEFTERRAINPLUGIN_H
#include "OgreNextPlugin_GucefTerrain_COgreNextGucefTerrainPlugin.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTGUCEFTERRAINPLUGIN_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_COGRENEXTGUCEFTERRAINPLUGIN_H ? */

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

COgreNextGucefTerrainPlugin::COgreNextGucefTerrainPlugin( void )
    : Ogre::Plugin()
    , m_factory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextGucefTerrainPlugin::~COgreNextGucefTerrainPlugin()
{GUCEF_TRACE;

    COgreNextTerrainFactories::Remove( m_factory );
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
COgreNextGucefTerrainPlugin::getName( void ) const
{GUCEF_TRACE;

    static const Ogre::String name = "GucefTerrain";
    return name;
}

/*-------------------------------------------------------------------------*/

void
COgreNextGucefTerrainPlugin::install( const Ogre::NameValuePairList* /* options */ )
{GUCEF_TRACE;

    COgreNextTerrainFactories::Add( m_factory );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "OgreNextPlugin_GucefTerrain: added the terrains" );
}

/*-------------------------------------------------------------------------*/

void
COgreNextGucefTerrainPlugin::initialise( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextGucefTerrainPlugin::shutdown( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextGucefTerrainPlugin::uninstall( void )
{GUCEF_TRACE;

    COgreNextTerrainFactories::Remove( m_factory );
}

/*-------------------------------------------------------------------------*/

void
COgreNextGucefTerrainPlugin::getAbiCookie( Ogre::AbiCookie& outAbiCookie )
{GUCEF_TRACE;

    outAbiCookie = Ogre::generateAbiCookie();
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
