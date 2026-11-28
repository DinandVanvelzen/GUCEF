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

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHDETECTOR_H
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHDETECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H
#include "pluginglueSTEAM_ISteamHostView.h"
#define GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHINFO_H
#include "pluginglueSTEAM_CSteamLaunchInfo.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHINFO_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHINFO_H ? */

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
 *  Tells whether the Steam client started this process.
 *
 *  What is read, and how well each fact is known:
 *      steam_appid.txt a text file next to the game with the app id. The Steamworks SDK documentation names it (SteamAPI_RestartAppIfNecessary and
 *                      SteamAPI_Init: a game started outside of the client reads its app id from it, which is how a developer build can
 *                      initialize). It says which app the game is, not that Steam started it
 *      SteamAppId      environment variable with the app id as digits, which the client gives the process of a game it starts. Observed
 *                      behaviour of the client; NOT verified in the Steamworks documentation
 *      SteamGameId     environment variable with the game id as digits, the same as the app id for a game of the store and wider than
 *                      32 bits for a shortcut or a mod. Observed behaviour of the client; NOT verified in the Steamworks documentation
 *  The owner verifies the two variables against the Steamworks partner documentation.
 *
 *  Everything is read through the host view; values that are not digits only are ignored. Nothing here is an identity or
 *  a proof, the environment of a process is set by whoever started it.
 */
class GUCEF_PLUGINGLUE_STEAM_EXPORT_CPP CSteamLaunchDetector
{
    public:

    explicit CSteamLaunchDetector( const ISteamHostView* view = GUCEF_NULL );

    ~CSteamLaunchDetector();

    void SetHostView( const ISteamHostView* view );

    /** 'gameFolder' is where steam_appid.txt is looked for, the folder of the game; empty for the environment only. True when something names an app */
    bool Detect( const CORE::CString& gameFolder, CSteamLaunchInfo& info ) const;

    private:

    CSteamLaunchDetector( const CSteamLaunchDetector& src );
    CSteamLaunchDetector& operator=( const CSteamLaunchDetector& src );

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

#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHDETECTOR_H ? */
