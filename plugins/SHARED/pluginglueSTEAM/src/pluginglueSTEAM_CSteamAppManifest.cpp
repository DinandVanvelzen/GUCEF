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

#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMKEYVALUES_H
#include "pluginglueSTEAM_CSteamKeyValues.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMKEYVALUES_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMKEYVALUES_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMLOCALDETECTOR_H
#include "pluginglueSTEAM_CSteamLocalDetector.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMLOCALDETECTOR_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMLOCALDETECTOR_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#include "pluginglueSTEAM_TextUtils.h"
#define GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H ? */

#include "pluginglueSTEAM_CSteamAppManifest.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CSteamAppManifest::MaxFileBytes;
const UInt32 CSteamAppManifest::FlagUninstalled;
const UInt32 CSteamAppManifest::FlagUpdateRequired;
const UInt32 CSteamAppManifest::FlagFullyInstalled;
const UInt32 CSteamAppManifest::FlagFilesMissing;
const UInt32 CSteamAppManifest::FlagAppRunning;
const UInt32 CSteamAppManifest::FlagFilesCorrupt;
const UInt32 CSteamAppManifest::FlagUpdateRunning;
const UInt32 CSteamAppManifest::FlagUpdatePaused;
const UInt32 CSteamAppManifest::FlagUpdateStarted;
const UInt32 CSteamAppManifest::FlagUninstalling;
const UInt32 CSteamAppManifest::FlagValidating;
const UInt32 CSteamAppManifest::FlagAddingFiles;
const UInt32 CSteamAppManifest::FlagPreallocating;
const UInt32 CSteamAppManifest::FlagDownloading;
const UInt32 CSteamAppManifest::FlagStaging;
const UInt32 CSteamAppManifest::FlagCommitting;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSteamAppManifest::CSteamAppManifest( void )
    : appId( 0 )
    , name()
    , installDir()
    , stateFlags( 0 )
    , buildId( 0 )
    , targetBuildId( 0 )
    , lastUpdated( 0 )
    , sizeOnDisk( 0 )
    , libraryFolder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSteamAppManifest::Clear( void )
{GUCEF_TRACE;

    appId = 0;
    name.Clear();
    installDir.Clear();
    stateFlags = 0;
    buildId = 0;
    targetBuildId = 0;
    lastUpdated = 0;
    sizeOnDisk = 0;
    libraryFolder.Clear();
}

/*-------------------------------------------------------------------------*/

/** The number of a text that is digits only, zero for anything else */
static UInt64
NumberOrZero( const CSteamKeyValues& values, CSteamKeyValues::TIndex block, const char* key )
{GUCEF_TRACE;

    UInt64 number = 0;
    if ( !ParseDecimal( TrimBlanks( values.GetChildValue( block, key ) ), number ) )
        return 0;
    return number;
}

/*-------------------------------------------------------------------------*/

bool
CSteamAppManifest::Parse( const CORE::CString& text )
{GUCEF_TRACE;

    const CORE::CString library = libraryFolder;
    Clear();

    CSteamKeyValues values;
    values.Parse( text );        // text that is cut short gives what was read before the cut

    const CSteamKeyValues::TIndex block = values.FindChild( CSteamKeyValues::RootIndex, "AppState" );
    if ( CSteamKeyValues::NoIndex == block || !values.IsBlock( block ) )
        return false;

    const UInt64 id = NumberOrZero( values, block, "appid" );
    if ( 0 == id || id > 0xFFFFFFFFULL )
        return false;

    appId = (UInt32) id;
    name = CSteamLocalDetector::MakeSafeName( values.GetChildValue( block, "name" ), 256 );
    const CORE::CString dir = values.GetChildValue( block, "installdir" );
    if ( IsSafePathComponent( dir ) )
        installDir = dir;
    const UInt64 flags = NumberOrZero( values, block, "StateFlags" );
    stateFlags = flags <= 0xFFFFFFFFULL ? (UInt32) flags : 0;
    buildId = NumberOrZero( values, block, "buildid" );
    targetBuildId = NumberOrZero( values, block, "TargetBuildID" );
    lastUpdated = NumberOrZero( values, block, "LastUpdated" );
    sizeOnDisk = NumberOrZero( values, block, "SizeOnDisk" );
    libraryFolder = library;
    return true;
}

/*-------------------------------------------------------------------------*/

TSteamAppState
CSteamAppManifest::GetState( void ) const
{GUCEF_TRACE;

    const UInt32 updating = FlagUpdateRunning | FlagUpdatePaused | FlagUpdateStarted | FlagValidating | FlagAddingFiles |
                            FlagPreallocating | FlagDownloading | FlagStaging | FlagCommitting;
    const bool fullyInstalled = 0 != ( stateFlags & FlagFullyInstalled );

    if ( 0 != ( stateFlags & FlagUninstalling ) )
        return STEAMAPPSTATE_UNINSTALLING;
    if ( 0 != ( stateFlags & ( FlagFilesMissing | FlagFilesCorrupt ) ) )
        return STEAMAPPSTATE_BROKEN;
    if ( 0 != ( stateFlags & updating ) )
        return fullyInstalled ? STEAMAPPSTATE_UPDATING : STEAMAPPSTATE_INSTALLING;
    if ( 0 != ( stateFlags & FlagUpdateRequired ) )
        return fullyInstalled ? STEAMAPPSTATE_UPDATE_REQUIRED : STEAMAPPSTATE_INSTALLING;
    if ( fullyInstalled )
        return STEAMAPPSTATE_INSTALLED;
    if ( 0 == stateFlags || 0 != ( stateFlags & FlagUninstalled ) )
        return STEAMAPPSTATE_NOT_INSTALLED;
    return STEAMAPPSTATE_UNKNOWN;
}

/*-------------------------------------------------------------------------*/

bool
CSteamAppManifest::IsRunningFlagSet( void ) const
{GUCEF_TRACE;

    return 0 != ( stateFlags & FlagAppRunning );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSteamAppManifest::GetInstallPath( void ) const
{GUCEF_TRACE;

    if ( libraryFolder.IsNULLOrEmpty() || installDir.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    return JoinPath( JoinPath( JoinPath( libraryFolder, "steamapps" ), "common" ), installDir );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSteamAppManifest::MakeFileName( UInt32 appId )
{GUCEF_TRACE;

    return "appmanifest_" + CORE::UInt32ToString( appId ) + ".acf";
}

/*-------------------------------------------------------------------------*/

bool
CSteamAppManifest::ParseFileName( const CORE::CString& fileName, UInt32& appId )
{GUCEF_TRACE;

    appId = 0;
    const CORE::CString name = fileName.Lowercase();
    const char* chars = name.C_String();
    if ( GUCEF_NULL == chars )
        return false;
    static const char prefix[] = "appmanifest_";
    static const char suffix[] = ".acf";
    const size_t bytes = strlen( chars );
    if ( bytes <= ( sizeof( prefix ) - 1 ) + ( sizeof( suffix ) - 1 ) )
        return false;
    if ( 0 != strncmp( chars, prefix, sizeof( prefix ) - 1 ) )
        return false;
    if ( 0 != strcmp( chars + bytes - ( sizeof( suffix ) - 1 ), suffix ) )
        return false;
    UInt64 id = 0;
    const CORE::CString digits( chars + ( sizeof( prefix ) - 1 ), (UInt32)( bytes - ( sizeof( prefix ) - 1 ) - ( sizeof( suffix ) - 1 ) ) );
    if ( !ParseDecimal( digits, id ) || 0 == id || id > 0xFFFFFFFFULL )
        return false;
    appId = (UInt32) id;
    return true;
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
