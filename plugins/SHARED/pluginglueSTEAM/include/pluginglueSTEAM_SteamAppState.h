/*
 *  pluginglueSTEAM: Library that detects the Steam client, its libraries and the games installed through it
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

#ifndef GUCEF_PLUGINGLUE_STEAM_STEAMAPPSTATE_H
#define GUCEF_PLUGINGLUE_STEAM_STEAMAPPSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_STEAM_MACROS_H
#include "pluginglueSTEAM_macros.h"
#define GUCEF_PLUGINGLUE_STEAM_MACROS_H
#endif /* GUCEF_PLUGINGLUE_STEAM_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUTHPLUGIN {
namespace STEAM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the Steam client says about an app. Derived from the StateFlags of the appmanifest_<appid>.acf of the app, see
 *  CSteamAppManifest::GetState() for the bits.
 */
enum ESteamAppState
{
    STEAMAPPSTATE_NOT_INSTALLED = 0 ,   /**< no manifest, or a manifest of an app that is uninstalled */
    STEAMAPPSTATE_INSTALLED         ,   /**< fully installed, nothing to do */
    STEAMAPPSTATE_UPDATE_REQUIRED   ,   /**< installed, the client has an update that is not started yet */
    STEAMAPPSTATE_UPDATING          ,   /**< installed, an update is being downloaded or applied (also while paused) */
    STEAMAPPSTATE_INSTALLING        ,   /**< not fully installed yet, the first install is being downloaded or applied */
    STEAMAPPSTATE_BROKEN            ,   /**< files are missing or corrupt */
    STEAMAPPSTATE_UNINSTALLING      ,   /**< being removed */
    STEAMAPPSTATE_UNKNOWN               /**< a manifest with flags that say none of the above */
};

typedef enum ESteamAppState TSteamAppState;


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace AUTHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_STEAM_STEAMAPPSTATE_H ? */
