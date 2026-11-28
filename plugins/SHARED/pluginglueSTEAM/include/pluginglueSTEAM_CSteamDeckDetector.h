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

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMDECKDETECTOR_H
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMDECKDETECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H
#include "pluginglueSTEAM_ISteamHostView.h"
#define GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMDECKINFO_H
#include "pluginglueSTEAM_CSteamDeckInfo.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMDECKINFO_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMDECKINFO_H ? */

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
 *  Looks for the markers of a Steam Deck on a Linux host (the Deck runs SteamOS, which is Linux; other platforms have none).
 *
 *  The markers and where they come from. None of them is in the Steamworks documentation: they are what is observed on
 *  Decks and used by games and tools, so they are NOT verified with Valve:
 *      environment SteamDeck=1             set by the client on a Deck
 *      environment SteamOS=1               set by the client on SteamOS
 *      environment SteamGamepadUI=1        set by the client when it runs in game mode
 *      /etc/os-release                     ID=steamos, VARIANT_ID=steamdeck (os-release(5) names the file and the keys; the values are the ones SteamOS 3 has)
 *      /sys/devices/virtual/dmi/id/board_vendor    Valve
 *      /sys/devices/virtual/dmi/id/board_name      Jupiter (the LCD model), Galileo (the OLED model)
 *  The markers are hints for choosing a layout or default settings, never a proof of anything.
 */
class GUCEF_PLUGINGLUE_STEAM_EXPORT_CPP CSteamDeckDetector
{
    public:

    explicit CSteamDeckDetector( const ISteamHostView* view = GUCEF_NULL );

    ~CSteamDeckDetector();

    void SetHostView( const ISteamHostView* view );

    /** Looks; true when this is a Steam Deck or runs SteamOS. The info is cleared first and has every marker that was found */
    bool Detect( CSteamDeckInfo& info ) const;

    private:

    CSteamDeckDetector( const CSteamDeckDetector& src );
    CSteamDeckDetector& operator=( const CSteamDeckDetector& src );

    private:

    const ISteamHostView* m_view;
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

#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMDECKDETECTOR_H ? */
