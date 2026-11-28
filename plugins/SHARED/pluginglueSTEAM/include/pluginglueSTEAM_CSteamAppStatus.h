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

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPSTATUS_H
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPSTATUS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_STEAMAPPSTATE_H
#include "pluginglueSTEAM_SteamAppState.h"
#define GUCEF_PLUGINGLUE_STEAM_STEAMAPPSTATE_H
#endif /* GUCEF_PLUGINGLUE_STEAM_STEAMAPPSTATE_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What is known about one app of Steam on this machine: installed, running, where it is installed, which app it is and
 *  the state the client gives it. The shape is the one a store integration of a launcher maps to its own generic
 *  description of an install (installed, running, install path, app id, state); the glue library of another store has a
 *  class of the same shape for its own states.
 */
class GUCEF_PLUGINGLUE_STEAM_EXPORT_CPP CSteamAppStatus
{
    public:

    bool installed;                 /**< the app is installed and usable: fully installed (also with an update waiting or running) and its install path is there; an install that is going on, files that are missing and an uninstall are not */
    bool running;                   /**< the app is running: the client says so, or this very process is the app and Steam started it */
    bool clientRunning;             /**< the Steam client is running (best effort) */
    bool launchedBySteam;           /**< the Steam client started this process (see CSteamLaunchDetector) */
    CORE::CString appId;            /**< the app id as digits; empty when it is not known */
    CORE::CString name;             /**< the display name from the manifest; empty without a manifest */
    CORE::CString installPath;      /**< the folder of the game; empty when it is not known */
    CORE::CString libraryFolder;    /**< the Steam library the manifest was found in; empty without a manifest */
    TSteamAppState state;           /**< from the manifest; STEAMAPPSTATE_NOT_INSTALLED without one */
    UInt64 buildId;                 /**< the build of the installed app, 0 without a manifest */

    CSteamAppStatus( void );

    void Clear( void );
};


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace AUTHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPSTATUS_H ? */
