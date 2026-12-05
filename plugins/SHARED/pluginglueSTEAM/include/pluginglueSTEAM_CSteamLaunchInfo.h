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

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHINFO_H
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/** Where the app id of a CSteamLaunchInfo came from */
enum ESteamLaunchSource
{
    STEAMLAUNCH_NONE = 0        ,   /**< nothing says that Steam is involved */
    STEAMLAUNCH_ENVIRONMENT = 1 ,   /**< the environment of the process has SteamAppId or SteamGameId: the client started this process */
    STEAMLAUNCH_APPIDFILE = 2       /**< only a steam_appid.txt next to the game: a development aid, not proof that Steam started anything */
};

typedef enum ESteamLaunchSource TSteamLaunchSource;

/** What CSteamLaunchDetector found about whether Steam started this process */
class GUCEF_PLUGINGLUE_STEAM_EXPORT_CPP CSteamLaunchInfo
{
    public:

    bool launchedBySteam;           /**< the environment says the Steam client started this process */
    TSteamLaunchSource source;
    UInt32 appId;                   /**< the app, 0 when it is not known */
    UInt64 gameId;                  /**< SteamGameId as it was given, 0 when there was none; it is more than 32 bits wide for a shortcut or a mod */

    CSteamLaunchInfo( void );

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

#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHINFO_H ? */
