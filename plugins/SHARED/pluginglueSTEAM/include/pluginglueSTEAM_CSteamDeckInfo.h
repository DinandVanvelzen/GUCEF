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

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMDECKINFO_H
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMDECKINFO_H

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

/** The markers of a Steam Deck (or of SteamOS) that CSteamDeckDetector found; each marker is kept so that the caller can judge */
class GUCEF_PLUGINGLUE_STEAM_EXPORT_CPP CSteamDeckInfo
{
    public:

    bool steamDeckVariable;         /**< the environment variable SteamDeck is 1 */
    bool steamOsVariable;           /**< the environment variable SteamOS is 1 */
    bool gamepadUiVariable;         /**< the environment variable SteamGamepadUI is 1: the client runs in game mode */
    bool osReleaseSteamOs;          /**< /etc/os-release says ID=steamos or VARIANT_ID=steamdeck */
    bool boardVendorValve;          /**< the vendor of the board in the DMI data is Valve */
    CORE::CString boardName;        /**< the name of the board in the DMI data (Jupiter or Galileo on a Deck), empty when unknown */

    CSteamDeckInfo( void );

    void Clear( void );

    /** The hardware is a Steam Deck: the client says so, or the board is the one of a Deck */
    bool IsSteamDeck( void ) const;

    /** The operating system is SteamOS (a Deck runs it, other machines can too) */
    bool IsSteamOs( void ) const;

    /** The client runs in game mode, the console like interface of the Deck */
    bool IsGameMode( void ) const;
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

#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMDECKINFO_H ? */
