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

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPDETECTOR_H
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPDETECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H
#include "pluginglueSTEAM_ISteamHostView.h"
#define GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPSTATUS_H
#include "pluginglueSTEAM_CSteamAppStatus.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPSTATUS_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPSTATUS_H ? */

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
 *  Puts the facts of the Steam detection together for one app: the client (CSteamLocalDetector), the libraries and the
 *  manifest of the app (CSteamLibraryScanner), whether Steam started this process (CSteamLaunchDetector) and whether the app
 *  is running.
 *
 *  Running is true when the manifest has the AppRunning flag, when the registry of the client has Running = 1 for the app
 *  (Windows: HKCU\Software\Valve\Steam\Apps\<appid>; Linux and macOS: the same block in registry.vdf), or when this process
 *  is the app (Steam started it with that app id). The registry blocks and the flag are observed behaviour of the client,
 *  not documented by Valve.
 *
 *  Everything goes through the host view; nothing is written.
 */
class GUCEF_PLUGINGLUE_STEAM_EXPORT_CPP CSteamAppDetector
{
    public:

    explicit CSteamAppDetector( const ISteamHostView* view = GUCEF_NULL );

    ~CSteamAppDetector();

    void SetHostView( const ISteamHostView* view );

    /**
     *  'appId' is the app to look for; 0 takes the app that started this process (SteamAppId) or, with an install root, the
     *  app that has the install root as its folder. 'installRoot' is the folder the game is in, it may be empty.
     *  True when the app is known to Steam on this machine (a manifest, or Steam started this process).
     */
    bool Detect( UInt32 appId, const CORE::CString& installRoot, CSteamAppStatus& status ) const;

    private:

    CSteamAppDetector( const CSteamAppDetector& src );
    CSteamAppDetector& operator=( const CSteamAppDetector& src );

    bool IsAppRegisteredAsRunning( UInt32 appId, const CORE::CString& clientFolder ) const;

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

#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPDETECTOR_H ? */
