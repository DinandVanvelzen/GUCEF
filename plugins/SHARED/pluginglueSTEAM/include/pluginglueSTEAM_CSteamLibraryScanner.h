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

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMLIBRARYSCANNER_H
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMLIBRARYSCANNER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H
#include "pluginglueSTEAM_ISteamHostView.h"
#define GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_STEAM_ISTEAMHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPMANIFEST_H
#include "pluginglueSTEAM_CSteamAppManifest.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPMANIFEST_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPMANIFEST_H ? */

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
 *  Finds the Steam libraries of a client and the apps installed in them. A client has its own folder as the first
 *  library and any number of others (other drives), which it lists in steamapps/libraryfolders.vdf of its own folder.
 *
 *  Both layouts of libraryfolders.vdf are read:
 *      the current one       "libraryfolders" { "0" { "path" "<folder>" ... } "1" { "path" "<folder>" ... } }
 *      the one of old clients "LibraryFolders" { "TimeNextStatsReport" "..." "1" "<folder>" "2" "<folder>" }
 *  The file config/libraryfolders.vdf of the client folder is read too when it is there (its presence is not verified
 *  against Valve, it costs one failed read when it is not). A folder that is listed twice (also with other separators,
 *  and on Windows other letter case) is one library; a folder without a steamapps folder (a drive that is not connected)
 *  is left out.
 *
 *  The reads go through the host view and are limited in size; a file that is wrong gives fewer libraries or apps, never an error.
 *
 *  Sources: steamapps/libraryfolders.vdf and the appmanifest files are what the client writes (the Steamworks documentation does not describe
 *  them; the layouts are the ones observed in clients, so they are NOT verified with Valve). The install path of an app is
 *  <library>/steamapps/common/<installdir>, the layout of the client.
 */
class GUCEF_PLUGINGLUE_STEAM_EXPORT_CPP CSteamLibraryScanner
{
    public:

    static const UInt32 MaxFileBytes = 1024 * 1024;

    /** The most libraries that are taken from the file, and the most manifests that are read of one library */
    static const UInt32 MaxLibraries = 64;
    static const UInt32 MaxManifestsPerLibrary = 8192;

    /** Looks at the machine through 'view', not owned; without one at the real machine */
    explicit CSteamLibraryScanner( const ISteamHostView* view = GUCEF_NULL );

    ~CSteamLibraryScanner();

    void SetHostView( const ISteamHostView* view );

    /** The folders named by the text of a libraryfolders.vdf, in the order of the text; false when the text has none of the two layouts */
    static bool ParseLibraryFolders( const CORE::CString& text, CORE::CString::StringVector& folders );

    /** The libraries of the client in 'clientFolder': the folder itself (when it has steamapps), then the listed ones */
    bool GetLibraryFolders( const CORE::CString& clientFolder, CORE::CString::StringVector& libraries ) const;

    /** The manifest of the app in the libraries of the client; false when no library has it */
    bool FindApp( const CORE::CString& clientFolder, UInt32 appId, CSteamAppManifest& manifest ) const;

    /** The manifest of the app whose install path is 'installPath' or a folder below it (separators of either kind are accepted); false when none */
    bool FindAppByInstallPath( const CORE::CString& clientFolder, const CORE::CString& installPath, CSteamAppManifest& manifest ) const;

    /** The manifests of all libraries of the client, a manifest that is not readable is left out */
    void GetInstalledApps( const CORE::CString& clientFolder, TSteamAppManifestVector& manifests ) const;

    private:

    CSteamLibraryScanner( const CSteamLibraryScanner& src );
    CSteamLibraryScanner& operator=( const CSteamLibraryScanner& src );

    bool ReadManifest( const CORE::CString& library, const CORE::CString& fileName, CSteamAppManifest& manifest ) const;
    bool FoldCase( void ) const;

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

#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMLIBRARYSCANNER_H ? */
