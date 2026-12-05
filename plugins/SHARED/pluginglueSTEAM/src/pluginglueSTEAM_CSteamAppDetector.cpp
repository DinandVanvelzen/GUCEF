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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H
#include "pluginglueSTEAM_CSystemSteamHostView.h"
#define GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMKEYVALUES_H
#include "pluginglueSTEAM_CSteamKeyValues.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMKEYVALUES_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMKEYVALUES_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMLOCALDETECTOR_H
#include "pluginglueSTEAM_CSteamLocalDetector.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMLOCALDETECTOR_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMLOCALDETECTOR_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMLIBRARYSCANNER_H
#include "pluginglueSTEAM_CSteamLibraryScanner.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMLIBRARYSCANNER_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMLIBRARYSCANNER_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHDETECTOR_H
#include "pluginglueSTEAM_CSteamLaunchDetector.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHDETECTOR_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMLAUNCHDETECTOR_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#include "pluginglueSTEAM_TextUtils.h"
#define GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H ? */

#include "pluginglueSTEAM_CSteamAppDetector.h"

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

CSteamAppDetector::CSteamAppDetector( const ISteamHostView* view )
    : m_view( view )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_view )
        m_view = &CSystemSteamHostView::Instance();
}

/*-------------------------------------------------------------------------*/

CSteamAppDetector::~CSteamAppDetector()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSteamAppDetector::SetHostView( const ISteamHostView* view )
{GUCEF_TRACE;

    m_view = GUCEF_NULL != view ? view : &CSystemSteamHostView::Instance();
}

/*-------------------------------------------------------------------------*/

bool
CSteamAppDetector::IsAppRegisteredAsRunning( UInt32 appId, const CORE::CString& clientFolder ) const
{GUCEF_TRACE;

    if ( 0 == appId )
        return false;

    if ( STEAMHOST_WINDOWS == m_view->GetPlatform() )
    {
        UInt32 running = 0;
        return m_view->ReadRegistryDword( "Software\\Valve\\Steam\\Apps\\" + CORE::UInt32ToString( appId ), "Running", running ) && 0 != running;
    }

    // Linux and macOS: the client mirrors its registry in registry.vdf, in the same places as the process id is looked for by CSteamLocalDetector
    CORE::CString::StringVector files;
    const CORE::CString home = m_view->GetHomeDirectory();
    if ( STEAMHOST_LINUX == m_view->GetPlatform() && !home.IsNULLOrEmpty() )
        files.push_back( JoinPath( home, ".steam/registry.vdf" ) );
    if ( !clientFolder.IsNULLOrEmpty() )
        files.push_back( JoinPath( clientFolder, "registry.vdf" ) );

    CORE::CString::StringVector path;
    path.push_back( "Registry" );
    path.push_back( "HKCU" );
    path.push_back( "Software" );
    path.push_back( "Valve" );
    path.push_back( "Steam" );
    path.push_back( "apps" );
    path.push_back( CORE::UInt32ToString( appId ) );

    CORE::CString content;
    for ( size_t i=0; i<files.size(); ++i )
    {
        if ( !m_view->ReadTextFile( files[ i ], CSteamLocalDetector::MaxFileBytes, content ) )
            continue;
        CSteamKeyValues values;
        values.Parse( content );
        const CSteamKeyValues::TIndex block = values.FindBlock( CSteamKeyValues::RootIndex, path );
        if ( CSteamKeyValues::NoIndex != block && "1" == TrimBlanks( values.GetChildValue( block, "Running" ) ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSteamAppDetector::Detect( UInt32 appId, const CORE::CString& installRoot, CSteamAppStatus& status ) const
{GUCEF_TRACE;

    status.Clear();

    CSteamLaunchInfo launch;
    CSteamLaunchDetector launchDetector( m_view );
    launchDetector.Detect( installRoot, launch );
    status.launchedBySteam = launch.launchedBySteam;
    if ( 0 == appId )
        appId = launch.appId;

    CSteamLocalInfo client;
    CSteamLocalDetector clientDetector( m_view );
    clientDetector.Detect( client );
    status.clientRunning = client.running;

    CSteamAppManifest manifest;
    bool found = false;
    if ( client.installed )
    {
        CSteamLibraryScanner scanner( m_view );
        if ( 0 != appId )
            found = scanner.FindApp( client.installPath, appId, manifest );
        else
        if ( !installRoot.IsNULLOrEmpty() )
            found = scanner.FindAppByInstallPath( client.installPath, installRoot, manifest );
    }

    if ( found )
    {
        appId = manifest.appId;
        status.name = manifest.name;
        status.state = manifest.GetState();
        status.buildId = manifest.buildId;
        status.libraryFolder = manifest.libraryFolder;
        status.installPath = manifest.GetInstallPath();
        status.installed = ( STEAMAPPSTATE_INSTALLED == status.state || STEAMAPPSTATE_UPDATE_REQUIRED == status.state || STEAMAPPSTATE_UPDATING == status.state ) &&
                           m_view->DirectoryExists( status.installPath );
        status.running = manifest.IsRunningFlagSet() || IsAppRegisteredAsRunning( appId, client.installPath );
    }
    else
    if ( launch.launchedBySteam && !installRoot.IsNULLOrEmpty() )
    {
        // Steam started this process, so the app is installed where this process is, whatever the files of the client say
        status.installed = true;
        status.installPath = installRoot;
        status.state = STEAMAPPSTATE_UNKNOWN;
    }

    if ( launch.launchedBySteam && 0 != appId && launch.appId == appId )
        status.running = true;
    if ( 0 != appId )
        status.appId = CORE::UInt32ToString( appId );

    return found || launch.launchedBySteam;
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
