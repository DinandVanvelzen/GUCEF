/*
 *  pluginglueEPIC: Library that detects the Epic Games launcher, the games installed through it and how it started a game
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

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICAPPSTATUS_H
#include "pluginglueEPIC_CEpicAppStatus.h"
#define GUCEF_PLUGINGLUE_EPIC_CEPICAPPSTATUS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICAPPSTATUS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace EPIC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEpicAppStatus::CEpicAppStatus( void )
    : installed( false )
    , running( false )
    , launchedByLauncher( false )
    , appId()
    , namespaceId()
    , itemId()
    , name()
    , version()
    , installPath()
    , state( EPICAPPSTATE_NOT_INSTALLED )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CEpicAppStatus::Clear( void )
{GUCEF_TRACE;

    installed = false;
    running = false;
    launchedByLauncher = false;
    appId.Clear();
    namespaceId.Clear();
    itemId.Clear();
    name.Clear();
    version.Clear();
    installPath.Clear();
    state = EPICAPPSTATE_NOT_INSTALLED;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace EPIC */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
