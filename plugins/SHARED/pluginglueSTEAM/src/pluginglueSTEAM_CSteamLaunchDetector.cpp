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

#ifndef GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H
#include "pluginglueSTEAM_CSystemSteamHostView.h"
#define GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#include "pluginglueSTEAM_TextUtils.h"
#define GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H ? */

#include "pluginglueSTEAM_CSteamLaunchDetector.h"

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

CSteamLaunchDetector::CSteamLaunchDetector( const ISteamHostView* view )
    : m_view( view )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_view )
        m_view = &CSystemSteamHostView::Instance();
}

/*-------------------------------------------------------------------------*/

CSteamLaunchDetector::~CSteamLaunchDetector()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSteamLaunchDetector::SetHostView( const ISteamHostView* view )
{GUCEF_TRACE;

    m_view = GUCEF_NULL != view ? view : &CSystemSteamHostView::Instance();
}

/*-------------------------------------------------------------------------*/

bool
CSteamLaunchDetector::Detect( const CORE::CString& gameFolder, CSteamLaunchInfo& info ) const
{GUCEF_TRACE;

    info.Clear();

    UInt64 appId = 0;
    UInt64 gameId = 0;
    const bool hasAppId = ParseDecimal( TrimBlanks( m_view->GetEnvironmentValue( "SteamAppId" ) ), appId ) && 0 != appId && appId <= 0xFFFFFFFFULL;
    const bool hasGameId = ParseDecimal( TrimBlanks( m_view->GetEnvironmentValue( "SteamGameId" ) ), gameId ) && 0 != gameId;

    if ( hasAppId || hasGameId )
    {
        info.launchedBySteam = true;
        info.source = STEAMLAUNCH_ENVIRONMENT;
        if ( hasGameId )
            info.gameId = gameId;
        if ( hasAppId )
            info.appId = (UInt32) appId;
        else
        if ( gameId <= 0xFFFFFFFFULL )
            info.appId = (UInt32) gameId;
        return true;
    }

    if ( !gameFolder.IsNULLOrEmpty() )
    {
        CORE::CString content;
        if ( m_view->ReadTextFile( JoinPath( gameFolder, "steam_appid.txt" ), 64, content ) &&
             ParseDecimal( TrimBlanks( content ), appId ) && 0 != appId && appId <= 0xFFFFFFFFULL )
        {
            info.source = STEAMLAUNCH_APPIDFILE;
            info.appId = (UInt32) appId;
            return true;
        }
    }
    return false;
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
