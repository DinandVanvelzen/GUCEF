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

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPSTATUS_H
#include "pluginglueSTEAM_CSteamAppStatus.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPSTATUS_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPSTATUS_H ? */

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

CSteamAppStatus::CSteamAppStatus( void )
    : installed( false )
    , running( false )
    , clientRunning( false )
    , launchedBySteam( false )
    , appId()
    , name()
    , installPath()
    , libraryFolder()
    , state( STEAMAPPSTATE_NOT_INSTALLED )
    , buildId( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSteamAppStatus::Clear( void )
{GUCEF_TRACE;

    installed = false;
    running = false;
    clientRunning = false;
    launchedBySteam = false;
    appId.Clear();
    name.Clear();
    installPath.Clear();
    libraryFolder.Clear();
    state = STEAMAPPSTATE_NOT_INSTALLED;
    buildId = 0;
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
