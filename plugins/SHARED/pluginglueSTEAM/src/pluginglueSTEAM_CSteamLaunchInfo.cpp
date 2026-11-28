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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHINFO_H
#include "pluginglueSTEAM_CSteamLaunchInfo.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHINFO_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHINFO_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSteamLaunchInfo::CSteamLaunchInfo( void )
    : launchedBySteam( false )
    , source( STEAMLAUNCH_NONE )
    , appId( 0 )
    , gameId( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSteamLaunchInfo::Clear( void )
{GUCEF_TRACE;

    launchedBySteam = false;
    source = STEAMLAUNCH_NONE;
    appId = 0;
    gameId = 0;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace AUTHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
