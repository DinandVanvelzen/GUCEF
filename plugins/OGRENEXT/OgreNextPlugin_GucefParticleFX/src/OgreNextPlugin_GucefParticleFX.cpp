/*
 *  OgreNextPlugin_GucefParticleFX: OgreNext plugin with the particle affectors and renderers of GUCEF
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

#include "OgreRoot.h"

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTGUCEFPARTICLEFXPLUGIN_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextGucefParticleFxPlugin.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTGUCEFPARTICLEFXPLUGIN_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTGUCEFPARTICLEFXPLUGIN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  The entry points of an OgreNext plugin module, the way every OgreNext plugin has them. They are not there in builds
 *  where the plugin is linked into the application (OGRE_STATIC_LIB): the application then makes a
 *  COgreNextGucefParticleFxPlugin, gives it to the plugin manager of pluginglueOGRENEXT and lets the bootstrap
 *  configuration install it.
 */
#ifndef OGRE_STATIC_LIB

static GUCEF::PLUGINGLUE::OGRENEXT::COgreNextGucefParticleFxPlugin* g_plugin = GUCEF_NULL;

extern "C" GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_EXPORT_C void
dllStartPlugin( const Ogre::NameValuePairList* options )
{GUCEF_TRACE;

    g_plugin = new GUCEF::PLUGINGLUE::OGRENEXT::COgreNextGucefParticleFxPlugin();
    Ogre::Root::getSingleton().installPlugin( g_plugin, options );
}

/*-------------------------------------------------------------------------*/

extern "C" GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_EXPORT_C void
dllStopPlugin( void )
{GUCEF_TRACE;

    Ogre::Root::getSingleton().uninstallPlugin( g_plugin );
    delete g_plugin;
    g_plugin = GUCEF_NULL;
}

#endif /* OGRE_STATIC_LIB ? */

/*-------------------------------------------------------------------------*/
