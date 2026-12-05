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

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMDECKINFO_H
#include "pluginglueSTEAM_CSteamDeckInfo.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMDECKINFO_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMDECKINFO_H ? */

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

CSteamDeckInfo::CSteamDeckInfo( void )
    : steamDeckVariable( false )
    , steamOsVariable( false )
    , gamepadUiVariable( false )
    , osReleaseSteamOs( false )
    , boardVendorValve( false )
    , boardName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSteamDeckInfo::Clear( void )
{GUCEF_TRACE;

    steamDeckVariable = false;
    steamOsVariable = false;
    gamepadUiVariable = false;
    osReleaseSteamOs = false;
    boardVendorValve = false;
    boardName.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CSteamDeckInfo::IsSteamDeck( void ) const
{GUCEF_TRACE;

    if ( steamDeckVariable )
        return true;
    if ( !boardVendorValve )
        return false;
    const CORE::CString board = boardName.Lowercase();
    return "jupiter" == board || "galileo" == board;
}

/*-------------------------------------------------------------------------*/

bool
CSteamDeckInfo::IsSteamOs( void ) const
{GUCEF_TRACE;

    return osReleaseSteamOs || steamOsVariable;
}

/*-------------------------------------------------------------------------*/

bool
CSteamDeckInfo::IsGameMode( void ) const
{GUCEF_TRACE;

    return gamepadUiVariable;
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
