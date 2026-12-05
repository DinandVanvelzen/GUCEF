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

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPMANIFEST_H
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPMANIFEST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_STEAMAPPSTATE_H
#include "pluginglueSTEAM_SteamAppState.h"
#define GUCEF_PLUGINGLUE_STEAM_STEAMAPPSTATE_H
#endif /* GUCEF_PLUGINGLUE_STEAM_STEAMAPPSTATE_H ? */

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
 *  What the Steam client keeps about one installed app in steamapps/appmanifest_<appid>.acf, a file in the key values
 *  format that CSteamKeyValues reads. The file is untrusted text: what is not there or not a number is zero or empty, and
 *  an installdir that could point out of the library (a separator, "..") is dropped, so GetInstallPath() is always below
 *  steamapps/common of the library it came from.
 *
 *  The keys read: appid, name, installdir, StateFlags, buildid, TargetBuildID, LastUpdated, SizeOnDisk.
 *
 *  StateFlags (names and values as the community has documented them, SteamKit2 EAppState; the Steamworks documentation
 *  does not list them, so they are not verified with Valve):
 *      1 Uninstalled, 2 UpdateRequired, 4 FullyInstalled, 8 Encrypted, 16 Locked, 32 FilesMissing, 64 AppRunning,
 *      128 FilesCorrupt, 256 UpdateRunning, 512 UpdatePaused, 1024 UpdateStarted, 2048 Uninstalling, 4096 BackupRunning,
 *      65536 ReconfiguringState, 131072 Validating, 262144 AddingFiles, 524288 Preallocating, 1048576 Downloading,
 *      2097152 Staging, 4194304 Committing, 8388608 UpdateStopping.
 */
class GUCEF_PLUGINGLUE_STEAM_EXPORT_CPP CSteamAppManifest
{
    public:

    static const UInt32 MaxFileBytes = 1024 * 1024;

    static const UInt32 FlagUninstalled = 1;
    static const UInt32 FlagUpdateRequired = 2;
    static const UInt32 FlagFullyInstalled = 4;
    static const UInt32 FlagFilesMissing = 32;
    static const UInt32 FlagAppRunning = 64;
    static const UInt32 FlagFilesCorrupt = 128;
    static const UInt32 FlagUpdateRunning = 256;
    static const UInt32 FlagUpdatePaused = 512;
    static const UInt32 FlagUpdateStarted = 1024;
    static const UInt32 FlagUninstalling = 2048;
    static const UInt32 FlagValidating = 131072;
    static const UInt32 FlagAddingFiles = 262144;
    static const UInt32 FlagPreallocating = 524288;
    static const UInt32 FlagDownloading = 1048576;
    static const UInt32 FlagStaging = 2097152;
    static const UInt32 FlagCommitting = 4194304;

    UInt32 appId;                       /**< from the file; zero when it has none */
    CORE::CString name;                 /**< the display name, control characters removed */
    CORE::CString installDir;           /**< the folder name below steamapps/common; empty when it was not safe */
    UInt32 stateFlags;
    UInt64 buildId;
    UInt64 targetBuildId;
    UInt64 lastUpdated;                 /**< seconds since 1970 UTC, 0 when unknown */
    UInt64 sizeOnDisk;
    CORE::CString libraryFolder;        /**< the Steam library the manifest was found in; set by CSteamLibraryScanner */

    CSteamAppManifest( void );

    void Clear( void );

    /** Reads the text of the file. True when it has an appid; false with everything cleared otherwise. A file that is cut short gives what was read */
    bool Parse( const CORE::CString& text );

    /** The state of the app as the flags say it, see ESteamAppState */
    TSteamAppState GetState( void ) const;

    /** The client has marked the app as running (flag 64) */
    bool IsRunningFlagSet( void ) const;

    /** "<libraryFolder>/steamapps/common/<installDir>"; empty without a library or an install dir */
    CORE::CString GetInstallPath( void ) const;

    /** "appmanifest_<appid>.acf" */
    static CORE::CString MakeFileName( UInt32 appId );

    /** The app id of a file name that is "appmanifest_<digits>.acf" (not case sensitive); false for any other name */
    static bool ParseFileName( const CORE::CString& fileName, UInt32& appId );
};

typedef GUCEF::vector< CSteamAppManifest > TSteamAppManifestVector;


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace AUTHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMAPPMANIFEST_H ? */
