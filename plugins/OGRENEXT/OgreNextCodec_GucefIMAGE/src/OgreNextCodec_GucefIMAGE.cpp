/*
 *  OgreNextCodec_GucefIMAGE: OgreNext plugin that decodes and encodes the image formats of gucefIMAGE for OgreNext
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

#ifndef GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTPLUGIN_H
#include "OgreNextCodec_GucefIMAGE_CGucefImageOgreNextPlugin.h"
#define GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTPLUGIN_H
#endif /* GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGEOGRENEXTPLUGIN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef OGRE_STATIC_LIB

static GUCEF::PLUGINGLUE::OGRENEXT::CGucefImageOgreNextPlugin* g_plugin = GUCEF_NULL;

/** The entry point that OgreNext plugins have: called with the options of the plugin when the module is loaded */
extern "C" GUCEF_OGRENEXTCODEC_GUCEFIMAGE_EXPORT_C void
dllStartPlugin( const Ogre::NameValuePairList* options )
{GUCEF_TRACE;

    g_plugin = new GUCEF::PLUGINGLUE::OGRENEXT::CGucefImageOgreNextPlugin();
    Ogre::Root::getSingleton().installPlugin( g_plugin, options );
}

/*-------------------------------------------------------------------------*/

extern "C" GUCEF_OGRENEXTCODEC_GUCEFIMAGE_EXPORT_C void
dllStopPlugin( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_plugin )
        return;

    Ogre::Root::getSingleton().uninstallPlugin( g_plugin );
    delete g_plugin;
    g_plugin = GUCEF_NULL;
}

#endif /* OGRE_STATIC_LIB ? */

/*-------------------------------------------------------------------------*/
