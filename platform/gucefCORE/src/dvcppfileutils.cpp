/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#ifdef __APPLE__
#include <stdlib.h>
#else
#include <malloc.h>             /* memory management */
#endif
#include <stdio.h>              /* standard I/O utils */
#include <string.h>             /* standard string utils */
#include <assert.h>
#include <limits.h>
#include <fstream>
#include <sstream>

#ifndef GUCEF_CORE_CONFIG_H
#include "gucefCORE_config.h"
#define GUCEF_CORE_CONFIG_H
#endif /* GUCEF_CORE_CONFIG_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVSTRUTILS_H
#include "dvstrutils.h"
#define GUCEF_CORE_DVSTRUTILS_H
#endif /* GUCEF_CORE_DVSTRUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

  #ifndef GUCEF_CORE_MSWINUTILS_H
  #include "gucefCORE_mswinutils.h"
  #define GUCEF_CORE_MSWINUTILS_H
  #endif /* GUCEF_CORE_MSWINUTILS_H ? */

  #ifndef GUCEF_CORE_CPPMSWINUTILS_H
  #include "gucefCORE_cppmswinutils.h"
  #define GUCEF_CORE_CPPMSWINUTILS_H
  #endif /* GUCEF_CORE_CPPMSWINUTILS_H ? */

  #include <windows.h>		/* WIN32 API */
  #include <winioctl.h>
  #include <aclapi.h>
  #include <Shlobj.h>
  #undef min
  #undef max
  /* #include <dir.h>: obsolete *//* needed for MAXFILE define */
  #include <io.h>                 /* Dir itteration: findfirst ect. */
  #include <direct.h>             /* dir tools */
  #include <fcntl.h>              /* _O_RDWR, TruncateFile() */
  #include <share.h>              /* _SH_DENYNO */
  #include <sys/stat.h>           /* _S_IREAD */
  #include "Shlwapi.h"
  #define MAX_DIR_LENGTH MAX_PATH
#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPHONEOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPADOS ) || \
       ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_TVOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_VISIONOS ) )
  /*
   *  Most functions of this file have branches for Windows and for Linux, Android and Emscripten only, and stubs that
   *  report failure (or, as SyncDirectory, success without doing anything) elsewhere: FileExists, DirExists, PathExists,
   *  CreateDirs, DeleteDir, FileSize, Get/SetFileMetaData, GetFileModificationTime, GetFileCreationTime, SyncDirectory,
   *  SetOwnerOnlyAccess, TryResolveSpecialDir, ListAvailableSpecialDirs, the storage volume functions and
   *  CFileSystemIterator among them. MoveFile, MoveFileAtomically, CreateOwnerOnlyFile and ReadOwnerOnlyFile have
   *  POSIX branches that name the Apple platforms. Until every function has an Apple branch (POSIX, st_mtimespec
   *  instead of st_mtim, F_FULLFSYNC for durability) built and tested on those platforms, the file refuses them.
   */
  #error The Apple platforms are not implemented in dvcppfileutils.cpp
#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
  #include <dirent.h>             /* needed for dirent strcture */
  #include <unistd.h>             /* POSIX utilities */
  #include <limits.h>             /* Linux OS limits */
  #include <sys/stat.h>           /* needed for stat function */
  #include <sys/time.h>           /* utimes() */
  #include <sys/statvfs.h>
  #include <errno.h>
  #include <fcntl.h>
  #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
    #include <sys/syscall.h>      /* SYS_renameat2 */
  #endif
  #define MAX_DIR_LENGTH PATH_MAX
#elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
  #include <dirent.h>  // Limited support in Emscripten
  #include <unistd.h>  // Limited support in Emscripten
  #include <limits.h>
  #include <sys/stat.h>
  #include <errno.h>
  #include <fcntl.h>
  #define MAX_DIR_LENGTH PATH_MAX
#else
  #error Unsupported OS
#endif

/*
 *  The modification and access time of a stat structure as a struct timespec: Darwin names the fields differently
 */
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
  #define GUCEF_STAT_MTIME( statstruct )   (statstruct).st_mtimespec
  #define GUCEF_STAT_ATIME( statstruct )   (statstruct).st_atimespec
#else
  #define GUCEF_STAT_MTIME( statstruct )   (statstruct).st_mtim
  #define GUCEF_STAT_ATIME( statstruct )   (statstruct).st_atim
#endif

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
  #include <android/log.h>
#endif

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )
  #include <sys/vfs.h>            /* statfs(): the type of the file system of a path */
#elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
  #include <sys/param.h>
  #include <sys/mount.h>          /* statfs(): the type of the file system of a path */
#endif

#ifndef GUCEF_CORE_GUCEF_ESSENTIALS_H
#include "gucef_essentials.h"
#define GUCEF_CORE_GUCEF_ESSENTIALS_H
#endif /* GUCEF_CORE_GUCEF_ESSENTIALS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
  #ifndef GUCEF_CORE_CANDROIDPLATFORM_H
  #include "android/gucefCORE_CAndroidPlatform.h"
  #define GUCEF_CORE_CANDROIDPLATFORM_H
  #endif /* GUCEF_CORE_CANDROIDPLATFORM_H ? */
#endif /* GUCEF_PLATFORM_ANDROID ? */

#include "dvcppfileutils.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Small helper class to hold the O/S specific data needed to repeatedly access the storage device
 *  Avoid exposing the O/S specific data objects to the public API
 */
class GUCEF_HIDDEN CStorageDeviceInfoOSDataImpl
{
    public:

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    CPdhAccess::CPdhDevicePerfStatAccess devicePerfStatAccess;

    #endif

    CStorageDeviceInfoOSDataImpl( void )
    {GUCEF_TRACE;
    }
    ~CStorageDeviceInfoOSDataImpl()
    {GUCEF_TRACE;
    }
};

/*--------------------------------------------------------------------------*/

/**
 *  Small helper class to hold the O/S specific data needed to repeatedly access the storage volume
 *  Avoid exposing the O/S specific data objects to the public API
 */
class GUCEF_HIDDEN CStorageVolumeInfoOSDataImpl
{
    public:

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    CPdhAccess::CPdhVolumePerfStatAccess volumePerfStatAccess;

    #endif

    CStorageVolumeInfoOSDataImpl( void )
    {GUCEF_TRACE;
    }
    ~CStorageVolumeInfoOSDataImpl()
    {GUCEF_TRACE;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

bool GUCEF_HIDDEN
TryToDetermineIfRunningInContainer( void )
{GUCEF_TRACE;

    // in a containerized environment we'd expect to see certain things
    // we leverage this to try and make the determination
    // do note that this code may need to evolve as the container landscape evolves
    // for now we aim for the code to support Docker and containerd

    CString cgroupInfo;
    if ( LoadTextFileAsString( "/proc/1/cgroup", cgroupInfo, true, "\n" ) )
    {
        bool hasContainerdKeyword =
                -1 < cgroupInfo.HasSubstr( "/pod", true, true ) ||
                -1 < cgroupInfo.HasSubstr( "/kube", true, true );

        if ( hasContainerdKeyword )
            return true;

        bool hasDockerKeyword =
            -1 < cgroupInfo.HasSubstr( "/docker", true, true );

        if ( hasDockerKeyword )
            return true;
    }

    return false;
}

/*--------------------------------------------------------------------------*/

bool GUCEF_HIDDEN
ParseFakeUUID( const CString& fakeUuid ,
               CString& deviceName     ,
               bool& hasVersionInfo    ,
               int& majorVersion       ,
               int& minorVersion       )
{GUCEF_TRACE;

    deviceName.Clear();
    hasVersionInfo = false;
    majorVersion = 0;
    minorVersion = 0;

    if ( fakeUuid.StartsWith( "fakeuuid:" ) )
    {
        CString remnant = fakeUuid.CutChars( 9, true, 0 );
        Int32 underscoreOffset = remnant.HasChar( '_', 0, true );
        if ( underscoreOffset < 0 )
        {
            deviceName = remnant;
            return true;
        }

        Int32 colonOffset = remnant.HasChar( ':', (UInt32) underscoreOffset, true );
        if ( colonOffset > 0 )
        {
            majorVersion = StringToInt32( remnant.SubstrFromRange( underscoreOffset+1, colonOffset ), 0 );
            minorVersion = StringToInt32( remnant.SubstrToIndex( colonOffset+1, false ), 0 );
            hasVersionInfo = true;
            return true;
        }
    }
    return false;
}

#endif

/*--------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

/**
 *  An XDG user directory (desktop, documents, downloads, ...): the environment variable when it is set, else the line of the
 *  user's user-dirs.dirs file (as desktops write it, e.g. XDG_DOWNLOAD_DIR="$HOME/Downloads"), else the home directory, which
 *  is what the XDG user directories specification falls back to
 */
static bool
TryResolveXdgUserDir( const char* key, CString& resolvedPath )
{GUCEF_TRACE;

    const char* fromEnv = getenv( key );
    if ( GUCEF_NULL != fromEnv && '\0' != *fromEnv )
    {
        resolvedPath = fromEnv;
        return true;
    }

    const char* home = getenv( "HOME" );
    const char* configHome = getenv( "XDG_CONFIG_HOME" );
    CString configFile;
    if ( GUCEF_NULL != configHome && '\0' != *configHome )
        configFile = CombinePath( configHome, "user-dirs.dirs" );
    else
    if ( GUCEF_NULL != home && '\0' != *home )
        configFile = CombinePath( home, ".config/user-dirs.dirs" );

    CString content;
    if ( !configFile.IsNULLOrEmpty() && FileExists( configFile ) && LoadTextFileAsString( configFile, content ) )
    {
        CString::StringVector lines = content.RemoveChar( '\r' ).ParseElements( '\n', false );
        CString::StringVector::iterator i = lines.begin();
        while ( i != lines.end() )
        {
            const CString line = (*i).Trim( true ).Trim( false );
            ++i;
            if ( line.IsNULLOrEmpty() || '#' == line[ 0 ] )
                continue;
            const Int32 equals = line.HasChar( '=' );
            if ( equals <= 0 || line.SubstrFromRange( 0, (UInt32) equals ).Trim( false ) != key )
                continue;

            CString value = line.SubstrFromRange( (UInt32) equals + 1, line.Length() ).Trim( true ).RemoveChar( '"' );
            if ( value.StartsWith( "$HOME" ) )
            {
                if ( GUCEF_NULL == home )
                    break;
                value = CString( home ) + value.CutChars( 5, true );
            }
            if ( !value.IsNULLOrEmpty() )
            {
                resolvedPath = value;
                return true;
            }
            break;
        }
    }

    if ( GUCEF_NULL != home && '\0' != *home )
    {
        resolvedPath = home;
        return true;
    }
    return false;
}

#endif

/*--------------------------------------------------------------------------*/

bool
TryResolveSpecialDir( TSpecialDirs dir, CString& resolvedPath )
{GUCEF_TRACE;

    resolvedPath.Clear();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )

    // An application has no HOME or XDG variables on this platform: the activity knows where its directories are
    if ( CAndroidPlatform::IsAttached() )
    {
        switch ( dir )
        {
            case SPECIALDIR_HOME_DIR:
            case SPECIALDIR_APPDATA_DIR:
            case SPECIALDIR_LOCAL_APPDATA_DIR:
                resolvedPath = CAndroidPlatform::GetInternalDataPath();
                return true;
            case SPECIALDIR_APP_CONFIG_DIR:
                resolvedPath = CAndroidPlatform::GetConfigDirPath();
                return true;
            case SPECIALDIR_CACHE_DIR:
                resolvedPath = CAndroidPlatform::GetCacheDirPath();
                return true;
            case SPECIALDIR_APP_RESOURCE_DIR:
                resolvedPath = CAndroidPlatform::GetResourceDirPath();
                return true;
            default:
            {
                // resolved like on any other platform
            }
        }
    }

    #endif /* GUCEF_PLATFORM_ANDROID ? */

    // Some we can resolve by redirecting to dedicated functions we have
    switch ( dir )
    {
        case SPECIALDIR_CURRENT_WORK_DIR:
            resolvedPath = CORE::CurrentWorkingDir();
            return true;
        case SPECIALDIR_UP_DIR:
            resolvedPath = "..";
            return true;
        case SPECIALDIR_MODULE_DIR:
            resolvedPath = CORE::ModuleDir();
            return true;
        case SPECIALDIR_TEMP_DIR:
            resolvedPath = CORE::TempDir();
            return true;
        case SPECIALDIR_APP_RESOURCE_DIR:
            resolvedPath = CORE::ModuleDir();
            return true;
        default:
        {
            // handled below, no action here on purpose
        }
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    KNOWNFOLDERID folderId;
    switch ( dir )
    {
        case SPECIALDIR_HOME_DIR:
            folderId = ::FOLDERID_Profile;
            break;
        case SPECIALDIR_LOCAL_APPDATA_DIR:
        case SPECIALDIR_CACHE_DIR:
            folderId = ::FOLDERID_LocalAppData;
            break;
        case SPECIALDIR_APPDATA_DIR:
        case SPECIALDIR_APP_CONFIG_DIR:
            folderId = FOLDERID_RoamingAppData;
            break;
        case SPECIALDIR_INTERNET_CACHE_DIR:
            folderId = FOLDERID_InternetCache;
            break;
        case SPECIALDIR_DESKTOP_DIR:
            folderId = FOLDERID_Desktop;
            break;
        case SPECIALDIR_MY_DOCUMENTS_DIR:
            folderId = FOLDERID_Documents;
            break;
        case SPECIALDIR_MY_DOWNLOADS_DIR:
            folderId = FOLDERID_Downloads;
            break;
        case SPECIALDIR_MY_MUSIC_DIR:
            folderId = FOLDERID_Music;
            break;
        case SPECIALDIR_MY_PICTURES_DIR:
            folderId = FOLDERID_Pictures;
            break;
        case SPECIALDIR_MY_VIDEO_DIR:
            folderId = FOLDERID_Videos;
            break;
        case SPECIALDIR_MY_GAMES_DIR:
            folderId = FOLDERID_Games;
            break;
        case SPECIALDIR_PROGRAMS_DIR:
            folderId = FOLDERID_Programs;
            break;
        case SPECIALDIR_X86_PROGRAMS_DIR:
            folderId = FOLDERID_ProgramFilesX86;
            break;
        case SPECIALDIR_X64_PROGRAMS_DIR:
            folderId = FOLDERID_ProgramFilesX64;
            break;
        case SPECIALDIR_RECENT_DIR:
            folderId = FOLDERID_Recent;
            break;
        case SPECIALDIR_SYSTEM_DIR:
            folderId = FOLDERID_System;
            break;
        case SPECIALDIR_USER_DIR:
            folderId = FOLDERID_UserProfiles;
            break;

        default:
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "TryResolveSpecialDir: Unsupported special directory" );
            return false;
    }

    WCHAR* path = GUCEF_NULL;
    if ( S_OK != ::SHGetKnownFolderPath( folderId, 0, GUCEF_NULL, &path ) )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "TryResolveSpecialDir: SHGetKnownFolderPath failed" );
        return false;
    }

    resolvedPath = ToString( std::wstring( path ) );
    ::CoTaskMemFree( path );
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

    const char* path = GUCEF_NULL;
    switch ( dir )
    {
        case SPECIALDIR_HOME_DIR:
            path = getenv( "HOME" );
            break;
        case SPECIALDIR_TEMP_DIR:
            path = getenv( "TMPDIR" );
            if ( GUCEF_NULL == path )
                path = getenv( "TMP" );
            if ( GUCEF_NULL == path )
                path = getenv( "TEMP" );
            break;
        case SPECIALDIR_APPDATA_DIR:
        case SPECIALDIR_LOCAL_APPDATA_DIR:
        {
            // the XDG base directory default when it is not set
            path = getenv( "XDG_DATA_HOME" );
            if ( GUCEF_NULL == path && GUCEF_NULL != getenv( "HOME" ) )
            {
                resolvedPath = CombinePath( getenv( "HOME" ), ".local/share" );
                return true;
            }
            break;
        }
        case SPECIALDIR_APP_CONFIG_DIR:
        {
            // the XDG base directory for settings, its default when it is not set
            path = getenv( "XDG_CONFIG_HOME" );
            if ( GUCEF_NULL == path && GUCEF_NULL != getenv( "HOME" ) )
            {
                resolvedPath = CombinePath( getenv( "HOME" ), ".config" );
                return true;
            }
            break;
        }
        case SPECIALDIR_INTERNET_CACHE_DIR:
        case SPECIALDIR_CACHE_DIR:
        {
            // the XDG base directory default when it is not set
            path = getenv( "XDG_CACHE_HOME" );
            if ( GUCEF_NULL == path && GUCEF_NULL != getenv( "HOME" ) )
            {
                resolvedPath = CombinePath( getenv( "HOME" ), ".cache" );
                return true;
            }
            break;
        }
        case SPECIALDIR_DESKTOP_DIR:
            return TryResolveXdgUserDir( "XDG_DESKTOP_DIR", resolvedPath );
        case SPECIALDIR_MY_DOCUMENTS_DIR:
            return TryResolveXdgUserDir( "XDG_DOCUMENTS_DIR", resolvedPath );
        case SPECIALDIR_MY_DOWNLOADS_DIR:
            return TryResolveXdgUserDir( "XDG_DOWNLOAD_DIR", resolvedPath );
        case SPECIALDIR_MY_MUSIC_DIR:
            return TryResolveXdgUserDir( "XDG_MUSIC_DIR", resolvedPath );
        case SPECIALDIR_MY_PICTURES_DIR:
            return TryResolveXdgUserDir( "XDG_PICTURES_DIR", resolvedPath );
        case SPECIALDIR_MY_VIDEO_DIR:
            return TryResolveXdgUserDir( "XDG_VIDEOS_DIR", resolvedPath );
        case SPECIALDIR_TEMPLATES_DIR:
            return TryResolveXdgUserDir( "XDG_TEMPLATES_DIR", resolvedPath );
        default:
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "TryResolveSpecialDir: Unsupported special directory" );
            return false;
    }

    if ( GUCEF_NULL != path )
    {
        resolvedPath = path;
        return true;
    }
    return false;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    /*
     *  macOS has no XDG base directories: the user's folders are the well known ones in the home directory and
     *  the per user application support, preferences and cache directories live in ~/Library
     */
    const char* home = getenv( "HOME" );
    switch ( dir )
    {
        case SPECIALDIR_HOME_DIR:
            if ( GUCEF_NULL == home || '\0' == *home )
                return false;
            resolvedPath = home;
            return true;
        case SPECIALDIR_TEMP_DIR:
        {
            const char* tmp = getenv( "TMPDIR" );
            if ( GUCEF_NULL == tmp )
                tmp = getenv( "TMP" );
            if ( GUCEF_NULL == tmp )
                tmp = getenv( "TEMP" );
            if ( GUCEF_NULL == tmp )
                return false;
            resolvedPath = tmp;
            return true;
        }
        default:
            break;
    }

    if ( GUCEF_NULL == home || '\0' == *home )
        return false;

    switch ( dir )
    {
        case SPECIALDIR_APPDATA_DIR:
        case SPECIALDIR_LOCAL_APPDATA_DIR:
            resolvedPath = CombinePath( home, "Library/Application Support" );
            return true;
        case SPECIALDIR_APP_CONFIG_DIR:
            resolvedPath = CombinePath( home, "Library/Preferences" );
            return true;
        case SPECIALDIR_INTERNET_CACHE_DIR:
        case SPECIALDIR_CACHE_DIR:
            resolvedPath = CombinePath( home, "Library/Caches" );
            return true;
        case SPECIALDIR_DESKTOP_DIR:
            resolvedPath = CombinePath( home, "Desktop" );
            return true;
        case SPECIALDIR_MY_DOCUMENTS_DIR:
            resolvedPath = CombinePath( home, "Documents" );
            return true;
        case SPECIALDIR_MY_DOWNLOADS_DIR:
            resolvedPath = CombinePath( home, "Downloads" );
            return true;
        case SPECIALDIR_MY_MUSIC_DIR:
            resolvedPath = CombinePath( home, "Music" );
            return true;
        case SPECIALDIR_MY_PICTURES_DIR:
            resolvedPath = CombinePath( home, "Pictures" );
            return true;
        case SPECIALDIR_MY_VIDEO_DIR:
            resolvedPath = CombinePath( home, "Movies" );
            return true;
        default:
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "TryResolveSpecialDir: Unsupported special directory" );
            return false;
    }

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    const char* path = GUCEF_NULL;
    switch ( dir )
    {
        case SPECIALDIR_HOME_DIR:
            path = "/home";  // Default virtual home directory in Emscripten
            break;
        case SPECIALDIR_TEMP_DIR:
            path = "/tmp";  // Default temporary directory in Emscripten
            break;
        case SPECIALDIR_APPDATA_DIR:
            path = "/appdata";  // Custom app data directory
            break;
        default:
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "TryResolveSpecialDir: Unsupported special directory for Emscripten" );
            return false;
    }

    if ( GUCEF_NULL != path )
    {
        resolvedPath = path;
        return true;
    }
    return false;

    #else

    GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "TryResolveSpecialDir: Unsupported platform" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
ListAvailableSpecialDirs( TSpecialDirSet& specialDirs )
{GUCEF_TRACE;

    // The ids TryResolveSpecialDir() handles on this platform: keep this table in step with its switch statements
    specialDirs.clear();

    // the ones resolved through dedicated functions on every platform
    specialDirs.insert( SPECIALDIR_CURRENT_WORK_DIR );
    specialDirs.insert( SPECIALDIR_UP_DIR );
    specialDirs.insert( SPECIALDIR_MODULE_DIR );
    specialDirs.insert( SPECIALDIR_TEMP_DIR );
    specialDirs.insert( SPECIALDIR_APP_RESOURCE_DIR );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    static const TSpecialDirs platformDirs[] = { SPECIALDIR_HOME_DIR, SPECIALDIR_LOCAL_APPDATA_DIR, SPECIALDIR_CACHE_DIR, SPECIALDIR_APPDATA_DIR, SPECIALDIR_APP_CONFIG_DIR,
                                                 SPECIALDIR_INTERNET_CACHE_DIR, SPECIALDIR_DESKTOP_DIR, SPECIALDIR_MY_DOCUMENTS_DIR,
                                                 SPECIALDIR_MY_DOWNLOADS_DIR, SPECIALDIR_MY_MUSIC_DIR, SPECIALDIR_MY_PICTURES_DIR,
                                                 SPECIALDIR_MY_VIDEO_DIR, SPECIALDIR_MY_GAMES_DIR, SPECIALDIR_PROGRAMS_DIR,
                                                 SPECIALDIR_X86_PROGRAMS_DIR, SPECIALDIR_X64_PROGRAMS_DIR, SPECIALDIR_RECENT_DIR,
                                                 SPECIALDIR_SYSTEM_DIR, SPECIALDIR_USER_DIR };

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

    static const TSpecialDirs platformDirs[] = { SPECIALDIR_HOME_DIR, SPECIALDIR_APPDATA_DIR, SPECIALDIR_LOCAL_APPDATA_DIR, SPECIALDIR_APP_CONFIG_DIR,
                                                 SPECIALDIR_INTERNET_CACHE_DIR, SPECIALDIR_CACHE_DIR, SPECIALDIR_DESKTOP_DIR,
                                                 SPECIALDIR_MY_DOCUMENTS_DIR, SPECIALDIR_MY_DOWNLOADS_DIR, SPECIALDIR_MY_MUSIC_DIR,
                                                 SPECIALDIR_MY_PICTURES_DIR, SPECIALDIR_MY_VIDEO_DIR, SPECIALDIR_TEMPLATES_DIR };

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    static const TSpecialDirs platformDirs[] = { SPECIALDIR_HOME_DIR, SPECIALDIR_APPDATA_DIR, SPECIALDIR_LOCAL_APPDATA_DIR, SPECIALDIR_APP_CONFIG_DIR,
                                                 SPECIALDIR_INTERNET_CACHE_DIR, SPECIALDIR_CACHE_DIR, SPECIALDIR_DESKTOP_DIR,
                                                 SPECIALDIR_MY_DOCUMENTS_DIR, SPECIALDIR_MY_DOWNLOADS_DIR, SPECIALDIR_MY_MUSIC_DIR,
                                                 SPECIALDIR_MY_PICTURES_DIR, SPECIALDIR_MY_VIDEO_DIR };

    #endif

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    for ( size_t i=0; i<sizeof( platformDirs ) / sizeof( platformDirs[ 0 ] ); ++i )
        specialDirs.insert( platformDirs[ i ] );
    #endif

    return true;
}

/*-------------------------------------------------------------------------*/

const char*
SpecialDirToString( TSpecialDirs dir )
{GUCEF_TRACE;

    switch ( dir )
    {
        case SPECIALDIR_UNSPECIFIED:            return "SPECIALDIR_UNSPECIFIED";
        case SPECIALDIR_CURRENT_WORK_DIR:       return "SPECIALDIR_CURRENT_WORK_DIR";
        case SPECIALDIR_UP_DIR:                 return "SPECIALDIR_UP_DIR";
        case SPECIALDIR_MODULE_DIR:             return "SPECIALDIR_MODULE_DIR";
        case SPECIALDIR_TEMP_DIR:               return "SPECIALDIR_TEMP_DIR";
        case SPECIALDIR_HOME_DIR:               return "SPECIALDIR_HOME_DIR";
        case SPECIALDIR_SYSTEM_DIR:             return "SPECIALDIR_SYSTEM_DIR";
        case SPECIALDIR_USER_DIR:               return "SPECIALDIR_USER_DIR";
        case SPECIALDIR_APPDATA_DIR:            return "SPECIALDIR_APPDATA_DIR";
        case SPECIALDIR_COMMON_APPDATA_DIR:     return "SPECIALDIR_COMMON_APPDATA_DIR";
        case SPECIALDIR_DESKTOP_DIR:            return "SPECIALDIR_DESKTOP_DIR";
        case SPECIALDIR_FAVORITES_DIR:          return "SPECIALDIR_FAVORITES_DIR";
        case SPECIALDIR_STARTMENU_DIR:          return "SPECIALDIR_STARTMENU_DIR";
        case SPECIALDIR_PROGRAMS_DIR:           return "SPECIALDIR_PROGRAMS_DIR";
        case SPECIALDIR_X86_PROGRAMS_DIR:       return "SPECIALDIR_X86_PROGRAMS_DIR";
        case SPECIALDIR_X64_PROGRAMS_DIR:       return "SPECIALDIR_X64_PROGRAMS_DIR";
        case SPECIALDIR_RECENT_DIR:             return "SPECIALDIR_RECENT_DIR";
        case SPECIALDIR_TEMPLATES_DIR:          return "SPECIALDIR_TEMPLATES_DIR";
        case SPECIALDIR_LOCAL_APPDATA_DIR:      return "SPECIALDIR_LOCAL_APPDATA_DIR";
        case SPECIALDIR_INTERNET_CACHE_DIR:     return "SPECIALDIR_INTERNET_CACHE_DIR";
        case SPECIALDIR_COOKIES_DIR:            return "SPECIALDIR_COOKIES_DIR";
        case SPECIALDIR_HISTORY_DIR:            return "SPECIALDIR_HISTORY_DIR";
        case SPECIALDIR_PROFILE_DIR:            return "SPECIALDIR_PROFILE_DIR";
        case SPECIALDIR_WINDOWS_DIR:            return "SPECIALDIR_WINDOWS_DIR";
        case SPECIALDIR_SYSTEM32_DIR:           return "SPECIALDIR_SYSTEM32_DIR";
        case SPECIALDIR_PROGRAM_FILES_DIR:      return "SPECIALDIR_PROGRAM_FILES_DIR";
        case SPECIALDIR_COMMON_FILES_DIR:       return "SPECIALDIR_COMMON_FILES_DIR";
        case SPECIALDIR_MY_DOCUMENTS_DIR:       return "SPECIALDIR_MY_DOCUMENTS_DIR";
        case SPECIALDIR_MY_PICTURES_DIR:        return "SPECIALDIR_MY_PICTURES_DIR";
        case SPECIALDIR_MY_MUSIC_DIR:           return "SPECIALDIR_MY_MUSIC_DIR";
        case SPECIALDIR_MY_VIDEO_DIR:           return "SPECIALDIR_MY_VIDEO_DIR";
        case SPECIALDIR_MY_GAMES_DIR:           return "SPECIALDIR_MY_GAMES_DIR";
        case SPECIALDIR_MY_RECENT_DIR:          return "SPECIALDIR_MY_RECENT_DIR";
        case SPECIALDIR_MY_SEARCHES_DIR:        return "SPECIALDIR_MY_SEARCHES_DIR";
        case SPECIALDIR_MY_FAVORITES_DIR:       return "SPECIALDIR_MY_FAVORITES_DIR";
        case SPECIALDIR_MY_DOWNLOADS_DIR:       return "SPECIALDIR_MY_DOWNLOADS_DIR";
        case SPECIALDIR_CACHE_DIR:              return "SPECIALDIR_CACHE_DIR";
        case SPECIALDIR_APP_CONFIG_DIR:         return "SPECIALDIR_APP_CONFIG_DIR";
        case SPECIALDIR_APP_RESOURCE_DIR:       return "SPECIALDIR_APP_RESOURCE_DIR";
        default:                                return "SPECIALDIR_UNKNOWN";
    }
}

/*-------------------------------------------------------------------------*/

CDateTime
GetFileModificationTime( const CString& path )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    std::wstring wFilepath = ToWString( path );

    ::WIN32_FILE_ATTRIBUTE_DATA data;
    if ( 0 != ::GetFileAttributesExW( wFilepath.c_str(), GetFileExInfoStandard, &data ) )
    {
        return CDateTime( data.ftLastWriteTime );
    }
    return -1;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    struct stat buf;

    /* Get File Statistics for stat.c. */
    if( stat( path.C_String(), &buf ) == 0 )
    {
        /* get the date/time last modified */
        return CDateTime( buf.st_mtime, true );
    }
    return -1;

    #else

    /*
     *  Unsupported platform
     */
    return CDateTime();

    #endif
}


/*-------------------------------------------------------------------------*/

CDateTime
GetFileCreationTime( const CString& path )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    std::wstring wFilepath = ToWString( path );

    WIN32_FILE_ATTRIBUTE_DATA data;
    if ( 0 != GetFileAttributesExW( wFilepath.c_str(), GetFileExInfoStandard, &data ) )
    {
        return CDateTime( data.ftCreationTime );
    }
    return -1;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    struct stat buf;

    /* Get File Statistics for stat.c. */
    if( stat( path.C_String(), &buf ) == 0 )
    {
        /* get the date/time the file was created */
        return CDateTime( buf.st_ctime, true );
    }
    return -1;

    #else

    /*
     *  Unsupported platform
     */
    return CDateTime();

    #endif
}

/*-------------------------------------------------------------------------*/

bool
SetFileMetaData( const CString& filePath           ,
                 const CResourceMetaData& metaData )
{GUCEF_TRACE;

    if ( FileExists( filePath ) )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        bool totalSuccess = true;
        std::wstring wFilepath = ToWString( filePath );

        // Get the current file attributes
        // we only want to change the flags we have and keep the rest as-is
        CResourceMetaData originalMetaData;
        if ( !GetFileMetaData( filePath, originalMetaData ) )
            return false;

        WIN32_FILE_ATTRIBUTE_DATA data;
        memset( &data, 0, sizeof data );

        // Convert boolean flags to file attribute flags
        if ( metaData.hasIsHidden ) { metaData.isHidden ? data.dwFileAttributes |= FILE_ATTRIBUTE_HIDDEN : data.dwFileAttributes &= ~FILE_ATTRIBUTE_HIDDEN; }
        else { originalMetaData.isHidden ? data.dwFileAttributes |= FILE_ATTRIBUTE_HIDDEN : data.dwFileAttributes &= ~FILE_ATTRIBUTE_HIDDEN; }

        if ( metaData.hasIsReadOnly ) { metaData.isReadOnly ? data.dwFileAttributes |= FILE_ATTRIBUTE_READONLY : data.dwFileAttributes &= ~FILE_ATTRIBUTE_READONLY; }
        else { originalMetaData.isReadOnly ? data.dwFileAttributes |= FILE_ATTRIBUTE_READONLY : data.dwFileAttributes &= ~FILE_ATTRIBUTE_READONLY; }

        if ( metaData.hasIsSystemResource ) { metaData.isSystemResource ? data.dwFileAttributes |= FILE_ATTRIBUTE_SYSTEM : data.dwFileAttributes &= ~FILE_ATTRIBUTE_SYSTEM; }
        else { originalMetaData.isSystemResource ? data.dwFileAttributes |= FILE_ATTRIBUTE_SYSTEM : data.dwFileAttributes &= ~FILE_ATTRIBUTE_SYSTEM; }

        if ( metaData.hasIsArchive ) { metaData.isArchive ? data.dwFileAttributes |= FILE_ATTRIBUTE_ARCHIVE : data.dwFileAttributes &= ~FILE_ATTRIBUTE_ARCHIVE; }
        else { originalMetaData.isArchive ? data.dwFileAttributes |= FILE_ATTRIBUTE_ARCHIVE : data.dwFileAttributes &= ~FILE_ATTRIBUTE_ARCHIVE; }

        if ( metaData.hasIsCompressed ) { metaData.isCompressed ? data.dwFileAttributes |= FILE_ATTRIBUTE_COMPRESSED : data.dwFileAttributes &= ~FILE_ATTRIBUTE_COMPRESSED; }
        else { originalMetaData.isCompressed ? data.dwFileAttributes |= FILE_ATTRIBUTE_COMPRESSED : data.dwFileAttributes &= ~FILE_ATTRIBUTE_COMPRESSED; }

        if ( metaData.hasIsEncrypted ) { metaData.isEncrypted ? data.dwFileAttributes |= FILE_ATTRIBUTE_ENCRYPTED : data.dwFileAttributes &= ~FILE_ATTRIBUTE_ENCRYPTED; }
        else { originalMetaData.isEncrypted ? data.dwFileAttributes |= FILE_ATTRIBUTE_ENCRYPTED : data.dwFileAttributes &= ~FILE_ATTRIBUTE_ENCRYPTED; }

        if ( metaData.hasIsTemporary ) { metaData.isTemporary ? data.dwFileAttributes |= FILE_ATTRIBUTE_TEMPORARY : data.dwFileAttributes &= ~FILE_ATTRIBUTE_TEMPORARY; }
        else { originalMetaData.isTemporary ? data.dwFileAttributes |= FILE_ATTRIBUTE_TEMPORARY : data.dwFileAttributes &= ~FILE_ATTRIBUTE_TEMPORARY; }

        //if ( metaData.hasIsOffline ) { metaData.isOffline ? data.dwFileAttributes |= FILE_ATTRIBUTE_OFFLINE : data.dwFileAttributes &= ~FILE_ATTRIBUTE_OFFLINE; }
        //else
             { originalMetaData.hasIsOffline ? data.dwFileAttributes |= FILE_ATTRIBUTE_OFFLINE : data.dwFileAttributes &= ~FILE_ATTRIBUTE_OFFLINE; }

        // Set the new file attributes
        BOOL result = ::SetFileAttributesW( wFilepath.c_str(), data.dwFileAttributes );
        if ( 0 == result )
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "SetFileMetaData: SetFileAttributesW failed with error code: " + ToString( (UInt32) ::GetLastError() ) );
            totalSuccess = false;
        }

        // Convert date time to windows file time as needed
        metaData.hasCreationDateTime ? data.ftCreationTime = metaData.creationDateTime.ToWindowsFiletime() : data.ftCreationTime = originalMetaData.creationDateTime.ToWindowsFiletime();
        metaData.hasModifiedDateTime ? data.ftLastWriteTime = metaData.modifiedDateTime.ToWindowsFiletime() : data.ftLastWriteTime = originalMetaData.modifiedDateTime.ToWindowsFiletime();
        metaData.hasLastAccessedDateTime ? data.ftLastAccessTime = metaData.lastAccessedDateTime.ToWindowsFiletime() : data.ftLastAccessTime = originalMetaData.lastAccessedDateTime.ToWindowsFiletime();

        // Open the file for writing attributes without needing a handle for data read/write operations
        // we dont want to touch the file contents
        HANDLE hFile = ::CreateFileW( wFilepath.c_str(), FILE_WRITE_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, GUCEF_NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, GUCEF_NULL );
        if ( INVALID_HANDLE_VALUE != hFile )
        {
            if ( 0 == ::SetFileTime( hFile, &data.ftCreationTime, &data.ftLastAccessTime, &data.ftLastWriteTime ) )
            {
                GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "SetFileMetaData: SetFileTime failed with error code: " + ToString( (UInt32) ::GetLastError() ) );
                totalSuccess = false;
            }
            ::CloseHandle( hFile );
            hFile = INVALID_HANDLE_VALUE;
        }
        else
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "SetFileMetaData: CreateFileW for FILE_WRITE_ATTRIBUTES failed with error code: " + ToString( (UInt32) ::GetLastError() ) );
            totalSuccess = false;
        }

        return totalSuccess;

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        // Of what the meta data can say, POSIX file systems keep the times and the execute permission. The other
        // attributes (hidden, system, archive, ...) have no place there: they are ignored and are no failure
        struct stat buf;
        if ( 0 != ::stat( filePath.C_String(), &buf ) )
            return false;

        bool totalSuccess = true;

        if ( metaData.hasIsExecutable && S_ISREG( buf.st_mode ) )
        {
            // the execute permission goes where the read permission is, as 'chmod +x' does without a umask
            const mode_t mode = buf.st_mode & 07777;
            const mode_t executeBits = ( ( mode & S_IRUSR ) ? S_IXUSR : 0 ) | ( ( mode & S_IRGRP ) ? S_IXGRP : 0 ) | ( ( mode & S_IROTH ) ? S_IXOTH : 0 );
            const mode_t newMode = metaData.isExecutable ? ( mode | executeBits ) : ( mode & ~( S_IXUSR | S_IXGRP | S_IXOTH ) );
            if ( newMode != mode && 0 != ::chmod( filePath.C_String(), newMode ) )
            {
                GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "SetFileMetaData: chmod failed with error code: " + ToString( (Int32) errno ) );
                totalSuccess = false;
            }
        }

        if ( metaData.hasModifiedDateTime || metaData.hasLastAccessedDateTime )
        {
            struct timeval times[ 2 ];
            times[ 0 ].tv_sec = (time_t) GUCEF_STAT_ATIME( buf ).tv_sec;
            times[ 0 ].tv_usec = (suseconds_t) ( GUCEF_STAT_ATIME( buf ).tv_nsec / 1000 );
            times[ 1 ].tv_sec = (time_t) GUCEF_STAT_MTIME( buf ).tv_sec;
            times[ 1 ].tv_usec = (suseconds_t) ( GUCEF_STAT_MTIME( buf ).tv_nsec / 1000 );

            if ( metaData.hasLastAccessedDateTime )
            {
                const UInt64 ms = metaData.lastAccessedDateTime.ToUnixEpochBasedTicksInMillisecs();
                times[ 0 ].tv_sec = (time_t) ( ms / 1000 );
                times[ 0 ].tv_usec = (suseconds_t) ( ( ms % 1000 ) * 1000 );
            }
            if ( metaData.hasModifiedDateTime )
            {
                const UInt64 ms = metaData.modifiedDateTime.ToUnixEpochBasedTicksInMillisecs();
                times[ 1 ].tv_sec = (time_t) ( ms / 1000 );
                times[ 1 ].tv_usec = (suseconds_t) ( ( ms % 1000 ) * 1000 );
            }
            if ( 0 != ::utimes( filePath.C_String(), times ) )
            {
                GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "SetFileMetaData: utimes failed with error code: " + ToString( (Int32) errno ) );
                totalSuccess = false;
            }
        }

        return totalSuccess;

        #else

        /*
         *  Unsupported platform
         */
        return false;

        #endif
    }

    // Cannot set meta-data on a non-existing file
    return false;
}

/*-------------------------------------------------------------------------*/

bool
GetFileMetaData( const CString& filePath     ,
                 CResourceMetaData& metaData )
{GUCEF_TRACE;

    metaData.Clear();

    // a directory has its times and attributes as well: CNativeFileSystemAccess asks for those of directories
    if ( FileExists( filePath ) || DirExists( filePath ) )
    {
        metaData.resourceExists = true;

        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        std::wstring wFilepath = ToWString( filePath );

        WIN32_FILE_ATTRIBUTE_DATA data;
        if ( 0 != ::GetFileAttributesExW( wFilepath.c_str(), GetFileExInfoStandard, &data ) )
        {
            metaData.creationDateTime = CDateTime( data.ftCreationTime );
            metaData.hasCreationDateTime = true;
            metaData.modifiedDateTime = CDateTime( data.ftLastWriteTime );
            metaData.hasModifiedDateTime = true;
            metaData.lastAccessedDateTime = CDateTime( data.ftLastAccessTime );
            metaData.hasLastAccessedDateTime = true;

            ULARGE_INTEGER ul; // <- we use this struct for byte allignment
            ul.HighPart = data.nFileSizeHigh;
            ul.LowPart = data.nFileSizeLow;
            metaData.resourceSizeInBytes = (UInt64) ul.QuadPart;
            metaData.hasResourceSizeInBytes = true;

            data.dwFileAttributes & FILE_ATTRIBUTE_READONLY ? metaData.isReadOnly = true : metaData.isReadOnly = false;
            metaData.hasIsReadOnly = true;
            data.dwFileAttributes & FILE_ATTRIBUTE_HIDDEN ? metaData.isHidden = true : metaData.isHidden = false;
            metaData.hasIsHidden = true;
            data.dwFileAttributes & FILE_ATTRIBUTE_SYSTEM || data.dwFileAttributes & FILE_ATTRIBUTE_DEVICE ? metaData.isSystemResource = true : metaData.isSystemResource = false;
            metaData.hasIsSystemResource = true;
            data.dwFileAttributes & FILE_ATTRIBUTE_ARCHIVE ? metaData.isArchive = true : metaData.isArchive = false;
            metaData.hasIsArchive = true;
            data.dwFileAttributes & FILE_ATTRIBUTE_COMPRESSED ? metaData.isCompressed = true : metaData.isCompressed = false;
            metaData.hasIsCompressed = true;
            data.dwFileAttributes & FILE_ATTRIBUTE_ENCRYPTED ? metaData.isEncrypted = true : metaData.isEncrypted = false;
            metaData.hasIsEncrypted = true;
            data.dwFileAttributes & FILE_ATTRIBUTE_TEMPORARY ? metaData.isTemporary = true : metaData.isTemporary = false;
            metaData.hasIsTemporary = true;
            data.dwFileAttributes & FILE_ATTRIBUTE_OFFLINE ? metaData.isOffline = true : metaData.isOffline = false;
            metaData.hasIsOffline = true;
            // a reparse point is a symbolic link or a junction when its tag says so (the tag of the find data of
            // the path), others (a placeholder of a cloud file, a deduplicated file, a mount point of a volume) are none
            metaData.isSymlink = false;
            if ( 0 != ( data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT ) )
            {
                WIN32_FIND_DATAW findData;
                HANDLE findHandle = ::FindFirstFileW( wFilepath.c_str(), &findData );
                if ( INVALID_HANDLE_VALUE != findHandle )
                {
                    metaData.isSymlink = IO_REPARSE_TAG_SYMLINK == findData.dwReserved0 || IO_REPARSE_TAG_MOUNT_POINT == findData.dwReserved0;
                    ::FindClose( findHandle );
                }
            }
            metaData.hasIsSymlink = true;
        }
        else
        {
            // Failed to get file attributes.
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "GetFileMetaData: GetFileAttributesExW failed with error code: " + ToString( (UInt32) ::GetLastError() ) );
        }

        // true no matter what since access rights also factor into it
        // the meta data class has its own flags
        return true;

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        struct stat buf;

        // Get File Statistics for stat.c.
        if( stat( filePath.C_String(), &buf ) == 0 )
        {
            metaData.creationDateTime = CDateTime( buf.st_ctime, true );
            metaData.hasCreationDateTime = true;
            metaData.modifiedDateTime = CDateTime( GUCEF_STAT_MTIME( buf ), true );
            metaData.hasModifiedDateTime = true;
            metaData.lastAccessedDateTime = CDateTime( GUCEF_STAT_ATIME( buf ), true );
            metaData.hasLastAccessedDateTime = true;
            metaData.resourceSizeInBytes = (UInt64) buf.st_size;
            metaData.hasResourceSizeInBytes = true;

            // the execute permission of the owner: of a file, a directory has it to be entered
            if ( S_ISREG( buf.st_mode ) )
            {
                metaData.hasIsExecutable = true;
                metaData.isExecutable = 0 != ( buf.st_mode & S_IXUSR );
            }

            // stat() followed a link to what it points to: lstat() looks at the path itself
            struct stat linkBuf;
            if ( 0 == ::lstat( filePath.C_String(), &linkBuf ) )
            {
                metaData.hasIsSymlink = true;
                metaData.isSymlink = S_ISLNK( linkBuf.st_mode );
            }
        }

        // true no matter what since access rights also factor into it
        // the meta data class has its own flags
        return true;

        #else

        /*
         *  Unsupported platform
         */
        return false;

        #endif
    }
    else
    {
        metaData.resourceExists = false;
        return false;
    }
}

/*-------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

static int
recursive_mkdir(const char* dir, int accessPerms)
{
    GUCEF_TRACE;

    char tmp[PATH_MAX];
    char* p = GUCEF_NULL;
    size_t len;
    int retValue = 0;

    snprintf(tmp, sizeof(tmp), "%s", dir);
    len = strlen(tmp);
    if (tmp[len - 1] == '/')
    {
        tmp[len - 1] = 0;
    }
    for (p = tmp + 1; *p; ++p)
    {
        if (*p == '/')
        {
            *p = 0;
            retValue = mkdir(tmp, accessPerms);
            if (0 != retValue)
            {
                if (EEXIST != errno)
                {
                    return retValue;
                }
            }
            *p = '/';
        }
    }
    retValue = mkdir(tmp, accessPerms);
    if (0 != retValue)
    {
        if (EEXIST != errno)
        {
            return retValue;
        }
        else return 0;
    }
    return retValue;
}

#endif

/*-------------------------------------------------------------------------*/

bool
CreateDirs( const CString& path )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return false;

    CString actualPath = RelativePath( path );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // On Windows we have to take drive letter path syntax into account
    Int32 driveLetterSegIndex = actualPath.HasSubstr( ":\\", true );
    Int32 dirSepCharIndex = -1;
    if ( driveLetterSegIndex > 0 )
        dirSepCharIndex = actualPath.HasChar( GUCEF_DIRSEPCHAR, (UInt32) driveLetterSegIndex+3, true );
    else
        dirSepCharIndex = actualPath.HasChar( GUCEF_DIRSEPCHAR, true );

    while ( dirSepCharIndex >= 0 )
    {
        CString dirSegment = actualPath.SubstrToIndex( (UInt32) dirSepCharIndex, true );
        std::wstring wDirSegment = ToWString( dirSegment );
        if ( FALSE == ::CreateDirectoryW( wDirSegment.c_str(), GUCEF_NULL ) && ::GetLastError() != ERROR_ALREADY_EXISTS )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CreateDirs: Unable to create dir: \"" + dirSegment + "\" ErrorCode=" + ToString( (UInt32) ::GetLastError() ) );
            return false;
        }

        dirSepCharIndex = actualPath.HasChar( GUCEF_DIRSEPCHAR, dirSepCharIndex+1, true );
    }

    std::wstring wActualPath = ToWString( actualPath );
    if ( FALSE == ::CreateDirectoryW( wActualPath.c_str(), GUCEF_NULL ) && ::GetLastError() != ERROR_ALREADY_EXISTS )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CreateDirs: Unable to create dir: \"" + actualPath + "\" ErrorCode=" + ToString( (UInt32) ::GetLastError() ) );
        return false;
    }
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    int accessPerms = 0777;

    Int32 dirSepCharIndex = actualPath.HasChar( GUCEF_DIRSEPCHAR, true );
    while ( dirSepCharIndex >= 0 )
    {
        // Note that for an absolute path the first separator is the root dir which always exists
        if ( dirSepCharIndex > 0 )
        {
            CString dirSegment = actualPath.SubstrToIndex( (UInt32) dirSepCharIndex, true );
            if ( 0 != ::mkdir( dirSegment.C_String(), accessPerms ) && EEXIST != errno )
            {
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CreateDirs: Unable to create dir: \"" + dirSegment + "\" ErrorCode=" + ToString( (UInt32) errno ) );
                return false;
            }
        }

        // continue the search after the current separator
        dirSepCharIndex = actualPath.HasChar( GUCEF_DIRSEPCHAR, (UInt32) dirSepCharIndex+1, true );
    }

    if ( 0 != ::mkdir( actualPath.C_String(), accessPerms ) && EEXIST != errno )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CreateDirs: Unable to create dir: \"" + actualPath + "\" ErrorCode=" + ToString( (UInt32) errno ) );
        return false;
    }
    return true;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    int accessPerms = 0777;

    Int32 dirSepCharIndex = actualPath.HasChar( GUCEF_DIRSEPCHAR, true );
    while ( dirSepCharIndex >= 0 )
    {
        // Note that for an absolute path the first separator is the root dir which always exists
        if ( dirSepCharIndex > 0 )
        {
            CString dirSegment = actualPath.SubstrToIndex( (UInt32) dirSepCharIndex, true );
            if ( 0 != ::mkdir( dirSegment.C_String(), accessPerms ) && EEXIST != errno )
            {
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CreateDirs: Unable to create dir: \"" + dirSegment + "\" ErrorCode=" + ToString( (UInt32) errno ) );
                return false;
            }
        }

        // continue the search after the current separator
        dirSepCharIndex = actualPath.HasChar( GUCEF_DIRSEPCHAR, (UInt32) dirSepCharIndex+1, true );
    }

    if ( 0 != ::mkdir( actualPath.C_String(), accessPerms ) && EEXIST != errno )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "CreateDirs: Unable to create dir: \"" + actualPath + "\" ErrorCode=" + ToString( (UInt32) errno ) );
        return false;
    }
    return true;

    #else

    /*
     *	Unsupported O/S build
     */
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "CreateDirs: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
DeleteFile( const CString& path )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )

    CString actualPath = RelativePath( path );
    return 0 == ::unlink( actualPath.C_String() );

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    CString actualPath = RelativePath( path );
    if ( ::MultiByteToWideChar( CP_UTF8, MB_ERR_INVALID_CHARS, actualPath.C_String(), -1, NULL, 0 ) > 0 )
        return FALSE != ::DeleteFileW( ToWString( actualPath ).c_str() );
    return 0 != Delete_File( actualPath.C_String() );

    #else

    CString actualPath = RelativePath( path );
    return 0 != Delete_File( actualPath.C_String() );

    #endif
}

/*-------------------------------------------------------------------------*/

/** Whether two paths are one file, also when one is reached through a link */
static bool
IsSameFile( const CString& pathA, const CString& pathB )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    bool isSame = false;
    const DWORD shareMode = FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE;
    HANDLE fileA = ::CreateFileW( ToWString( RelativePath( pathA ) ).c_str(), 0, shareMode, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
    HANDLE fileB = ::CreateFileW( ToWString( RelativePath( pathB ) ).c_str(), 0, shareMode, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
    if ( INVALID_HANDLE_VALUE != fileA && INVALID_HANDLE_VALUE != fileB )
    {
        BY_HANDLE_FILE_INFORMATION infoA;
        BY_HANDLE_FILE_INFORMATION infoB;
        isSame = FALSE != ::GetFileInformationByHandle( fileA, &infoA ) &&
                 FALSE != ::GetFileInformationByHandle( fileB, &infoB ) &&
                 infoA.dwVolumeSerialNumber == infoB.dwVolumeSerialNumber &&
                 infoA.nFileIndexHigh == infoB.nFileIndexHigh &&
                 infoA.nFileIndexLow == infoB.nFileIndexLow;
    }
    if ( INVALID_HANDLE_VALUE != fileA ) ::CloseHandle( fileA );
    if ( INVALID_HANDLE_VALUE != fileB ) ::CloseHandle( fileB );
    return isSame;

    #else

    struct stat infoA;
    struct stat infoB;
    return 0 == ::stat( RelativePath( pathA ).C_String(), &infoA ) &&
           0 == ::stat( RelativePath( pathB ).C_String(), &infoB ) &&
           infoA.st_dev == infoB.st_dev                            &&
           infoA.st_ino == infoB.st_ino;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CopyFile( const CString& sourcePath      ,
          const CString& destinationPath ,
          const bool overwrite           )
{GUCEF_TRACE;

    if ( !overwrite && FileExists( destinationPath ) )
        return false;
    if ( IsSameFile( sourcePath, destinationPath ) )
        return false;   // opening the destination for writing would empty the source
    CFileAccess source( sourcePath, "rb" );
    if ( !source.IsValid() )
        return false;
    CFileAccess destination( destinationPath, "wb" );
    if ( !destination.IsValid() )
        return false;

    char buffer[ 65536 ];
    UInt32 read = 0;
    while ( 0 < ( read = source.Read( buffer, 1, sizeof( buffer ) ) ) )
    {
        if ( read != destination.Write( buffer, 1, read ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
MoveFile( const CString& oldPath ,
          const CString& newPath ,
          const bool overwrite   )
{GUCEF_TRACE;

    CString actualOldPath = RelativePath( oldPath );
    CString actualNewPath = RelativePath( newPath );

    if ( !CreatePathDirectories( actualNewPath ) )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    std::wstring wActualOldPath = ToWString( actualOldPath );
    std::wstring wActualNewPath = ToWString( actualNewPath );

    DWORD flags = MOVEFILE_WRITE_THROUGH | MOVEFILE_COPY_ALLOWED;
    if ( overwrite )
        flags = flags | MOVEFILE_REPLACE_EXISTING;

    BOOL result = ::MoveFileExW( wActualOldPath.c_str(), wActualNewPath.c_str(), flags );
    if ( result != TRUE )
    {
        GUCEF_WARNING_LOG( LOGLEVEL_BELOW_NORMAL, "MoveFile: MoveFileExW failed with error code: " +
            ToString( (UInt32) ::GetLastError() ) );
    }
    return result == TRUE;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || \
           ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPHONEOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPADOS ) || \
           ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_TVOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_VISIONOS ) )

    // POSIX rename() replaces an existing target atomically: a reader of the path sees the old file or the new one,
    // never a partial file, and a reader holding the old file open keeps reading the old one
    struct stat originalPermissions;
    if ( 0 != ::stat( actualOldPath.C_String(), &originalPermissions ) )
        return 0;

    // rename() always replaces an existing target, honor the caller's wishes
    if ( !overwrite && FileExists( actualNewPath ) )
        return 0;

    // rename() works on directory entries: a file needs no permission of its own and keeps its mode. A directory moved
    // to another parent needs write permission on itself (its ".." entry): its owner gets it for the move only
    const mode_t originalMode = originalPermissions.st_mode & 07777;
    const bool grantDirectoryWrite = S_ISDIR( originalPermissions.st_mode ) && 0 == ( originalMode & S_IWUSR );
    if ( grantDirectoryWrite )
        ::chmod( actualOldPath.C_String(), originalMode | S_IWUSR );

    if ( 0 != ::rename( actualOldPath.C_String(), actualNewPath.C_String() ) )
    {
        if ( grantDirectoryWrite )
            ::chmod( actualOldPath.C_String(), originalMode );
        return 0;
    }

    if ( grantDirectoryWrite )
        ::chmod( actualNewPath.C_String(), originalMode );
    return 1;

    #else

    // catch all expensive implementation, not an atomic replace
    if ( CopyFile( actualOldPath, actualNewPath, overwrite ) )
        return DeleteFile( actualOldPath );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || \
     ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

/**
 *  Renames a regular file in one step without replacing what is at the new path: an entry that another process or
 *  thread makes at the new path at the same time makes it fail instead of being replaced. The kernel decides that, no
 *  check before the rename: renameat2() with RENAME_NOREPLACE on Linux and Android, renamex_np() with RENAME_EXCL on
 *  macOS. A file system that refuses those gets a hard link at the new path (link() never replaces an entry) and the
 *  old name is removed. Only a file system that offers neither (FAT, some network and FUSE file systems) falls back to
 *  a check followed by rename(), which a writer racing for the same name can still beat.
 */
static bool
RenameWithoutReplace( const char* oldPath, const char* newPath )
{GUCEF_TRACE;

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) ) && defined( SYS_renameat2 )

    // the C library may predate its renameat2() wrapper: the system call itself, with the value of the kernel flag
    #ifndef RENAME_NOREPLACE
    #define RENAME_NOREPLACE ( 1 << 0 )
    #endif
    if ( 0 == ::syscall( SYS_renameat2, AT_FDCWD, oldPath, AT_FDCWD, newPath, RENAME_NOREPLACE ) )
        return true;
    if ( EINVAL != errno && ENOSYS != errno && ENOTSUP != errno && EOPNOTSUPP != errno )
        return false;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) && defined( RENAME_EXCL )

    if ( 0 == ::renamex_np( oldPath, newPath, RENAME_EXCL ) )
        return true;
    if ( EINVAL != errno && ENOTSUP != errno && EOPNOTSUPP != errno )
        return false;

    #endif

    // the file system has no rename that refuses to replace: a hard link is only made where the name is free
    if ( 0 == ::link( oldPath, newPath ) )
    {
        if ( 0 == ::unlink( oldPath ) )
            return true;

        // the old name stays: take the new one back so that the move did not happen
        ::unlink( newPath );
        return false;
    }
    if ( EPERM != errno && ENOTSUP != errno && EOPNOTSUPP != errno && ENOSYS != errno )
        return false;

    // neither: the best this file system allows, a check and a rename
    struct stat target;
    if ( 0 == ::lstat( newPath, &target ) || ENOENT != errno )
        return false;
    return 0 == ::rename( oldPath, newPath );
}

#endif

/*-------------------------------------------------------------------------*/

bool
MoveFileAtomically( const CString& oldPath ,
                    const CString& newPath ,
                    const bool overwrite   )
{GUCEF_TRACE;

    CString actualOldPath = RelativePath( oldPath );
    CString actualNewPath = RelativePath( newPath );

    if ( !CreatePathDirectories( actualNewPath ) )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // no MOVEFILE_COPY_ALLOWED: a move that cannot be a rename (another volume) fails instead of becoming a copy. A
    // target that another handle holds open without FILE_SHARE_DELETE is refused (sharing violation): callers retry
    std::wstring wActualOldPath = ToWString( actualOldPath );
    std::wstring wActualNewPath = ToWString( actualNewPath );

    DWORD flags = MOVEFILE_WRITE_THROUGH;
    if ( overwrite )
        flags = flags | MOVEFILE_REPLACE_EXISTING;

    BOOL result = ::MoveFileExW( wActualOldPath.c_str(), wActualNewPath.c_str(), flags );
    if ( TRUE != result )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_BELOW_NORMAL, "MoveFileAtomically: MoveFileExW failed with error code " << (UInt32) ::GetLastError() );
    }
    return TRUE == result;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || \
           ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPHONEOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPADOS ) || \
           ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_TVOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_VISIONOS ) )

    struct stat source;
    if ( 0 != ::lstat( actualOldPath.C_String(), &source ) || !S_ISREG( source.st_mode ) )
        return false;

    struct stat target;
    if ( 0 == ::lstat( actualNewPath.C_String(), &target ) )
    {
        if ( !overwrite || !S_ISREG( target.st_mode ) )
            return false;

        // the moved file gets the permissions both files have in common, before it takes the place of the target: at no
        // point wider than the file it replaces, nor than its own
        const mode_t sourceMode = source.st_mode & 07777;
        const mode_t commonMode = sourceMode & ( target.st_mode & 07777 );
        if ( commonMode != sourceMode && 0 != ::chmod( actualOldPath.C_String(), commonMode ) )
            return false;
    }

    // without overwrite a file made at the new path since the check above is not replaced either
    if ( !overwrite )
        return RenameWithoutReplace( actualOldPath.C_String(), actualNewPath.C_String() );

    // one rename(): readers of the path see the old file or the new one, a reader holding the old file keeps it
    return 0 == ::rename( actualOldPath.C_String(), actualNewPath.C_String() );

    #else

    // no atomic rename is known for this platform
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
SyncDirectory( const CString& dirPath )
{GUCEF_TRACE;

    const CString actualPath = dirPath.IsNULLOrEmpty() ? CString( "." ) : RelativePath( dirPath );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // NTFS logs the changes of its directories; a handle of the directory opened for writing is flushed where the
    // file system takes it (FILE_FLAG_BACKUP_SEMANTICS opens a directory). A file system that refuses the flush of a
    // directory has no other means to make its entries durable: that is no failure of the caller
    std::wstring wActualPath = ToWString( actualPath );
    const DWORD attributes = ::GetFileAttributesW( wActualPath.c_str() );
    if ( INVALID_FILE_ATTRIBUTES == attributes || 0 == ( attributes & FILE_ATTRIBUTE_DIRECTORY ) )
        return false;
    HANDLE directory = ::CreateFileW( wActualPath.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, GUCEF_NULL,
                                      OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, GUCEF_NULL );
    if ( INVALID_HANDLE_VALUE == directory )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_BELOW_NORMAL, "SyncDirectory: the directory cannot be opened for a flush, error code " << (UInt32) ::GetLastError() );
        return true;
    }
    if ( FALSE == ::FlushFileBuffers( directory ) )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_BELOW_NORMAL, "SyncDirectory: the file system does not flush the directory, error code " << (UInt32) ::GetLastError() );
    }
    ::CloseHandle( directory );
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    // a rename, a creation or a removal of an entry is only durable once the directory is on storage
    int flags = O_RDONLY | O_DIRECTORY;
    #ifdef O_CLOEXEC
    flags |= O_CLOEXEC;
    #endif
    int fd = ::open( actualPath.C_String(), flags );
    if ( fd < 0 )
        return false;
    bool success = 0 == ::fsync( fd );
    ::close( fd );
    return success;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
SetFileNotInheritable( FILE* file )
{GUCEF_TRACE;

    if ( GUCEF_NULL == file )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    const intptr_t osHandle = ::_get_osfhandle( ::_fileno( file ) );
    if ( -1 == osHandle )
        return false;
    return FALSE != ::SetHandleInformation( (HANDLE) osHandle, HANDLE_FLAG_INHERIT, 0 );

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    const int fd = ::fileno( file );
    if ( fd < 0 )
        return false;
    const int flags = ::fcntl( fd, F_GETFD, 0 );
    if ( flags < 0 )
        return false;
    if ( 0 != ( flags & FD_CLOEXEC ) )
        return true;
    return 0 == ::fcntl( fd, F_SETFD, flags | FD_CLOEXEC );

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
WriteFileAtomically( const CString& path    ,
                     const void* data       ,
                     UInt32 dataSizeInBytes )
{GUCEF_TRACE;

    return WriteFileAtomically( path, data, dataSizeInBytes, true );
}

/*-------------------------------------------------------------------------*/

bool
WriteFileAtomically( const CString& path    ,
                     const void* data       ,
                     UInt32 dataSizeInBytes ,
                     const bool overwrite   )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() || ( GUCEF_NULL == data && 0 != dataSizeInBytes ) )
        return false;

    CString actualPath = RelativePath( path );
    if ( !overwrite && FileExists( actualPath ) )
        return false;

    // The temp file must be in the same directory to guarantee the move is a rename on the same file system
    UInt8 randomBytes[ 4 ];
    CString tempPath = actualPath + ".tmp";
    if ( CRandom::GetRandomBytes( randomBytes, sizeof( randomBytes ) ) )
    {
        static const char* hexDigits = "0123456789abcdef";
        for ( UInt32 i=0; i<sizeof( randomBytes ); ++i )
        {
            tempPath += CString( hexDigits + ( randomBytes[ i ] >> 4 ), 1 );
            tempPath += CString( hexDigits + ( randomBytes[ i ] & 0xF ), 1 );
        }
    }

    bool success = false;
    {
        CFileAccess tempFile;
        #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        // the temporary file is made with the permissions of the file it replaces (the umask applies as well), so it is
        // never wider than that file while the data is written
        mode_t mode = 0666;
        struct stat existing;
        if ( 0 == ::stat( actualPath.C_String(), &existing ) && S_ISREG( existing.st_mode ) )
            mode = existing.st_mode & 0666;
        int flags = O_WRONLY | O_CREAT | O_EXCL;
        #ifdef O_CLOEXEC
        flags |= O_CLOEXEC;
        #endif
        const int fd = ::open( tempPath.C_String(), flags, mode );
        if ( fd >= 0 )
            tempFile.OpenFromFileDescriptor( fd, "wb", true );

        #else

        tempFile.Open( tempPath, "wb" );

        #endif
        if ( tempFile.IsValid() )
        {
            success = ( 0 == dataSizeInBytes ) || ( dataSizeInBytes == tempFile.Write( data, 1, dataSizeInBytes ) );
            success = success && tempFile.Sync();
        }
    }

    // a rename, never a copy: the target is the old file or the new one, whole, with no wider permissions than before.
    // Without overwrite the rename does not replace a file that another writer made at the path in the meantime
    if ( success )
        success = MoveFileAtomically( tempPath, actualPath, overwrite );
    if ( !success )
    {
        if ( !overwrite && FileExists( actualPath ) )
        {
            // another writer took the name first: what was asked for, no fault
            GUCEF_DEBUG_LOG( LOGLEVEL_BELOW_NORMAL, "WriteFileAtomically: \"" << actualPath << "\" was made by another writer meanwhile, it is not replaced" );
        }
        else
        {
            GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "WriteFileAtomically: Failed to " << ( overwrite ? "replace" : "create" ) << " \"" << actualPath << "\"" );
        }
        if ( FileExists( tempPath ) )
            DeleteFile( tempPath );
        return false;
    }

    SyncDirectory( StripFilename( actualPath ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
WriteFileAtomically( const CString& path          ,
                     const CDynamicBuffer& buffer )
{GUCEF_TRACE;

    return WriteFileAtomically( path, buffer.GetConstBufferPtr(), buffer.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
WriteFileAtomically( const CString& path          ,
                     const CDynamicBuffer& buffer ,
                     const bool overwrite         )
{GUCEF_TRACE;

    return WriteFileAtomically( path, buffer.GetConstBufferPtr(), buffer.GetDataSize(), overwrite );
}

/*-------------------------------------------------------------------------*/

bool
SetOwnerOnlyAccess( const CString& path )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return false;
    CString actualPath = RelativePath( path );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    HANDLE token = GUCEF_NULL;
    if ( FALSE == ::OpenProcessToken( ::GetCurrentProcess(), TOKEN_QUERY, &token ) )
        return false;

    DWORD userInfoSize = 0;
    ::GetTokenInformation( token, TokenUser, GUCEF_NULL, 0, &userInfoSize );
    if ( 0 == userInfoSize )
    {
        ::CloseHandle( token );
        return false;
    }
    CDynamicBuffer userInfo( userInfoSize, true );
    BOOL gotUser = ::GetTokenInformation( token, TokenUser, userInfo.GetBufferPtr(), userInfoSize, &userInfoSize );
    ::CloseHandle( token );
    if ( FALSE == gotUser )
        return false;
    PTOKEN_USER user = static_cast< PTOKEN_USER >( userInfo.GetBufferPtr() );

    EXPLICIT_ACCESSW access;
    ::ZeroMemory( &access, sizeof( access ) );
    access.grfAccessPermissions = FILE_ALL_ACCESS;
    access.grfAccessMode = SET_ACCESS;
    access.grfInheritance = DirExists( actualPath ) ? SUB_CONTAINERS_AND_OBJECTS_INHERIT : NO_INHERITANCE;
    access.Trustee.TrusteeForm = TRUSTEE_IS_SID;
    access.Trustee.TrusteeType = TRUSTEE_IS_USER;
    access.Trustee.ptstrName = (LPWSTR) user->User.Sid;

    PACL acl = GUCEF_NULL;
    if ( ERROR_SUCCESS != ::SetEntriesInAclW( 1, &access, GUCEF_NULL, &acl ) )
        return false;

    std::wstring wActualPath = ToWString( actualPath );
    DWORD result = ::SetNamedSecurityInfoW( (LPWSTR) wActualPath.c_str(), SE_FILE_OBJECT, DACL_SECURITY_INFORMATION | PROTECTED_DACL_SECURITY_INFORMATION, GUCEF_NULL, GUCEF_NULL, acl, GUCEF_NULL );
    ::LocalFree( acl );
    return ERROR_SUCCESS == result;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    struct stat fileStat;
    if ( 0 != ::stat( actualPath.C_String(), &fileStat ) )
        return false;
    mode_t mode = S_ISDIR( fileStat.st_mode ) ? ( S_IRWXU ) : ( S_IRUSR | S_IWUSR );
    return 0 == ::chmod( actualPath.C_String(), mode );

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

/** The SID of the user of the process token, kept in 'storage'; GUCEF_NULL when it cannot be had */
static PSID
GetProcessUserSid( CDynamicBuffer& storage )
{GUCEF_TRACE;

    HANDLE token = GUCEF_NULL;
    if ( FALSE == ::OpenProcessToken( ::GetCurrentProcess(), TOKEN_QUERY, &token ) )
        return GUCEF_NULL;
    DWORD size = 0;
    ::GetTokenInformation( token, TokenUser, GUCEF_NULL, 0, &size );
    if ( 0 == size )
    {
        ::CloseHandle( token );
        return GUCEF_NULL;
    }
    storage.SetBufferSize( size, false );
    BOOL gotUser = ::GetTokenInformation( token, TokenUser, storage.GetBufferPtr(), size, &size );
    ::CloseHandle( token );
    if ( FALSE == gotUser )
        return GUCEF_NULL;
    return static_cast< PTOKEN_USER >( storage.GetBufferPtr() )->User.Sid;
}

/*-------------------------------------------------------------------------*/

/** Whether the SID is the well known one of the local machine */
static bool
IsWellKnownSid( PSID sid, WELL_KNOWN_SID_TYPE type )
{GUCEF_TRACE;

    BYTE storage[ SECURITY_MAX_SID_SIZE ];
    DWORD size = sizeof( storage );
    if ( FALSE == ::CreateWellKnownSid( type, GUCEF_NULL, storage, &size ) )
        return false;
    return FALSE != ::EqualSid( sid, storage );
}

#endif

/*-------------------------------------------------------------------------*/

bool
CreateOwnerOnlyFile( const CString& path      ,
                     const void* data         ,
                     UInt32 dataSizeInBytes   ,
                     CString& problem         )
{GUCEF_TRACE;

    problem.Clear();
    if ( path.IsNULLOrEmpty() || ( GUCEF_NULL == data && dataSizeInBytes > 0 ) )
    {
        problem = "no path or no data";
        return false;
    }
    const CString actualPath = RelativePath( path );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    CDynamicBuffer userInfo;
    PSID userSid = GetProcessUserSid( userInfo );
    if ( GUCEF_NULL == userSid )
    {
        problem = "the user of the process is not known";
        return false;
    }

    // a DACL with the one entry of the current user, protected from what the directory would pass on
    EXPLICIT_ACCESSW access;
    ::ZeroMemory( &access, sizeof( access ) );
    access.grfAccessPermissions = FILE_ALL_ACCESS;
    access.grfAccessMode = SET_ACCESS;
    access.grfInheritance = NO_INHERITANCE;
    access.Trustee.TrusteeForm = TRUSTEE_IS_SID;
    access.Trustee.TrusteeType = TRUSTEE_IS_USER;
    access.Trustee.ptstrName = (LPWSTR) userSid;
    PACL acl = GUCEF_NULL;
    if ( ERROR_SUCCESS != ::SetEntriesInAclW( 1, &access, GUCEF_NULL, &acl ) )
    {
        problem = "the access list cannot be made";
        return false;
    }
    SECURITY_DESCRIPTOR descriptor;
    if ( FALSE == ::InitializeSecurityDescriptor( &descriptor, SECURITY_DESCRIPTOR_REVISION ) ||
         FALSE == ::SetSecurityDescriptorDacl( &descriptor, TRUE, acl, FALSE ) ||
         FALSE == ::SetSecurityDescriptorControl( &descriptor, SE_DACL_PROTECTED, SE_DACL_PROTECTED ) )
    {
        ::LocalFree( acl );
        problem = "the security descriptor cannot be made";
        return false;
    }
    SECURITY_ATTRIBUTES attributes;
    attributes.nLength = sizeof( attributes );
    attributes.lpSecurityDescriptor = &descriptor;
    attributes.bInheritHandle = FALSE;

    // CREATE_NEW fails for anything that exists, a symbolic link included
    std::wstring wPath = ToWString( actualPath );
    HANDLE file = ::CreateFileW( wPath.c_str(), GENERIC_WRITE, 0, &attributes, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, GUCEF_NULL );
    const DWORD createError = ::GetLastError();
    ::LocalFree( acl );
    if ( INVALID_HANDLE_VALUE == file )
    {
        problem = ( ERROR_FILE_EXISTS == createError || ERROR_ALREADY_EXISTS == createError ) ? "something exists at the path already" : "the file cannot be made";
        return false;
    }
    const char* bytes = static_cast< const char* >( data );
    UInt32 written = 0;
    bool success = true;
    while ( written < dataSizeInBytes )
    {
        DWORD chunk = 0;
        if ( FALSE == ::WriteFile( file, bytes + written, dataSizeInBytes - written, &chunk, GUCEF_NULL ) || 0 == chunk )
        {
            success = false;
            break;
        }
        written += chunk;
    }
    success = ( FALSE != ::FlushFileBuffers( file ) ) && success;
    ::CloseHandle( file );
    if ( !success )
    {
        ::DeleteFileW( wPath.c_str() );
        problem = "the file cannot be written";
        return false;
    }
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || \
            ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPHONEOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPADOS ) || \
            ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_TVOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_VISIONOS ) )

    // the mode is given to open() itself: the umask can only narrow it, and fchmod() sets exactly 0600 afterwards
    int flags = O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW;
    #ifdef O_CLOEXEC
    flags |= O_CLOEXEC;
    #endif
    int fd = ::open( actualPath.C_String(), flags, S_IRUSR | S_IWUSR );
    if ( fd < 0 )
    {
        problem = EEXIST == errno ? CString( "something exists at the path already" ) : "the file cannot be made: " + CString( ::strerror( errno ) );
        return false;
    }
    bool success = 0 == ::fchmod( fd, S_IRUSR | S_IWUSR );
    const char* bytes = static_cast< const char* >( data );
    UInt32 written = 0;
    while ( success && written < dataSizeInBytes )
    {
        ssize_t chunk = ::write( fd, bytes + written, dataSizeInBytes - written );
        if ( chunk < 0 && EINTR == errno )
            continue;
        if ( chunk <= 0 )
        {
            success = false;
            break;
        }
        written += (UInt32) chunk;
    }
    success = 0 == ::fsync( fd ) && success;
    success = 0 == ::close( fd ) && success;
    if ( !success )
    {
        ::unlink( actualPath.C_String() );
        problem = "the file cannot be written";
        return false;
    }
    return true;

    #else

    problem = "owner-only files are not supported on this platform";
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

/**
 *  The security attributes of a new file or directory that only the user of the process can access: a protected DACL
 *  with the one entry of that user. For a directory the entry is passed on to what is made in it. The ACL is the
 *  caller's to free with LocalFree() once the object is made
 */
static bool
MakeOwnerOnlySecurityAttributes( bool forDirectory                   ,
                                 CDynamicBuffer& userInfo            ,
                                 PACL& acl                           ,
                                 SECURITY_DESCRIPTOR& descriptor     ,
                                 SECURITY_ATTRIBUTES& attributes     ,
                                 CString& problem                    )
{GUCEF_TRACE;

    acl = GUCEF_NULL;
    PSID userSid = GetProcessUserSid( userInfo );
    if ( GUCEF_NULL == userSid )
    {
        problem = "the user of the process is not known";
        return false;
    }
    EXPLICIT_ACCESSW access;
    ::ZeroMemory( &access, sizeof( access ) );
    access.grfAccessPermissions = FILE_ALL_ACCESS;
    access.grfAccessMode = SET_ACCESS;
    access.grfInheritance = forDirectory ? SUB_CONTAINERS_AND_OBJECTS_INHERIT : NO_INHERITANCE;
    access.Trustee.TrusteeForm = TRUSTEE_IS_SID;
    access.Trustee.TrusteeType = TRUSTEE_IS_USER;
    access.Trustee.ptstrName = (LPWSTR) userSid;
    if ( ERROR_SUCCESS != ::SetEntriesInAclW( 1, &access, GUCEF_NULL, &acl ) )
    {
        acl = GUCEF_NULL;
        problem = "the access list cannot be made";
        return false;
    }
    if ( FALSE == ::InitializeSecurityDescriptor( &descriptor, SECURITY_DESCRIPTOR_REVISION ) ||
         FALSE == ::SetSecurityDescriptorDacl( &descriptor, TRUE, acl, FALSE ) ||
         FALSE == ::SetSecurityDescriptorControl( &descriptor, SE_DACL_PROTECTED, SE_DACL_PROTECTED ) )
    {
        ::LocalFree( acl );
        acl = GUCEF_NULL;
        problem = "the security descriptor cannot be made";
        return false;
    }
    attributes.nLength = sizeof( attributes );
    attributes.lpSecurityDescriptor = &descriptor;
    attributes.bInheritHandle = FALSE;
    return true;
}

#endif

/*-------------------------------------------------------------------------*/

int
OpenNewOwnerOnlyFile( const CString& path ,
                      CString& problem    )
{GUCEF_TRACE;

    problem.Clear();
    if ( path.IsNULLOrEmpty() )
    {
        problem = "no path";
        return -1;
    }
    const CString actualPath = RelativePath( path );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    CDynamicBuffer userInfo;
    PACL acl = GUCEF_NULL;
    SECURITY_DESCRIPTOR descriptor;
    SECURITY_ATTRIBUTES attributes;
    if ( !MakeOwnerOnlySecurityAttributes( false, userInfo, acl, descriptor, attributes, problem ) )
        return -1;

    // CREATE_NEW fails for anything that exists, a symbolic link included
    std::wstring wPath = ToWString( actualPath );
    HANDLE file = ::CreateFileW( wPath.c_str(), GENERIC_WRITE, 0, &attributes, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, GUCEF_NULL );
    const DWORD createError = ::GetLastError();
    ::LocalFree( acl );
    if ( INVALID_HANDLE_VALUE == file )
    {
        problem = ( ERROR_FILE_EXISTS == createError || ERROR_ALREADY_EXISTS == createError ) ? "something exists at the path already" : "the file cannot be made";
        return -1;
    }
    // the descriptor of the C runtime owns the handle from here on
    int fd = ::_open_osfhandle( (intptr_t) file, _O_WRONLY | _O_BINARY );
    if ( fd < 0 )
    {
        ::CloseHandle( file );
        ::DeleteFileW( wPath.c_str() );
        problem = "the file has no descriptor";
        return -1;
    }
    return fd;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || \
            ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) )

    int flags = O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW;
    #ifdef O_CLOEXEC
    flags |= O_CLOEXEC;
    #endif
    int fd = ::open( actualPath.C_String(), flags, S_IRUSR | S_IWUSR );
    if ( fd < 0 )
    {
        problem = EEXIST == errno ? CString( "something exists at the path already" ) : "the file cannot be made: " + CString( ::strerror( errno ) );
        return -1;
    }
    // the umask can only have narrowed the mode given to open(): exactly 0600
    if ( 0 != ::fchmod( fd, S_IRUSR | S_IWUSR ) )
    {
        problem = "the mode of the file cannot be set: " + CString( ::strerror( errno ) );
        ::close( fd );
        ::unlink( actualPath.C_String() );
        return -1;
    }
    return fd;

    #else

    problem = "owner-only files are not supported on this platform";
    return -1;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CreateOwnerOnlyDirectory( const CString& path ,
                          CString& problem    )
{GUCEF_TRACE;

    problem.Clear();
    if ( path.IsNULLOrEmpty() )
    {
        problem = "no path";
        return false;
    }
    const CString actualPath = RelativePath( path );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    CDynamicBuffer userInfo;
    PACL acl = GUCEF_NULL;
    SECURITY_DESCRIPTOR descriptor;
    SECURITY_ATTRIBUTES attributes;
    if ( !MakeOwnerOnlySecurityAttributes( true, userInfo, acl, descriptor, attributes, problem ) )
        return false;
    // CreateDirectoryW fails for anything that exists, a junction or a symbolic link included
    std::wstring wPath = ToWString( actualPath );
    const BOOL made = ::CreateDirectoryW( wPath.c_str(), &attributes );
    const DWORD createError = ::GetLastError();
    ::LocalFree( acl );
    if ( FALSE == made )
    {
        problem = ERROR_ALREADY_EXISTS == createError ? "something exists at the path already" : "the directory cannot be made";
        return false;
    }
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || \
            ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) )

    // mkdir() fails with EEXIST for anything at the path, a symbolic link that points nowhere included
    if ( 0 != ::mkdir( actualPath.C_String(), S_IRWXU ) )
    {
        problem = EEXIST == errno ? CString( "something exists at the path already" ) : "the directory cannot be made: " + CString( ::strerror( errno ) );
        return false;
    }
    // what is there now is checked, not assumed: a directory of the effective user, mode exactly 0700
    struct stat info;
    bool success = 0 == ::lstat( actualPath.C_String(), &info ) && S_ISDIR( info.st_mode ) && info.st_uid == ::geteuid();
    success = success && 0 == ::chmod( actualPath.C_String(), S_IRWXU );
    success = success && 0 == ::lstat( actualPath.C_String(), &info ) && S_ISDIR( info.st_mode ) && S_IRWXU == ( info.st_mode & 07777 );
    if ( !success )
    {
        problem = "the directory made is not the user's own with mode 0700";
        ::rmdir( actualPath.C_String() );
        return false;
    }
    return true;

    #else

    problem = "owner-only directories are not supported on this platform";
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

/**
 *  The closest existing directory of a path: the path itself when it is a directory, otherwise what is above it.
 *  Native, resolved path in, native path out. Empty when not even the root or the working directory is found.
 */
static CString
ClosestExistingDirectory( const CString& path )
{GUCEF_TRACE;

    CString current = RelativePath( path );
    // bounded by the depth of the path: every step removes at least one path element
    for ( UInt32 i=0; i<4096; ++i )
    {
        if ( current.IsNULLOrEmpty() )
            return DirExists( "." ) ? CString( "." ) : CString();
        if ( DirExists( current ) )
            return current;

        // a separator at the end is no element of its own
        while ( current.Length() > 1 && ( '/' == current[ current.Length()-1 ] || '\\' == current[ current.Length()-1 ] ) )
            current = current.CutChars( 1, false );
        const CString parent = StripFilename( current );
        if ( parent == current )
            return CString();
        current = parent;
    }
    return CString();
}

/*-------------------------------------------------------------------------*/

bool
GetFreeStorageSpace( const CString& path ,
                     UInt64& freeBytes   )
{GUCEF_TRACE;

    freeBytes = 0;
    if ( path.IsNULLOrEmpty() )
        return false;
    const CString dirPath = ClosestExistingDirectory( path );
    if ( dirPath.IsNULLOrEmpty() )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    ULARGE_INTEGER freeBytesAvailableToCaller;
    ULARGE_INTEGER totalNumberOfBytes;
    ULARGE_INTEGER totalNumberOfFreeBytes;
    std::wstring wDirPath = ToWString( dirPath );
    if ( FALSE == ::GetDiskFreeSpaceExW( wDirPath.c_str(), &freeBytesAvailableToCaller, &totalNumberOfBytes, &totalNumberOfFreeBytes ) )
        return false;
    freeBytes = freeBytesAvailableToCaller.QuadPart;
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    struct statvfs fileSystemInfo;
    if ( 0 != ::statvfs( dirPath.C_String(), &fileSystemInfo ) )
        return false;

    // the block counts are in units of the fundamental block size, which some file systems report as zero
    const UInt64 blockSize = 0 != fileSystemInfo.f_frsize ? (UInt64) fileSystemInfo.f_frsize : (UInt64) fileSystemInfo.f_bsize;
    const UInt64 availableBlocks = (UInt64) fileSystemInfo.f_bavail;
    freeBytes = ( 0 != blockSize && availableBlocks > GUCEF_UINT64MAX / blockSize ) ? GUCEF_UINT64MAX : availableBlocks * blockSize;
    return true;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
GetStorageVolumeIdOfPath( const CString& path ,
                          CString& volumeId   )
{GUCEF_TRACE;

    volumeId.Clear();
    if ( path.IsNULLOrEmpty() )
        return false;
    const CString dirPath = ClosestExistingDirectory( path );
    if ( dirPath.IsNULLOrEmpty() )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    std::wstring wDirPath = ToWString( dirPath );
    wchar_t volumeRoot[ MAX_PATH + 1 ] = { 0 };
    if ( FALSE == ::GetVolumePathNameW( wDirPath.c_str(), volumeRoot, MAX_PATH ) )
        return false;
    wchar_t volumeGuidPath[ MAX_PATH + 1 ] = { 0 };
    if ( TRUE == ::GetVolumeNameForVolumeMountPointW( volumeRoot, volumeGuidPath, MAX_PATH ) )
        volumeId = ToString( volumeGuidPath );
    else
        volumeId = ToString( volumeRoot );
    return !volumeId.IsNULLOrEmpty();

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    struct stat info;
    if ( 0 != ::stat( dirPath.C_String(), &info ) )
        return false;
    volumeId = "dev:" + UInt64ToString( (UInt64) info.st_dev );
    return true;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
IsOnMemoryBackedFileSystem( const CString& path ,
                            bool& memoryBacked  )
{GUCEF_TRACE;

    memoryBacked = false;
    if ( path.IsNULLOrEmpty() )
        return false;
    const CString actualPath = RelativePath( path );

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    // the magic numbers of linux/magic.h: tmpfs and ramfs keep their files in memory
    struct statfs info;
    if ( 0 != ::statfs( actualPath.C_String(), &info ) )
        return false;
    const unsigned long type = (unsigned long) info.f_type;
    memoryBacked = 0x01021994UL == type || 0x858458F6UL == type;
    return true;

    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

    // a tmpfs mount says so; a RAM disk formatted with a disk file system cannot be told from a disk
    struct statfs info;
    if ( 0 != ::statfs( actualPath.C_String(), &info ) )
        return false;
    if ( 0 == strcmp( info.f_fstypename, "tmpfs" ) )
    {
        memoryBacked = true;
        return true;
    }
    return false;

    #else

    // Windows has no memory backed file system of its own; a RAM disk driver cannot be told from a disk
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

/** Gives back the memory of a secret that was read in part: the bytes are overwritten before the memory is freed */
static void
WipeAndFreeSecret( CDynamicBuffer& content )
{GUCEF_TRACE;

    if ( !content.IsLinked() )
        SecureWipe( content.GetBufferPtr(), content.GetBufferSize() );
    content.Clear( false );
}

/*-------------------------------------------------------------------------*/

bool
ReadOwnerOnlyFile( const CString& path      ,
                   CDynamicBuffer& content  ,
                   CString& problem         ,
                   bool* isMissing          )
{GUCEF_TRACE;

    static const UInt32 maxBytes = 1048576;

    problem.Clear();
    content.Clear( false );
    if ( GUCEF_NULL != isMissing )
        *isMissing = false;
    if ( path.IsNULLOrEmpty() )
    {
        problem = "no path";
        return false;
    }
    const CString actualPath = RelativePath( path );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    std::wstring wPath = ToWString( actualPath );
    HANDLE file = ::CreateFileW( wPath.c_str(), GENERIC_READ | READ_CONTROL, FILE_SHARE_READ, GUCEF_NULL, OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT, GUCEF_NULL );
    if ( INVALID_HANDLE_VALUE == file )
    {
        const DWORD openError = ::GetLastError();
        if ( ERROR_FILE_NOT_FOUND == openError || ERROR_PATH_NOT_FOUND == openError )
        {
            if ( GUCEF_NULL != isMissing )
                *isMissing = true;
            problem = "the file does not exist";
        }
        else
        {
            problem = "the file cannot be opened";
        }
        return false;
    }

    bool safe = true;
    BY_HANDLE_FILE_INFORMATION info;
    if ( FALSE == ::GetFileInformationByHandle( file, &info ) || FILE_TYPE_DISK != ::GetFileType( file ) ||
         0 != ( info.dwFileAttributes & ( FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY ) ) )
    {
        safe = false;
        problem = "the path is no regular file";
    }

    CDynamicBuffer userInfo;
    PSID userSid = safe ? GetProcessUserSid( userInfo ) : GUCEF_NULL;
    PSID owner = GUCEF_NULL;
    PACL dacl = GUCEF_NULL;
    PSECURITY_DESCRIPTOR descriptor = GUCEF_NULL;
    if ( safe && ( GUCEF_NULL == userSid ||
                   ERROR_SUCCESS != ::GetSecurityInfo( file, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION, &owner, GUCEF_NULL, &dacl, GUCEF_NULL, &descriptor ) ) )
    {
        safe = false;
        problem = "the owner and the access list of the file cannot be read";
    }
    if ( safe && ( GUCEF_NULL == owner || ( FALSE == ::EqualSid( owner, userSid ) && !GUCEF::CORE::IsWellKnownSid( owner, WinBuiltinAdministratorsSid ) ) ) )
    {
        safe = false;
        problem = "the file is not owned by the user of the process";
    }
    if ( safe && GUCEF_NULL == dacl )
    {
        // no DACL at all grants everybody everything
        safe = false;
        problem = "the file can be accessed by everybody";
    }
    for ( DWORD i=0; safe && i<dacl->AceCount; ++i )
    {
        LPVOID ace = GUCEF_NULL;
        if ( FALSE == ::GetAce( dacl, i, &ace ) )
        {
            safe = false;
            problem = "the access list of the file cannot be read";
            break;
        }
        const ACE_HEADER* header = static_cast< const ACE_HEADER* >( ace );
        if ( ACCESS_DENIED_ACE_TYPE == header->AceType || SYSTEM_AUDIT_ACE_TYPE == header->AceType )
            continue;
        if ( ACCESS_ALLOWED_ACE_TYPE != header->AceType )
        {
            // object, callback and other kinds of grants are not judged: refused
            safe = false;
            problem = "the access list of the file holds entries that are not understood";
            break;
        }
        PSID sid = (PSID) &( static_cast< ACCESS_ALLOWED_ACE* >( ace )->SidStart );
        if ( FALSE == ::EqualSid( sid, userSid ) && !GUCEF::CORE::IsWellKnownSid( sid, WinLocalSystemSid ) && !GUCEF::CORE::IsWellKnownSid( sid, WinBuiltinAdministratorsSid ) )
        {
            safe = false;
            problem = "others than the user of the process can access the file";
        }
    }
    if ( GUCEF_NULL != descriptor )
        ::LocalFree( descriptor );

    if ( safe )
    {
        LARGE_INTEGER size;
        if ( FALSE == ::GetFileSizeEx( file, &size ) || size.QuadPart > (LONGLONG) maxBytes )
        {
            safe = false;
            problem = "the file is too large";
        }
        else
        {
            const UInt32 total = (UInt32) size.QuadPart;
            content.SetBufferSize( total > 0 ? total : 1, false );
            UInt32 got = 0;
            while ( got < total )
            {
                DWORD chunk = 0;
                if ( FALSE == ::ReadFile( file, static_cast< char* >( content.GetBufferPtr() ) + got, total - got, &chunk, GUCEF_NULL ) || 0 == chunk )
                    break;
                got += chunk;
            }
            content.SetDataSize( got );
            if ( got != total )
            {
                safe = false;
                problem = "the file cannot be read";
            }
        }
    }
    ::CloseHandle( file );
    if ( !safe )
        WipeAndFreeSecret( content );
    return safe;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || \
            ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPHONEOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_IPADOS ) || \
            ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_TVOS ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_VISIONOS ) )

    // O_NOFOLLOW: a link is refused (ELOOP), not followed; O_NONBLOCK: a FIFO cannot hold the open up
    int flags = O_RDONLY | O_NOFOLLOW | O_NONBLOCK;
    #ifdef O_CLOEXEC
    flags |= O_CLOEXEC;
    #endif
    int fd = ::open( actualPath.C_String(), flags );
    if ( fd < 0 )
    {
        if ( ENOENT == errno )
        {
            if ( GUCEF_NULL != isMissing )
                *isMissing = true;
            problem = "the file does not exist";
        }
        else
        if ( ELOOP == errno )
            problem = "the path is a symbolic link";
        else
            problem = "the file cannot be opened: " + CString( ::strerror( errno ) );
        return false;
    }

    struct stat info;
    bool safe = 0 == ::fstat( fd, &info );
    if ( !safe )
        problem = "the file cannot be examined";
    else
    if ( !S_ISREG( info.st_mode ) )
    {
        safe = false;
        problem = "the path is no regular file";
    }
    else
    if ( info.st_uid != ::geteuid() )
    {
        safe = false;
        problem = "the file is not owned by the user of the process";
    }
    else
    if ( 0 != ( info.st_mode & ( S_IRWXG | S_IRWXO ) ) )
    {
        safe = false;
        problem = "the group or others have access to the file";
    }
    else
    if ( info.st_size > (off_t) maxBytes )
    {
        safe = false;
        problem = "the file is too large";
    }

    if ( safe )
    {
        const UInt32 total = (UInt32) info.st_size;
        content.SetBufferSize( total > 0 ? total : 1, false );
        UInt32 got = 0;
        while ( got < total )
        {
            ssize_t chunk = ::read( fd, static_cast< char* >( content.GetBufferPtr() ) + got, total - got );
            if ( chunk < 0 && EINTR == errno )
                continue;
            if ( chunk <= 0 )
                break;
            got += (UInt32) chunk;
        }
        content.SetDataSize( got );
        if ( got != total )
        {
            safe = false;
            problem = "the file cannot be read";
        }
    }
    ::close( fd );
    if ( !safe )
        WipeAndFreeSecret( content );
    return safe;

    #else

    problem = "owner-only files are not supported on this platform";
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
ReadMountedSecretFile( const CString& path                     ,
                       CDynamicBuffer& content                 ,
                       CString& problem                        ,
                       bool* isMissing                         ,
                       bool assumeReadOnlyFileSystemForTesting )
{GUCEF_TRACE;

    static const UInt32 maxBytes = 1048576;

    problem.Clear();
    content.Clear( false );
    if ( GUCEF_NULL != isMissing )
        *isMissing = false;
    if ( path.IsNULLOrEmpty() )
    {
        problem = "no path";
        return false;
    }

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    const CString actualPath = RelativePath( path );
    CString directory = StripFilename( actualPath );
    if ( directory.IsNULLOrEmpty() )
        directory = ".";

    // the directory that holds the path and the file the path leads to, both with every link resolved
    char resolvedDirectory[ PATH_MAX ];
    if ( GUCEF_NULL == ::realpath( directory.C_String(), resolvedDirectory ) )
    {
        if ( ENOENT == errno && GUCEF_NULL != isMissing )
            *isMissing = true;
        problem = "the directory of the file cannot be resolved: " + CString( ::strerror( errno ) );
        return false;
    }
    char resolvedPath[ PATH_MAX ];
    if ( GUCEF_NULL == ::realpath( actualPath.C_String(), resolvedPath ) )
    {
        if ( ENOENT == errno )
        {
            if ( GUCEF_NULL != isMissing )
                *isMissing = true;
            problem = "the file does not exist";
        }
        else
        {
            problem = "the path cannot be resolved: " + CString( ::strerror( errno ) );
        }
        return false;
    }

    // links are followed within the directory only (the "..data" links of a Kubernetes Secret volume)
    const size_t directoryLength = ::strlen( resolvedDirectory );
    const bool rootDirectory = 1 == directoryLength && '/' == resolvedDirectory[ 0 ];
    if ( 0 != ::strncmp( resolvedPath, resolvedDirectory, directoryLength ) ||
         ( !rootDirectory && '/' != resolvedPath[ directoryLength ] ) )
    {
        problem = "the path leads out of the directory that holds it";
        return false;
    }

    // O_NOFOLLOW: what realpath() gave is no link, unless it was swapped since; O_NONBLOCK: a FIFO cannot hold the open up
    int flags = O_RDONLY | O_NOFOLLOW | O_NONBLOCK;
    #ifdef O_CLOEXEC
    flags |= O_CLOEXEC;
    #endif
    int fd = ::open( resolvedPath, flags );
    if ( fd < 0 )
    {
        if ( ENOENT == errno )
        {
            if ( GUCEF_NULL != isMissing )
                *isMissing = true;
            problem = "the file does not exist";
        }
        else
        if ( ELOOP == errno )
            problem = "the resolved path is a symbolic link";
        else
            problem = "the file cannot be opened: " + CString( ::strerror( errno ) );
        return false;
    }

    struct stat info;
    struct statvfs fileSystemInfo;
    bool safe = 0 == ::fstat( fd, &info );
    if ( !safe )
        problem = "the file cannot be examined";
    else
    if ( !S_ISREG( info.st_mode ) )
    {
        safe = false;
        problem = "the path is no regular file";
    }
    else
    if ( 0 != info.st_uid && info.st_uid != ::geteuid() )
    {
        safe = false;
        problem = "the file is owned by neither root nor the user of the process";
    }
    else
    if ( 0 != ( info.st_mode & ( S_IWGRP | S_IWOTH ) ) )
    {
        safe = false;
        problem = "the group or others can write the file";
    }
    else
    if ( 0 != ( info.st_mode & S_IROTH ) )
    {
        safe = false;
        problem = "others can read the file";
    }
    else
    if ( !assumeReadOnlyFileSystemForTesting && ( 0 != ::fstatvfs( fd, &fileSystemInfo ) || 0 == ( fileSystemInfo.f_flag & ST_RDONLY ) ) )
    {
        safe = false;
        problem = "the file system of the file is not mounted read only";
    }
    else
    if ( info.st_size > (off_t) maxBytes )
    {
        safe = false;
        problem = "the file is too large";
    }

    if ( safe )
    {
        const UInt32 total = (UInt32) info.st_size;
        content.SetBufferSize( total > 0 ? total : 1, false );
        UInt32 got = 0;
        while ( got < total )
        {
            ssize_t chunk = ::read( fd, static_cast< char* >( content.GetBufferPtr() ) + got, total - got );
            if ( chunk < 0 && EINTR == errno )
                continue;
            if ( chunk <= 0 )
                break;
            got += (UInt32) chunk;
        }
        content.SetDataSize( got );
        if ( got != total )
        {
            safe = false;
            problem = "the file cannot be read";
        }
    }
    ::close( fd );
    if ( !safe )
        WipeAndFreeSecret( content );
    return safe;

    #else

    problem = "mounted-secret is a POSIX mode";
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

FILE*
OpenFileStream( const CString& filename, const char* mode )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    if ( ::MultiByteToWideChar( CP_UTF8, MB_ERR_INVALID_CHARS, filename.C_String(), -1, NULL, 0 ) > 0 )
        return ::_wfopen( ToWString( filename ).c_str(), ToWString( mode ).c_str() );

    #endif

    return fopen( filename.C_String(), mode );
}

/*-------------------------------------------------------------------------*/

bool
FileExists( const CString& filename )
{GUCEF_TRACE;

    if ( !filename.IsNULLOrEmpty() )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        std::wstring wFilename = ToWString( RelativePath( filename ) );

        WIN32_FIND_DATAW FileInfo;
        HANDLE hFind = GUCEF_NULL;
        hFind = FindFirstFileW( wFilename.c_str(), &FileInfo );
        if ( hFind != INVALID_HANDLE_VALUE )
        {
            FindClose( hFind );

            /* make sure we found a file not a directory */
            return !( FileInfo.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY );
        }
        return 0;

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        /* make sure we found a file not a directory, same as on Windows */
        struct stat buf;
        return stat( RelativePath( filename ).C_String(), &buf ) == 0 && !S_ISDIR( buf.st_mode );

        #else

        FILE* fptr = fopen( RelativePath( filename ).C_String(), "rb" );
        fclose( fptr );
        return GUCEF_NULL != fptr;

        #endif
    }
    return false;
}

/*-------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
bool TryResolveLinuxSymlinkPath( const CString& symlinkPath, CString& resolvedPath );
#endif

/*-------------------------------------------------------------------------*/

bool
IsSymbolicLink( const CString& path )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return false;
    const CString actualPath = RelativePath( path );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    std::wstring wPath = ToWString( actualPath );
    const DWORD attributes = ::GetFileAttributesW( wPath.c_str() );
    if ( INVALID_FILE_ATTRIBUTES == attributes || 0 == ( attributes & FILE_ATTRIBUTE_REPARSE_POINT ) )
        return false;
    WIN32_FIND_DATAW findData;
    HANDLE findHandle = ::FindFirstFileW( wPath.c_str(), &findData );
    if ( INVALID_HANDLE_VALUE == findHandle )
        return false;
    const bool isLink = IO_REPARSE_TAG_SYMLINK == findData.dwReserved0 || IO_REPARSE_TAG_MOUNT_POINT == findData.dwReserved0;
    ::FindClose( findHandle );
    return isLink;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    struct stat info;
    return 0 == ::lstat( actualPath.C_String(), &info ) && S_ISLNK( info.st_mode );

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

/** The reparse data of a symbolic link or a junction, which the headers for user mode code do not have */
struct SGucefReparseDataBuffer
{
    ULONG reparseTag;
    USHORT reparseDataLength;
    USHORT reserved;
    union
    {
        struct
        {
            USHORT substituteNameOffset;
            USHORT substituteNameLength;
            USHORT printNameOffset;
            USHORT printNameLength;
            ULONG flags;
            WCHAR pathBuffer[ 1 ];
        } symbolicLink;
        struct
        {
            USHORT substituteNameOffset;
            USHORT substituteNameLength;
            USHORT printNameOffset;
            USHORT printNameLength;
            WCHAR pathBuffer[ 1 ];
        } mountPoint;
    } data;
};

#endif

/*-------------------------------------------------------------------------*/

bool
ReadLink( const CString& linkPath ,
          CString& target         )
{GUCEF_TRACE;

    target.Clear();
    if ( linkPath.IsNULLOrEmpty() )
        return false;
    const CString actualPath = RelativePath( linkPath );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    if ( !IsSymbolicLink( actualPath ) )
        return false;
    std::wstring wPath = ToWString( actualPath );
    HANDLE handle = ::CreateFileW( wPath.c_str(), FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, GUCEF_NULL,
                                   OPEN_EXISTING, FILE_FLAG_OPEN_REPARSE_POINT | FILE_FLAG_BACKUP_SEMANTICS, GUCEF_NULL );
    if ( INVALID_HANDLE_VALUE == handle )
        return false;

    GUCEF::vector< char > buffer( MAXIMUM_REPARSE_DATA_BUFFER_SIZE );
    DWORD bytesReturned = 0;
    const BOOL read = ::DeviceIoControl( handle, FSCTL_GET_REPARSE_POINT, GUCEF_NULL, 0, &buffer[ 0 ], (DWORD) buffer.size(), &bytesReturned, GUCEF_NULL );
    ::CloseHandle( handle );
    if ( FALSE == read || bytesReturned < sizeof( SGucefReparseDataBuffer ) )
        return false;

    const SGucefReparseDataBuffer* reparse = reinterpret_cast< const SGucefReparseDataBuffer* >( &buffer[ 0 ] );
    const WCHAR* pathBuffer = GUCEF_NULL;
    USHORT substituteOffset = 0, substituteLength = 0, printOffset = 0, printLength = 0;
    if ( IO_REPARSE_TAG_SYMLINK == reparse->reparseTag )
    {
        pathBuffer = reparse->data.symbolicLink.pathBuffer;
        substituteOffset = reparse->data.symbolicLink.substituteNameOffset;
        substituteLength = reparse->data.symbolicLink.substituteNameLength;
        printOffset = reparse->data.symbolicLink.printNameOffset;
        printLength = reparse->data.symbolicLink.printNameLength;
    }
    else
    if ( IO_REPARSE_TAG_MOUNT_POINT == reparse->reparseTag )
    {
        pathBuffer = reparse->data.mountPoint.pathBuffer;
        substituteOffset = reparse->data.mountPoint.substituteNameOffset;
        substituteLength = reparse->data.mountPoint.substituteNameLength;
        printOffset = reparse->data.mountPoint.printNameOffset;
        printLength = reparse->data.mountPoint.printNameLength;
    }
    else
        return false;

    // the offsets are in bytes from the start of the path buffer
    std::wstring name;
    if ( printLength > 0 )
        name.assign( pathBuffer + printOffset / sizeof( WCHAR ), printLength / sizeof( WCHAR ) );
    else
    {
        name.assign( pathBuffer + substituteOffset / sizeof( WCHAR ), substituteLength / sizeof( WCHAR ) );
        if ( name.compare( 0, 4, L"\\??\\" ) == 0 )
            name.erase( 0, 4 );
    }
    target = ToString( name );
    return !target.IsNULLOrEmpty();

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    return TryResolveLinuxSymlinkPath( actualPath, target );

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
ResolveRealPath( const CString& path    ,
                 CString& resolvedPath  )
{GUCEF_TRACE;

    resolvedPath.Clear();
    if ( path.IsNULLOrEmpty() )
        return false;
    const CString actualPath = RelativePath( path );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // GetFinalPathNameByHandleW() of kernel32 (Windows Vista and later), looked up at run time so the code builds whatever
    // _WIN32_WINNT the build targets. Its flags 0: FILE_NAME_NORMALIZED and VOLUME_NAME_DOS
    typedef DWORD ( WINAPI *TGetFinalPathNameByHandleW )( HANDLE file, LPWSTR path, DWORD pathLength, DWORD flags );
    static TGetFinalPathNameByHandleW getFinalPathNameByHandleW =
        (TGetFinalPathNameByHandleW) ::GetProcAddress( ::GetModuleHandleA( "kernel32.dll" ), "GetFinalPathNameByHandleW" );
    if ( GUCEF_NULL == getFinalPathNameByHandleW )
        return false;

    std::wstring wPath = ToWString( actualPath );
    HANDLE handle = ::CreateFileW( wPath.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, GUCEF_NULL,
                                   OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, GUCEF_NULL );
    if ( INVALID_HANDLE_VALUE == handle )
        return false;

    GUCEF::vector< WCHAR > buffer( MAX_PATH + 1 );
    DWORD length = getFinalPathNameByHandleW( handle, &buffer[ 0 ], (DWORD) buffer.size(), 0 );
    if ( length >= buffer.size() )
    {
        // the size it needs, including the terminating zero
        buffer.resize( length + 1 );
        length = getFinalPathNameByHandleW( handle, &buffer[ 0 ], (DWORD) buffer.size(), 0 );
    }
    ::CloseHandle( handle );
    if ( 0 == length || length >= buffer.size() )
        return false;

    std::wstring name( &buffer[ 0 ], length );
    if ( name.compare( 0, 8, L"\\\\?\\UNC\\" ) == 0 )
        name = L"\\\\" + name.substr( 8 );
    else
    if ( name.compare( 0, 4, L"\\\\?\\" ) == 0 )
        name.erase( 0, 4 );
    resolvedPath = ToString( name );
    return !resolvedPath.IsNULLOrEmpty();

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    char resolved[ PATH_MAX ];
    if ( GUCEF_NULL == ::realpath( actualPath.C_String(), resolved ) )
        return false;
    resolvedPath = resolved;
    return true;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CreateSymbolicLink( const CString& linkPath ,
                    const CString& target   ,
                    bool targetIsDirectory  )
{GUCEF_TRACE;

    if ( linkPath.IsNULLOrEmpty() || target.IsNULLOrEmpty() )
        return false;
    const CString actualPath = RelativePath( linkPath );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    std::wstring wLink = ToWString( actualPath );
    std::wstring wTarget = ToWString( target );
    for ( size_t i=0; i<wTarget.size(); ++i )
        if ( L'/' == wTarget[ i ] )
            wTarget[ i ] = L'\\';

    #ifndef SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE
    #define SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE 0x2
    #endif
    const DWORD directoryFlag = targetIsDirectory ? SYMBOLIC_LINK_FLAG_DIRECTORY : 0;
    if ( 0 != ::CreateSymbolicLinkW( wLink.c_str(), wTarget.c_str(), directoryFlag | SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE ) )
        return true;

    // a system that does not know the flag for unprivileged creation takes the call without it
    if ( ERROR_INVALID_PARAMETER == ::GetLastError() )
        return 0 != ::CreateSymbolicLinkW( wLink.c_str(), wTarget.c_str(), directoryFlag );
    return false;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    return 0 == ::symlink( target.C_String(), actualPath.C_String() );

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
DeleteLink( const CString& linkPath )
{GUCEF_TRACE;

    if ( !IsSymbolicLink( linkPath ) )
        return false;
    const CString actualPath = RelativePath( linkPath );

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // a link to a directory is removed as a directory, which leaves its target alone
    std::wstring wPath = ToWString( actualPath );
    return 0 != ::RemoveDirectoryW( wPath.c_str() ) || 0 != ::DeleteFileW( wPath.c_str() );

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    return 0 == ::unlink( actualPath.C_String() );

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
DeleteDir( const CString& path       ,
           const bool deleteContents )
{GUCEF_TRACE;

    // . and .. name another directory than the one the path seems to be about: never deleted
    CString lastSegment = path.ReplaceChar( GUCEF_DIRSEPCHAROPPOSITE, GUCEF_DIRSEPCHAR );
    while ( lastSegment.Length() > 1 && GUCEF_DIRSEPCHAR == lastSegment[ lastSegment.Length() - 1 ] )
        lastSegment = lastSegment.CutChars( 1, false );
    Int32 lastSep = lastSegment.HasChar( GUCEF_DIRSEPCHAR, false );
    if ( lastSep >= 0 )
        lastSegment = lastSegment.CutChars( (UInt32) lastSep + 1, true );
    if ( "." == lastSegment || ".." == lastSegment )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "DeleteDir: Refusing to delete " << path << ", . and .. are not deleted" );
        return false;
    }

    const CString actualPath = RelativePath( path );
    if ( !DirExists( actualPath ) )
        return false;

    // A path that is a link to a directory is removed as the link: what it points to is not in the directory and stays
    if ( IsSymbolicLink( actualPath ) )
        return DeleteLink( actualPath );

    if ( deleteContents )
    {
        // The entries are gathered first, removing entries while a listing is open is not portable.
        // A symlink is removed as the link: what it points to is outside the directory and stays
        CString::StringVector files;
        CString::StringVector dirs;
        CString::StringVector links;
        CFileSystemIterator it;
        if ( it.FindFirst( actualPath ) )
        {
            do
            {
                const CString name = it.GetResourceName();
                if ( name.IsNULLOrEmpty() || "." == name || ".." == name ||
                     -1 < name.HasChar( GUCEF_DIRSEPCHAR, true ) || -1 < name.HasChar( GUCEF_DIRSEPCHAROPPOSITE, true ) )
                {
                    GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "DeleteDir: Refusing to delete " << actualPath << ", its listing has the entry \"" << name << "\"" );
                    it.FindClose();
                    return false;
                }
                const CString entryPath = CombinePath( actualPath, name );
                if ( it.IsSymlink() )
                    links.push_back( entryPath );
                else
                if ( it.IsADirectory() )
                    dirs.push_back( entryPath );
                else
                    files.push_back( entryPath );
            }
            while ( it.FindNext() );
            it.FindClose();
        }

        for ( CString::StringVector::const_iterator i = files.begin(); i != files.end(); ++i )
        {
            if ( !DeleteFile( (*i) ) )
            {
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "DeleteDir: Failed to delete file " << (*i) << " in " << actualPath );
                return false;
            }
        }
        for ( CString::StringVector::const_iterator i = links.begin(); i != links.end(); ++i )
        {
            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
            // A link to a directory is removed as a directory, which leaves its target alone
            std::wstring wLink = ToWString( (*i) );
            bool removed = 0 != ::RemoveDirectoryW( wLink.c_str() ) || 0 != ::DeleteFileW( wLink.c_str() );
            #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
            bool removed = 0 == ::unlink( (*i).C_String() );
            #else
            bool removed = false;
            #endif
            if ( !removed )
            {
                GUCEF_ERROR_LOG( LOGLEVEL_NORMAL, "DeleteDir: Failed to delete the link " << (*i) << " in " << actualPath );
                return false;
            }
        }
        for ( CString::StringVector::const_iterator i = dirs.begin(); i != dirs.end(); ++i )
        {
            if ( !DeleteDir( (*i), true ) )
                return false;
        }
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    std::wstring wPath = ToWString( actualPath );
    return 0 != ::RemoveDirectoryW( wPath.c_str() );

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    return 0 == ::rmdir( actualPath.C_String() );

    #else

    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "DeleteDir: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
DirExists( const CString& path )
{GUCEF_TRACE;

    if ( !path.IsNULLOrEmpty() )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        std::wstring wPath = ToWString( path );

        // FindFirstFile() fails on a path with a trailing separator whereas the other platforms accept them for directories
        const DWORD attributes = GetFileAttributesW( wPath.c_str() );
        return INVALID_FILE_ATTRIBUTES != attributes && ( attributes & FILE_ATTRIBUTE_DIRECTORY ) > 0;

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        struct stat buf;
        if ( stat( path.C_String(), &buf ) == 0 )
            if ( ( buf.st_mode & S_IFDIR ) != 0 )
                return true;
        return false;

        #else

        FILE *fptr = fopen( filename.C_String(), "rb" );
        fclose( fptr );
        return fptr > 0;

        #endif
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
PathExists( const CString& path )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    std::wstring utf16Path = ToWString( path );
    if ( utf16Path.size() > 0 )
        return ::GetFileAttributesW( utf16Path.c_str() ) != INVALID_FILE_ATTRIBUTES;
    return false;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    struct stat buf;
    return ( stat( path.C_String(), &buf ) == 0 );

    #else

    /*
     *  Unsupported platform
     */
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
CreatePathDirectories( const CString& path )
{GUCEF_TRACE;

    Int32 delimIndex = path.HasChar( GUCEF_DIRSEPCHAR, false );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    // both are separators here and paths mix them: the last of either ends the directory part
    const Int32 oppositeIndex = path.HasChar( GUCEF_DIRSEPCHAROPPOSITE, false );
    if ( oppositeIndex > delimIndex )
        delimIndex = oppositeIndex;
    #else
    if ( delimIndex < 0 )
        delimIndex = path.HasChar( GUCEF_DIRSEPCHAROPPOSITE, false );
    #endif

    if ( delimIndex >= 0 )
    {
        CString dirs = path.SubstrToIndex( (UInt32) delimIndex, true );
        return CreateDirs( dirs );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

/* the file type tests and symbolic link reading in this part are POSIX, macOS has them as well */

inline bool
IsSpecialLinuxFile( const struct stat& fileStat )
{GUCEF_TRACE;

    // File type masks:
    //  S_IFMT = bit mask for the file type bit fields
    //  S_IFLNK = symbolic link
    //  S_IFREG = regular file
    //  S_IFCHR = character device
    //  S_IFBLK = block device
    //  S_IFIFO = FIFO
    //  S_IFSOCK = socket

    //bool isRegularFile = S_ISREG( fileStat.st_mode );
    bool isDirectory = S_ISDIR( fileStat.st_mode );
    bool isBlockDevice = S_ISBLK( fileStat.st_mode );
    bool isSymLink = S_ISLNK( fileStat.st_mode );
    bool isCharDevice = S_ISCHR( fileStat.st_mode );
    bool isFifo = S_ISFIFO( fileStat.st_mode );
    bool isSocket = S_ISSOCK( fileStat.st_mode );
    //bool isSpecialNamed = S_ISNAM( fileStat.st_mode );
    return !isDirectory && ( isSymLink || isCharDevice || isFifo || isSocket );
}

/*-------------------------------------------------------------------------*/

inline bool
IsLinuxUserSpaceApiFile( const CString& filename )
{GUCEF_TRACE;

    if ( filename.StartsWith( "/proc/" ) || filename.StartsWith( "/sys/" ) )
        return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
TryResolveLinuxSymlinkPath( const CString& symlinkPath, CString& resolvedPath )
{GUCEF_TRACE;

    resolvedPath.Clear();

    if ( !symlinkPath.IsNULLOrEmpty()  )
    {
        CString linkedPath;
        UInt32 bufferSize = 256;
        while ( true )
        {
            linkedPath.Reserve( bufferSize );
            char* buffer = linkedPath.C_String();
            if ( GUCEF_NULL == buffer )
                return false;

            const Int32 bytesRead = (Int32) readlink( symlinkPath.C_String(), buffer, bufferSize );
            if ( -1 == bytesRead )
                return false;

            // A full buffer means the target may not have fit: read it again into a bigger one.
            // readlink() does not terminate what it writes
            if ( (UInt32) bytesRead < bufferSize )
            {
                buffer[ bytesRead ] = '\0';
                break;
            }
            bufferSize *= 2;
        }

        linkedPath.DetermineLength();
        resolvedPath = linkedPath;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

#endif /* POSIX helpers ? */

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) )

/* the rest are the udev and procfs based functions: Linux only */

bool
GetDeviceUUIDFromUdev( int major, int minor, CString& uuid )
{GUCEF_TRACE;

    uuid.Clear();

    CString udevPath = "/run/udev/data/b" + ToString( (Int32)major ) + ":" + ToString( (Int32)minor );
    std::ifstream udevFile( udevPath.STL_String().c_str() );
    if ( udevFile.is_open() )
    {
        std::string line;
        while ( std::getline( udevFile, line ) )
        {
            // P = path (or devpath)
            // N = name
            // L = link_priority - The default is 0
            // S = link (or symlink)
            // E = property. The E is probably because properties are accessed with ENV{key}
            if ( line.find( "E:ID_FS_UUID=" ) != std::string::npos )
            {
                uuid = line.substr(line.find("=") + 1);
                return true;
            }
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

// Function to get the major and minor numbers of a device
bool
GetDeviceVersionNumbers( const CString& device, int& major, int& minor )
{GUCEF_TRACE;

    major = 0;
    minor = 0;

    std::string devPath = "/sys/class/block/" + device + "/dev";
    std::ifstream devFile( devPath.c_str() );
    std::string devNumbers;
    if ( devFile.is_open() )
    {
        std::getline( devFile, devNumbers );

        std::istringstream iss(devNumbers);
        char colon;
        iss >> major >> colon >> minor;

        return true;
    }

    return false;
}

/*-------------------------------------------------------------------------*/

bool
GetDeviceUUIDForDeviceName( const CString& deviceName, CString& uuid )
{GUCEF_TRACE;

    // Try method 1:
    if ( LoadTextFileAsString( "/sys/class/block/" + deviceName + "/uuid", uuid, false ) )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "GetDeviceUUIDForDeviceName: used /sys/class/block/<device>/uuid to resolve " +
            deviceName + " to " + uuid );
        return true;
    }

    // Try method 2:
    int devMajorVersion = 0;
    int devMinorVersion = 0;
    if ( GetDeviceVersionNumbers( deviceName, devMajorVersion, devMinorVersion ) )
    {
        if ( GetDeviceUUIDFromUdev( devMajorVersion, devMinorVersion, uuid ) )
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "GetDeviceUUIDForDeviceName: used /run/udev/data/ to resolve " +
                deviceName + " with version " +
                ToString( devMajorVersion ) + "." + ToString( devMinorVersion ) + " to " + uuid );
            return true;
        }
    }

    // Fallback method 3:
    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    if ( TryToDetermineIfRunningInContainer() )
    #endif
    {
        // We think we are in a container, as such we have no hope of getting the UUID unless the container is
        // running as privileged. As such we will generate a fake unique id as a substitution for our API calls
        if ( 0 != devMajorVersion && 0 != devMinorVersion )
        {
            uuid = "fakeuuid:" + deviceName + "_" + ToString( (Int32)devMajorVersion ) + ":" + ToString( (Int32)devMinorVersion );

            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "GetDeviceUUIDForDeviceName: Suspected containerized environment. Will generate fake substitute uuid since hardware specifics are not accessible from " +
                deviceName + " with version " +
                ToString( (Int32)devMajorVersion ) + ":" + ToString( (Int32)devMinorVersion ) + " to " + uuid );
            return true;
        }

        uuid = "fakeuuid:" + deviceName;

        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "GetDeviceUUIDForDeviceName: Suspected containerized environment. Will generate fake substitute uuid since hardware specifics are not accessible from " +
            deviceName + " without a version to " + uuid );
        return true;
    }

    return false;
}

/*-------------------------------------------------------------------------*/

class GUCEF_HIDDEN CLinuxProcMountsInfo
{
    public:

    CString device;
    CString mountPoint;
    CString filesystemType;
    CString mountOptions;
    bool dump;
    Int32 pass;

    CLinuxProcMountsInfo( void )
        : device()
        , mountPoint()
        , filesystemType()
        , mountOptions()
        , dump( false )
        , pass( 0 )
    {GUCEF_TRACE;

    }

    bool TryParseString( const CString& str )
    {GUCEF_TRACE;

        CString::StringVector data = str.ParseElements( ' ', false );

        // the information is stored positionally
        if ( data.size() > 0 )
            device = data[ 0 ];
        if ( data.size() > 1 )
            mountPoint = data[ 1 ];
        if ( data.size() > 2 )
            filesystemType = data[ 2 ];
        if ( data.size() > 3 )
            mountOptions = data[ 3 ];
        if ( data.size() > 4 )
            dump = StringToBool( data[ 4 ], false );
        if ( data.size() > 5 )
            pass = StringToInt32( data[ 5 ], 0 );

        return true;
    }

};

typedef GUCEF::vector< CLinuxProcMountsInfo, gucef_allocator< CLinuxProcMountsInfo > >  TLinuxProcMountsInfoVector;

/*-------------------------------------------------------------------------*/

bool
ParseLinuxProcMounts( TLinuxProcMountsInfoVector& mounts )
{GUCEF_TRACE;

    CString mountFileContent;
    if ( LoadTextFileAsString( "/proc/mounts", mountFileContent, true, "\n" ) )
    {
        bool totalSuccess = true;

        CString::StringVector lines = mountFileContent.ParseElements( '\n', false );
        mounts.reserve( lines.size() );

        CString::StringVector::iterator i = lines.begin();
        while ( i != lines.end() )
        {
            const CString& line = (*i);

            mounts.push_back( CLinuxProcMountsInfo() );
            CLinuxProcMountsInfo& info = mounts.back();

            if ( !info.TryParseString( line ) )
            {
                mounts.pop_back();
                totalSuccess = false;
            }
            ++i;
        }

        return totalSuccess;
    }

    return false;
}

/*-------------------------------------------------------------------------*/

bool GUCEF_HIDDEN
GetMountPathForDeviceName( const CString& deviceName ,
                           CString& mountPath        )
{GUCEF_TRACE;

    mountPath.Clear();

    TLinuxProcMountsInfoVector mounts;
    if ( ParseLinuxProcMounts( mounts ) )
    {
        TLinuxProcMountsInfoVector::iterator i = mounts.begin();
        while ( i != mounts.end() )
        {
            CLinuxProcMountsInfo& info = (*i);
            if ( deviceName == info.device )
            {
                mountPath = info.mountPoint;
                return true;
            }
            ++i;
        }
    }
    return false;
}

#endif /* Linux or Android ? */

/*-------------------------------------------------------------------------*/

UInt64
FileSize( const CString& filename )
{GUCEF_TRACE;

    if ( !filename.IsNULLOrEmpty() )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        std::wstring wFilename = ToWString( RelativePath( filename ) );

        UInt64 lfilesize = 0;
        WIN32_FIND_DATAW FileInfo;
        HANDLE hFind;
        hFind = FindFirstFileW( wFilename.c_str(), &FileInfo );
        if ( hFind == INVALID_HANDLE_VALUE )
        {
            lfilesize = 0;
        }
        else
        {
            lfilesize = ( (UInt64) FileInfo.nFileSizeHigh << 32 ) | FileInfo.nFileSizeLow;
            FindClose( hFind );
        }
        return lfilesize;

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        struct stat statInfo;
        int result;
        result = stat( RelativePath( filename.C_String() ).C_String(), &statInfo );
        if ( result == 0 )
        {
            if ( 0 == statInfo.st_size )
            {
                // A file size of 0 doesnt per se mean its actually 0 on Linux for special system files
                // Those are generated on demand and are user space APIs
                // As such the file size can also fluctuate but in a way that is no different from other
                // file types where in between non-transactional/atomic operations someone could change a file
                // Only the generated files of the kernel's interfaces (/proc, /sys) are read for their size. A
                // character device, a FIFO or a socket has no size: reading one to its end never ends (/dev/zero,
                // /dev/full, /dev/urandom), blocks (a FIFO without a writer) or takes what is meant for someone else
                if ( IsSpecialLinuxFile( statInfo ) && !IsLinuxUserSpaceApiFile( filename ) )
                    return 0;
                if ( IsLinuxUserSpaceApiFile( filename ) )
                {
                    FILE* fptr = fopen( filename.C_String(), "rb" );
                    if ( GUCEF_NULL != fptr )
                    {
                        // Only way to get the data size for these is to actually read the data
                        // data size is normally small so this should not take long
                        UInt64 filesize = 0;
                        size_t bytesRead = 0;
                        char dummyBuffer[ 256 ];
                        do
                        {
                            bytesRead = fread( dummyBuffer, 1, 256, fptr );
                            filesize += bytesRead;
                        }
                        while ( bytesRead >= 256 );
                        fclose( fptr );
                        fptr = GUCEF_NULL;

                        return filesize;
                    }

                    return 0;
                }
            }

            return statInfo.st_size;

        }
        return 0;

        #else

        UInt64 filesize = 0;
        FILE *fptr = fopen( RelativePath( filename ).C_String(), "rb" );
        fseek( fptr, 0, SEEK_END );
        filesize = ftell( fptr );
        fclose( fptr );
        return filesize;

        #endif
    }

    return 0;
}

/*-------------------------------------------------------------------------*/

bool
TruncateFile( const CString& filename, UInt64 newSize )
{GUCEF_TRACE;

    if ( filename.IsNULLOrEmpty() )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    std::wstring wFilename = ToWString( RelativePath( filename ) );
    int fd = -1;
    if ( 0 != _wsopen_s( &fd, wFilename.c_str(), _O_RDWR | _O_BINARY, _SH_DENYNO, _S_IREAD | _S_IWRITE ) || fd < 0 )
        return false;
    const bool success = 0 == _chsize_s( fd, (__int64) newSize );
    _close( fd );
    return success;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    return 0 == ::truncate( RelativePath( filename ).C_String(), (off_t) newSize );

    #else

    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "TruncateFile: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

CString
ConvertGuidToDeviceName( const CString& volumeGuid )
{GUCEF_TRACE;

    // A device path differes from a Windows UNC path in that it does not have the "\\?\" prefix nor the trailing backslash
    // The device path is also not prefixed with "\\.\\" as is the case for a UNC path
    if ( volumeGuid.IsNULLOrEmpty() )
        return CString::Empty;

    if ( volumeGuid.HasSubstr( "\\\\?\\Volume{", true ) == 0 )
    {
        // The volume GUID is actually already in path format
        return volumeGuid;
    }

    CString volumePath = "\\.\\Volume" + volumeGuid ;
    return volumePath;
}

/*-------------------------------------------------------------------------*/

CString
ConvertGuidToRawVolumePath( const CString& volumeGuid )
{GUCEF_TRACE;

    // A device path differes from a Windows UNC path in that it does not have the "\\?\" prefix nor the trailing backslash
    // The device path is also not prefixed with "\\.\\" as is the case for a UNC path
    if ( volumeGuid.IsNULLOrEmpty() )
        return CString::Empty;

    // check for device path format
    if ( volumeGuid.HasSubstr( "\\\\?\\Volume{", true ) == 0 )
    {
        // The volume GUID is actually already in path format
        return volumeGuid;
    }

    // use extended path format
    CString volumePath = "\\\\?\\Volume" + volumeGuid;
    return volumePath;
}

/*-------------------------------------------------------------------------*/

CString
ConvertGuidToDirPath( const CString& volumeGuid )
{GUCEF_TRACE;

    // A device path differes from a Windows UNC path in that it does not have the "\\?\" prefix nor the trailing backslash
    // The device path is also not prefixed with "\\.\\" as is the case for a UNC path
    if ( volumeGuid.IsNULLOrEmpty() )
        return CString::Empty;

    // check for device path format
    if ( volumeGuid.HasSubstr( "\\\\?\\Volume{", true ) == 0 )
    {
        // The volume GUID is actually already in path format
        return volumeGuid;
    }

    // use extended path format
    CString volumePath = "\\\\?\\Volume" + volumeGuid + "\\";
    return volumePath;
}

/*-------------------------------------------------------------------------*/

#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

CString
ConvertGuidToVolumePath( const CString& volumeGuid, bool haveTrailingSlash )
{GUCEF_TRACE;

    if ( volumeGuid.IsNULLOrEmpty() )
        return CString::Empty;

    if ( !volumeGuid.StartsWith( "fakeuuid:" ) )
    {
        if ( '/' == volumeGuid[ 0 ] )
        {
            // The volume GUID is actually already in path format
            return volumeGuid;
        }

        CString volumePath = "/dev/disk/by-uuid/" + volumeGuid;
        return volumePath;
    }
    else
    {
        // since we have a fake uuid we need to go based on device name
        CString deviceName;
        bool hasVersionInfo = false;
        int majorVersion = 0;
        int minorVersion = 0;
        if ( ParseFakeUUID( volumeGuid, deviceName, hasVersionInfo, majorVersion, minorVersion ) )
        {
            CString mountPath;
            if ( GetMountPathForDeviceName( deviceName, mountPath ) )
            {
                return mountPath;
            }
        }
    }

    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

#else

CString
ConvertGuidToVolumePath( const CString& volumeGuid )
{GUCEF_TRACE;

    return CString::Empty; // no implementation for this platform
}

#endif

/*-------------------------------------------------------------------------*/

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

std::wstring GUCEF_HIDDEN
FormatPathForQueryDosDevice( const std::wstring& path )
{
    std::wstring formattedPath = path;

    // 1. Check for drive letter
    if (formattedPath.length() == 2 && formattedPath[1] == L':') {
        formattedPath += L'\\';
        return formattedPath;
    }

    // 2. Check for mount point
      if (formattedPath.length() > 1 && formattedPath.back() == L'\\')
      {
          size_t secondLastSlash = formattedPath.rfind(L'\\', formattedPath.length() - 2);
          if (secondLastSlash != std::wstring::npos && secondLastSlash > 0 && formattedPath[secondLastSlash - 1] == L':')
              return formattedPath;
      }

    // 3. Remove trailing backslash (if not drive letter)
    if (!formattedPath.empty() && formattedPath.back() == L'\\') {
        formattedPath.pop_back();
    }

    return formattedPath;
}

/*-------------------------------------------------------------------------*/

bool GUCEF_HIDDEN
GetKernelLevelSymlinkForPath( const CString& path ,
                              CString& devicePath )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return false;

    wchar_t deviceInfo[ MAX_PATH ] = {0};

    // clear the last error (if any)
    UInt64 errorCode = static_cast< UInt64 >( ::GetLastError() );

    // Call QueryDosDeviceW to get the device information. The path needs to be formatted just right
    std::wstring wPath = FormatPathForQueryDosDevice( ToWString( path ) );
    DWORD result = ::QueryDosDeviceW( wPath.c_str(), deviceInfo, MAX_PATH );
    if ( 0 != result )
    {
        CString foundDeviceInfo = ToString( deviceInfo );
        Int32 offset = foundDeviceInfo.HasSubstr( "HarddiskVolume" );
        if ( offset > 0 )
        {
            devicePath = foundDeviceInfo;
            return true;
        }
    }
    else
    {
        errorCode = static_cast< UInt64 >( ::GetLastError() );
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "GetPhysicalDriveFromGUID: QueryDosDeviceW error code: " + ToString( errorCode ) );
    }

    return false;
}

/*-------------------------------------------------------------------------*/

bool GUCEF_HIDDEN
Win32GetDiskGeometryFromDriver( CStorageDeviceInformation& info )
{GUCEF_TRACE;

    if ( info.deviceId.IsNULLOrEmpty() )
        return false;

    if ( info.hasGeometry )
        return true; // already has the geometry info

    std::wstring wDeviceId = ToWString( info.deviceId );

    HANDLE hDevice = ::CreateFileW( wDeviceId.c_str(), GENERIC_READ,
                                FILE_SHARE_READ | FILE_SHARE_WRITE, GUCEF_NULL,
                                OPEN_EXISTING, 0, GUCEF_NULL);

    if ( hDevice == INVALID_HANDLE_VALUE )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "Win32GetDiskGeometry: Failed to open device with id: " + info.deviceId );
        return false;
    }

    ::DISK_GEOMETRY dg;
    memset( &dg, 0, sizeof(dg) ); // Initialize the structure to zero
    DWORD bytesReturned = 0;

    BOOL success = ::DeviceIoControl( hDevice, IOCTL_DISK_GET_DRIVE_GEOMETRY, GUCEF_NULL, 0,
                             &dg, sizeof(dg), &bytesReturned, GUCEF_NULL);
    if ( 0 != success )
    {
        info.geometry.hasCylinderCount = true;
        info.geometry.cylinderCount = dg.Cylinders.QuadPart;
        info.geometry.hasTracksPerCylinder = true;
        info.geometry.tracksPerCylinder = dg.TracksPerCylinder;
        info.geometry.hasSectorsPerTrack = true;
        info.geometry.sectorsPerTrack = dg.SectorsPerTrack;
        info.geometry.hasBytesPerSector = true;
        info.geometry.bytesPerSector = dg.BytesPerSector;
        info.geometry.hasIsRemovable = true;
        info.geometry.isRemovable = (dg.MediaType == RemovableMedia);

        info.hasGeometry = true;

    }
    else
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "Win32GetDiskGeometry: DeviceIoControl failed to get disk geometry for device with id: " + info.deviceId );
    }

    CloseHandle( hDevice );
    hDevice = INVALID_HANDLE_VALUE;

    return 0 != success;
}

/*-------------------------------------------------------------------------*/

bool GUCEF_HIDDEN
Win32GetDiskGeometry( CStorageDeviceInfoOSData& osData ,
                      CStorageDeviceInformation& info  )
{GUCEF_TRACE;

    if ( IsRunningAsElevatedAdmin() )
        return Win32GetDiskGeometryFromDriver( info );

    return true; // we did the best we could, no error per se, check has* flags
}

/*-------------------------------------------------------------------------*/

bool
Win32GetStoragePerfStatsFromDriver( const std::wstring& filePath ,
                                    CStoragePerfStats& perfStats )
{GUCEF_TRACE;

    HANDLE hDevice = ::CreateFileW( filePath.c_str(), GENERIC_READ,
                                FILE_SHARE_READ | FILE_SHARE_WRITE, GUCEF_NULL,
                                OPEN_EXISTING, 0, GUCEF_NULL);

    if ( hDevice == INVALID_HANDLE_VALUE )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "Win32GetDiskPerfStats: Failed to open device : " + ToString( filePath ) );
        return false;
    }

    ::DISK_PERFORMANCE diskPerformance;
    memset( &diskPerformance, 0, sizeof(diskPerformance) ); // Initialize the structure to zero
    DWORD bytesReturned;

    BOOL success = ::DeviceIoControl( hDevice, IOCTL_DISK_PERFORMANCE, GUCEF_NULL, 0,
                                        &diskPerformance, sizeof(diskPerformance),
                                        &bytesReturned, GUCEF_NULL );

    if ( 0 != success )
    {
        perfStats.hasBytesRead = true;
        perfStats.bytesRead = diskPerformance.BytesRead.QuadPart;
        perfStats.hasBytesWritten = true;
        perfStats.bytesWritten = diskPerformance.BytesWritten.QuadPart;
        perfStats.hasReadTimeInMs = true;
        perfStats.readTimeInMs = diskPerformance.ReadTime.QuadPart / 10000;
        perfStats.hasWriteTimeInMs = true;
        perfStats.writeTimeInMs = diskPerformance.WriteTime.QuadPart / 10000;
        perfStats.hasIdleTimeInMs = true;
        perfStats.idleTimeInMs = diskPerformance.IdleTime.QuadPart / 10000;
        perfStats.hasRequestQueueDepth = true;
        perfStats.requestQueueDepth = diskPerformance.QueueDepth;
        perfStats.hasRequestSplitCount = true;
        perfStats.requestSplitCount = diskPerformance.SplitCount;
    }
    else
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "Win32GetDiskGeometry: DeviceIoControl failed to get disk performance for device with path: " + ToString( filePath ) );
    }

    ::CloseHandle( hDevice );
    hDevice = INVALID_HANDLE_VALUE;

    return 0 != success;
}

/*-------------------------------------------------------------------------*/

bool
Win32GetDiskPerfStatsFromDriver( CStorageDeviceInfoOSData& osData ,
                                 CStorageDeviceInformation& info  )
{GUCEF_TRACE;

    // For a device we use the device id for DeviceIoControl

    if ( osData.GetDeviceId().IsNULLOrEmpty() )
        return false;

    std::wstring wDeviceId = ToWString( osData.GetDeviceId() );
    return info.hasPerfStats = Win32GetStoragePerfStatsFromDriver( wDeviceId, info.perfStats );
}

/*-------------------------------------------------------------------------*/

bool
Win32GetVolumePerfStatsFromDriver( CStorageVolumeInfoOSData& osData ,
                                   CStorageVolumeInformation& info  )
{GUCEF_TRACE;

    // For a volume we use the volume guid for DeviceIoControl

    if ( osData.GetVolumeId().IsNULLOrEmpty() )
        return false;

    std::wstring wVolumeId = ToWString( osData.GetVolumeId() );
    return info.hasPerfStats = Win32GetStoragePerfStatsFromDriver( wVolumeId, info.perfStats );
}

/*-------------------------------------------------------------------------*/

bool
Win32GetDiskPerfStats( CStorageDeviceInfoOSData& osData ,
                       CStorageDeviceInformation& info  )
{GUCEF_TRACE;

    bool totalSuccess = true;

    if ( IsRunningAsElevatedAdmin() )
    {
        // Running as an elevated admin user providers the highest performance and most accurate data
        // It negates the need to use any fallbacks
        totalSuccess = Win32GetDiskPerfStatsFromDriver( osData, info ) && totalSuccess;
    }

    // Query the PDH API
    // This is not as accurate but does not require admin rights
    // On Windows its complementory since it uses per second and avg metrics which is different from the
    // raw data we get from the driver which are running totals
    CWindowsComponentAccess* winComponentAccess = CWindowsComponentAccess::Instance();
    CPdhAccess* pdhApi = winComponentAccess->GetPdhAccess();
    if ( GUCEF_NULL != pdhApi && pdhApi->IsValid() )
    {
        bool hasNewStats = false;
        Int32 errorCode = pdhApi->GetPhysicalDevicePerfStats( osData.GetOsData()->devicePerfStatAccess, info, hasNewStats );
        totalSuccess = ( 0 == errorCode ) && totalSuccess;
    }

    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

bool
Win32GetVolumePerfStats( CStorageVolumeInfoOSData& osData ,
                         CStorageVolumeInformation& info  )
{GUCEF_TRACE;

    bool totalSuccess = true;

    if ( IsRunningAsElevatedAdmin() )
    {
        // Running as an elevated admin user providers the highest performance and most accurate data
        // It negates the need to use any fallbacks
        totalSuccess = Win32GetVolumePerfStatsFromDriver( osData, info ) && totalSuccess;
    }

    // Query the PDH API
    // This is not as accurate but does not require admin rights
    // On Windows its complementory since it uses per second and avg metrics which is different from the
    // raw data we get from the driver which are running totals
    CWindowsComponentAccess* winComponentAccess = CWindowsComponentAccess::Instance();
    CPdhAccess* pdhApi = winComponentAccess->GetPdhAccess();
    if ( GUCEF_NULL != pdhApi && pdhApi->IsValid() )
    {
        bool hasNewStats = false;
        Int32 errorCode = pdhApi->GetLogicalVolumePerfStats( osData.GetOsData()->volumePerfStatAccess, info, hasNewStats );
        totalSuccess = ( 0 == errorCode ) && totalSuccess;
    }

    return totalSuccess;
}

#endif

/*-------------------------------------------------------------------------*/

bool
GetPhysicalDeviceIdsForVolumeId( const CString& guid                    ,
                                 CStringMap& partitionId2physicalDiskId )
{GUCEF_TRACE;

    partitionId2physicalDiskId.clear();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // On Windows we can use WMI to get the device IDs
    // Do note that even WMI has a higher probability of not requiring admin rights its not garantueed
    // part of the success will depend on the user account control settings
    CWindowsComponentAccess* winComponentAccess = CWindowsComponentAccess::Instance();
    CWmiAccess* wmiApi = winComponentAccess->GetWmiAccess();
    if ( GUCEF_NULL != wmiApi && wmiApi->IsValid() )
    {
        Int32 errorCode = wmiApi->GetPhysicalDeviceIdsFromWMI( guid, partitionId2physicalDiskId );
        return 0 == errorCode;
    }
    return false;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

CStoragePerfStats::CStoragePerfStats( void )
    : hasBytesRead( false )
    , bytesRead( 0 )
    , hasBytesReadPerSec( false )
    , bytesReadPerSec( 0 )
    , hasBytesWritten( false )
    , bytesWritten( 0 )
    , hasBytesWrittenPerSec( false )
    , bytesWrittenPerSec( 0 )
    , hasReadTimeInMs( false )
    , readTimeInMs( 0 )
    , hasWriteTimeInMs( false )
    , writeTimeInMs( 0 )
    , hasIdleTimeInMs( false )
    , idleTimeInMs( 0 )
    , hasAvgReadTimePerOperationInMs( false )
    , avgReadTimePerOperationInMs( 0.0f )
    , hasAvgWriteTimePerOperationInMs( false )
    , avgWriteTimePerOperationInMs( 0.0f )
    , hasRequestQueueDepth( false )
    , requestQueueDepth( 0 )
    , hasRequestSplitCount( false )
    , requestSplitCount( 0 )
    , hasRequestSplitCountPerSec( false )
    , requestSplitCountPerSec( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStoragePerfStats::Clear( void )
{GUCEF_TRACE;

    hasBytesRead = false;
    bytesRead = 0;
    hasBytesReadPerSec = false;
    bytesReadPerSec = 0;
    hasBytesWrittenPerSec = false;
    bytesWrittenPerSec = 0;
    hasBytesWritten = false;
    bytesWritten = 0;
    hasReadTimeInMs = false;
    readTimeInMs = 0;
    hasWriteTimeInMs = false;
    writeTimeInMs = 0;
    hasIdleTimeInMs = false;
    idleTimeInMs = 0;
    hasAvgReadTimePerOperationInMs = false;
    avgReadTimePerOperationInMs = 0.0f;
    hasAvgWriteTimePerOperationInMs = false;
    avgWriteTimePerOperationInMs = 0.0f;
    hasRequestQueueDepth = false;
    requestQueueDepth = 0;
    hasRequestSplitCount = false;
    requestSplitCount = 0;
    hasRequestSplitCountPerSec = false;
    requestSplitCountPerSec = 0;
}

/*-------------------------------------------------------------------------*/

CStorageDeviceGeometry::CStorageDeviceGeometry( void )
    : hasCylinderCount( false )
    , cylinderCount( 0 )
    , hasTracksPerCylinder( false )
    , tracksPerCylinder( 0 )
    , hasSectorsPerTrack( false )
    , sectorsPerTrack( 0 )
    , hasBytesPerSector( false )
    , bytesPerSector( 0 )
    , hasIsRemovable( false )
    , isRemovable( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStorageDeviceGeometry::Clear( void )
{GUCEF_TRACE;

    hasCylinderCount = false;
    cylinderCount = 0;
    hasTracksPerCylinder = false;
    tracksPerCylinder = 0;
    hasSectorsPerTrack = false;
    sectorsPerTrack = 0;
    hasBytesPerSector = false;
    bytesPerSector = 0;
    hasIsRemovable = false;
    isRemovable = false;
}

/*-------------------------------------------------------------------------*/

CStorageDeviceInformation::CStorageDeviceInformation( void )
    : hasDeviceId( false )
    , deviceId()
    , hasDeviceIndex( false )
    , deviceIndex( 0 )
    , hasGeometry( false )
    , geometry()
    , hasPerfStats( false )
    , perfStats()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStorageDeviceInformation::Clear( void )
{GUCEF_TRACE;

    hasDeviceId = false;
    deviceId.Clear();
    hasDeviceIndex = false;
    deviceIndex = 0;
    hasGeometry = false;
    geometry.Clear();
    hasPerfStats = false;
    perfStats.Clear();
}

/*-------------------------------------------------------------------------*/

CStorageVolumeInfoOSData::CStorageVolumeInfoOSData( void )
    : m_impl( GUCEF_NEW CStorageVolumeInfoOSDataImpl() )
    , m_volumeId()
    , m_anyPathForVolume()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStorageVolumeInfoOSData::~CStorageVolumeInfoOSData()
{GUCEF_TRACE;

    GUCEF_DELETE m_impl;
    m_impl = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CStorageVolumeInfoOSDataImpl*
CStorageVolumeInfoOSData::GetOsData( void ) const
{GUCEF_TRACE;

    return m_impl;
}

/*-------------------------------------------------------------------------*/

void
CStorageVolumeInfoOSData::SetVolumeId( const CString& volumeId )
{GUCEF_TRACE;

    m_volumeId = volumeId;
}

/*-------------------------------------------------------------------------*/

void
CStorageVolumeInfoOSData::SetAnyPathForVolume( const CString& anyPathForVolume )
{GUCEF_TRACE;

    m_anyPathForVolume = anyPathForVolume;
}

/*-------------------------------------------------------------------------*/

const CString&
CStorageVolumeInfoOSData::GetVolumeId( void ) const
{GUCEF_TRACE;

    return m_volumeId;
}

/*-------------------------------------------------------------------------*/

const CString&
CStorageVolumeInfoOSData::GetAnyPathForVolume( void ) const
{GUCEF_TRACE;

    return m_anyPathForVolume;
}

/*-------------------------------------------------------------------------*/

CStorageDeviceInfoOSData::CStorageDeviceInfoOSData( const CString& deviceId )
    : m_impl( GUCEF_NEW CStorageDeviceInfoOSDataImpl() )
    , m_deviceId( deviceId )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStorageDeviceInfoOSData::~CStorageDeviceInfoOSData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStorageDeviceInfoOSDataImpl*
CStorageDeviceInfoOSData::GetOsData( void ) const
{GUCEF_TRACE;

    return m_impl;
}

/*-------------------------------------------------------------------------*/

const CString&
CStorageDeviceInfoOSData::GetDeviceId( void ) const
{GUCEF_TRACE;

    return m_deviceId;
}

/*-------------------------------------------------------------------------*/

bool
GetStorageDeviceInformationByDeviceId( CStorageDeviceInfoOSData& osData ,
                                       CStorageDeviceInformation& info  )
{GUCEF_TRACE;

    if GUCEF_PREDICT_FALSE( osData.GetDeviceId().IsNULLOrEmpty() )
        return false;

    bool totalSuccess = true;

    if ( !info.hasDeviceId || info.deviceId.IsNULLOrEmpty() )
    {
        info.deviceId = osData.GetDeviceId();
        if ( !info.deviceId.IsNULLOrEmpty() )
        {
            info.hasDeviceId = true;
        }
        else
        {
            GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "GetStorageDeviceInformationByDeviceId: No device id provided" );
            return false; // we cannot continue without a device id
        }
    }
    else
    {
        // We already have the device id
        if ( info.deviceId != osData.GetDeviceId() )
            return false; // we cannot mix device ids
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // On Windows the device index is simply the appended number in the device id
    if ( !info.hasDeviceIndex )
    {
        Int32 offset = info.deviceId.HasSubstr( "PHYSICALDRIVE" );
        if ( offset > 0 )
        {
            CString deviceIndexStr = info.deviceId.CutChars( offset + 13 );
            Int32 deviceIndex = StringToInt32( deviceIndexStr, -1 );
            if ( deviceIndex >= 0 )
            {
                info.hasDeviceIndex = true;
                info.deviceIndex = static_cast< UInt32 >( deviceIndex );
            }
        }
    }

    totalSuccess = Win32GetDiskGeometry( osData, info ) && totalSuccess;
    totalSuccess = Win32GetDiskPerfStats( osData, info ) && totalSuccess;

    #endif

    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

CStorageVolumeInformation::CStorageVolumeInformation( void )
    : hasVolumeId( false )
    , volumeId()
    , hasFreeBytesAvailableToCaller( false )
    , freeBytesAvailableToCaller( 0 )
    , hasTotalNumberOfBytes( false )
    , totalNumberOfBytes( 0 )
    , hasTotalNumberOfFreeBytes( false )
    , totalNumberOfFreeBytes( 0 )
    , hasIsReadOnly( false )
    , isReadOnly( false )
    , hasVolumeName( false )
    , volumeName()
    , hasPaths( false )
    , paths()
    , hasPartitionId2deviceIdMapping( false )
    , partitionId2deviceId()
    , hasPerfStats( false )
    , perfStats()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CStorageVolumeInformation::Clear( void )
{GUCEF_TRACE;

    hasVolumeId = false;
    volumeId.Clear();
    hasFreeBytesAvailableToCaller = false;
    freeBytesAvailableToCaller = 0;
    hasTotalNumberOfBytes = false;
    totalNumberOfBytes = 0;
    hasTotalNumberOfFreeBytes = false;
    totalNumberOfFreeBytes = 0;
    hasIsReadOnly = false;
    isReadOnly = false;
    hasVolumeName = false;
    volumeName.Clear();
    hasPaths = false;
    paths.clear();
    hasPartitionId2deviceIdMapping = false;
    partitionId2deviceId.clear();
    hasPerfStats = false;
    perfStats.Clear();
}

/*-------------------------------------------------------------------------*/

bool GUCEF_CORE_PRIVATE_CPP
GetFileSystemStorageVolumeInformationByDirPath_NoClear( CStorageVolumeInfoOSData& osData ,
                                                        CStorageVolumeInformation& info  )
{GUCEF_TRACE;

    if ( osData.GetAnyPathForVolume().IsNULLOrEmpty() )
        return false;
    const CORE::CString& path = osData.GetAnyPathForVolume();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    CString dirPath = RelativePath( path );
    if ( dirPath.Length() != dirPath.HasChar( '\\', false )+1 )
    {
        // A trailing backslash is required for the below Win32 API
        dirPath += '\\';
    }

    bool totalSuccess = true;
    std::wstring wActualPath = ToWString( dirPath );

    ULARGE_INTEGER freeBytesAvailableToCaller;
    ULARGE_INTEGER totalNumberOfBytes;
    ULARGE_INTEGER totalNumberOfFreeBytes;
    BOOL result = ::GetDiskFreeSpaceExW( wActualPath.c_str()         ,
                                         &freeBytesAvailableToCaller ,
                                         &totalNumberOfBytes         ,
                                         &totalNumberOfFreeBytes     );
    if ( TRUE == result )
    {
        info.freeBytesAvailableToCaller = freeBytesAvailableToCaller.QuadPart;
        info.hasFreeBytesAvailableToCaller = true;
        info.totalNumberOfBytes = totalNumberOfBytes.QuadPart;
        info.hasTotalNumberOfBytes = true;
        info.totalNumberOfFreeBytes = totalNumberOfFreeBytes.QuadPart;
        info.hasTotalNumberOfFreeBytes = true;
    }
    else
    {
        totalSuccess = false;
    }

    if ( !info.hasVolumeName || !info.hasIsReadOnly )
    {
        wchar_t volumeNameBuffer[MAX_PATH + 1] = {0};
        wchar_t fileSystemNameBuffer[MAX_PATH + 1] = {0};
        DWORD serialNumber = 0;
        DWORD maxComponentLen = 0;
        DWORD fileSystemFlags = 0;

        // The volume information is of a volume root: a directory deeper down must be resolved to the root of its volume first
        wchar_t volumeRootBuffer[MAX_PATH + 1] = {0};
        const wchar_t* volumeRoot = wActualPath.c_str();
        if ( TRUE == ::GetVolumePathNameW( wActualPath.c_str(), volumeRootBuffer, MAX_PATH ) )
            volumeRoot = volumeRootBuffer;

        result = ::GetVolumeInformationW( volumeRoot                       ,
                                          volumeNameBuffer                 ,
                                          MAX_PATH + 1                     ,
                                          &serialNumber                    ,
                                          &maxComponentLen                 ,
                                          &fileSystemFlags                 ,
                                          fileSystemNameBuffer             ,
                                          MAX_PATH + 1                     );

        if ( TRUE == result )
        {
            info.volumeName = ToString( volumeNameBuffer );
            info.hasVolumeName = true;
            info.isReadOnly = (fileSystemFlags & FILE_READ_ONLY_VOLUME) == FILE_READ_ONLY_VOLUME;
            info.hasIsReadOnly = true;
        }
        else
        {
            totalSuccess = false;
        }
    }

    if ( !info.hasVolumeId )
    {
        if ( !osData.GetVolumeId().IsNULLOrEmpty() )
        {
            info.volumeId = osData.GetVolumeId();
            info.hasVolumeId = true;
        }
        else
        {
            info.hasVolumeId = GetFileSystemStorageVolumeIdByDirPath( info.volumeId, path );
            osData.SetVolumeId( info.volumeId );
        }
    }

    if ( !info.hasPartitionId2deviceIdMapping && info.hasVolumeId )
    {
        info.hasPartitionId2deviceIdMapping = GetPhysicalDeviceIdsForVolumeId( info.volumeId, info.partitionId2deviceId );
    }

    info.hasPerfStats = Win32GetVolumePerfStats( osData, info );

    return totalSuccess;


    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    struct statvfs fsStats;
    if ( ::statvfs( path.C_String(), &fsStats ) != 0 )
    {
        // Error in getting file system statistics
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "GetFileSystemStorageVolumeInformationByDirPath: statvfs failed with error code: " + ToString( (UInt32) errno ) );
        return false;
    }

    info.freeBytesAvailableToCaller = fsStats.f_bavail * fsStats.f_bsize;
    info.hasFreeBytesAvailableToCaller = true;
    info.totalNumberOfBytes = fsStats.f_blocks * fsStats.f_bsize;
    info.hasTotalNumberOfBytes = true;
    info.totalNumberOfFreeBytes = fsStats.f_bfree * fsStats.f_bsize;
    info.hasTotalNumberOfFreeBytes = true;
    return true;

    #else

    // Unsupported O/S build
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "GetFileSystemStorageVolumeInformationByDirPath: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/
#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

CString GUCEF_CORE_PRIVATE_CPP
ExtractGuidSectionFromPath( const CString& path )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return CString();

    Int32 guidStartIndex = path.HasChar( '{', true );
    if ( guidStartIndex >= 0 )
    {
        Int32 guidEndIndex = path.HasChar( '}', (UInt32) guidStartIndex+1, true );
        if ( guidEndIndex >= 0 )
        {
            return path.SubstrFromRange( (UInt32) guidStartIndex, (UInt32) guidEndIndex+1 );
        }
    }

    return CString::Empty;
}

#endif

/*-------------------------------------------------------------------------*/

bool
GetVolumePathForVolumeId( const CString& volumeId ,
                          CString& volumePath     )
{GUCEF_TRACE;

    volumePath.Clear();
    if ( volumeId.IsNULLOrEmpty() )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // The volume id is a GUID for which the O/S has a device path concept/convention
    volumePath = ConvertGuidToDirPath( volumeId );
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    // The volume id is a GUID for which the O/S has a device path concept/convention
    volumePath = ConvertGuidToVolumePath( volumeId, true );
    return true;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
GetFileSystemStorageVolumeInformationByVolumeId_NoClear( CORE::CStorageVolumeInfoOSData& volumeInfoOSData ,
                                                         CStorageVolumeInformation& info                  )
{GUCEF_TRACE;

    if ( volumeInfoOSData.GetVolumeId().IsNULLOrEmpty() )
        return false;

    if ( info.hasVolumeId )
    {
        if ( info.volumeId != volumeInfoOSData.GetVolumeId() )
            return false; // We have a different volume id, for an uncleared info object this is a conflict
    }
    else
    {
        info.volumeId = volumeInfoOSData.GetVolumeId();
        info.hasVolumeId = true;
    }

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    if ( !info.hasPaths )
    {
        if ( GetAllFileSystemPathNamesForVolume( volumeInfoOSData.GetVolumeId(), info.paths ) )
        {
            // even if the list is empty we have a valid object because it can truly be a volume with no paths
            // regardless we did the work to gather the info
            info.hasPaths = true;
            if ( !info.paths.empty() )
                volumeInfoOSData.SetAnyPathForVolume( *info.paths.begin() );
        }
    }

    // Now that we have the paths we can use the path based version of the function
    return GetFileSystemStorageVolumeInformationByDirPath_NoClear( volumeInfoOSData, info );

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    if ( !info.hasPaths )
    {
        info.hasPaths = GetAllFileSystemPathNamesForVolume( info.volumeId, info.paths );
        if ( info.hasPaths && !info.paths.empty() )
            volumeInfoOSData.SetAnyPathForVolume( *info.paths.begin() );
    }

    // Now that we have the paths we can use the path based version of the function
    return GetFileSystemStorageVolumeInformationByDirPath_NoClear( volumeInfoOSData, info );

    #else

    // Unsupported O/S build
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "GetFileSystemStorageVolumeInformationByVolumeId: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
GetFileSystemTotalStorageVolumeInformation( CStorageVolumeInfoOSData& volumeInfoOSData ,
                                            CStorageVolumeInformation& info            )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // Query the PDH API to get the running totals
    // An alternative would be to sum it all ourselves but why do that if PDH can do it for us
    CWindowsComponentAccess* winComponentAccess = CWindowsComponentAccess::Instance();
    CPdhAccess* pdhApi = winComponentAccess->GetPdhAccess();
    if ( GUCEF_NULL != pdhApi && pdhApi->IsValid() )
    {
        bool hasNewStats = false;
        Int32 errorCode = pdhApi->GetTotalLogicalVolumePerfStats( volumeInfoOSData.GetOsData()->volumePerfStatAccess, info, hasNewStats );
        return 0 == errorCode;
    }
    return false;

    #else

    // Unsupported O/S build
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "GetFileSystemTotalStorageVolumeInformation: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool GUCEF_CORE_PRIVATE_CPP
GetFileSystemStorageVolumeInformation_NoClear( CStorageVolumeInfoOSData& volumeInfoOSData ,
                                               CStorageVolumeInformation& info            )
{GUCEF_TRACE;

    // Prefer the path version if we have a path to work with
    if ( !volumeInfoOSData.GetAnyPathForVolume().IsNULLOrEmpty() )
        return GetFileSystemStorageVolumeInformationByDirPath_NoClear( volumeInfoOSData, info );
    else
        return GetFileSystemStorageVolumeInformationByVolumeId_NoClear( volumeInfoOSData, info );
}

/*-------------------------------------------------------------------------*/

bool
GetFileSystemStorageVolumeInformation( CStorageVolumeInfoOSData& volumeInfoOSData ,
                                       CStorageVolumeInformation& info            )
{GUCEF_TRACE;

    return GetFileSystemStorageVolumeInformation_NoClear( volumeInfoOSData, info );
}

/*-------------------------------------------------------------------------*/

bool
GetFileSystemStorageVolumeInformationByVolumeId( CStorageVolumeInformation& info, const CString& volumeId )
{GUCEF_TRACE;

    info.Clear();
    CORE::CStorageVolumeInfoOSData volumeInfoOSData;
    volumeInfoOSData.SetVolumeId( volumeId );
    return GetFileSystemStorageVolumeInformation_NoClear( volumeInfoOSData, info );
}

/*-------------------------------------------------------------------------*/

bool
GetFileSystemStorageVolumeInformationByDirPath( CStorageVolumeInformation& info, const CString& path )
{GUCEF_TRACE;

    info.Clear();
    CStorageVolumeInfoOSData volumeInfoOSData;
    volumeInfoOSData.SetAnyPathForVolume( path );
    return GetFileSystemStorageVolumeInformation_NoClear( volumeInfoOSData, info );
}

/*-------------------------------------------------------------------------*/

bool
GetFileSystemStorageVolumeIdByDirPath( CString& volumeId, const CString& path )
{GUCEF_TRACE;

    volumeId.Clear();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    CString dirPath = RelativePath( path );
    if ( dirPath.Length() != dirPath.HasChar( '\\', false )+1 )
    {
        // A trailing backslash is required for the below Win32 API
        dirPath += '\\';
    }

    std::wstring wActualPath = ToWString( dirPath );
    if ( TRUE != ::PathIsRootW( wActualPath.c_str() ) )
    {
        // the win32 function below only works with roots
        if ( TRUE != ::PathStripToRootW( (wchar_t*) wActualPath.c_str() ) )
        {
            // failed to determine root
            return false;
        }
    }

    wchar_t volumeNameBuffer[ MAX_PATH+1 ];
    BOOL result = ::GetVolumeNameForVolumeMountPointW( wActualPath.c_str()     ,
                                                       volumeNameBuffer        ,
                                                       MAX_PATH                );
    if ( TRUE == result )
    {
        volumeId = volumeNameBuffer;
        return true;
    }
    return false;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    return false;

    #else

    // Unsupported O/S build
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "GetFileSystemStorageVolumeIdByDirPath: Platform has no supported implementation" );
    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
GetAllFileSystemStorageVolumes( CString::StringSet& volumeIds )
{GUCEF_TRACE;

    volumeIds.clear();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    WCHAR volNameBuffer[ MAX_PATH ];
    memset( volNameBuffer, 0, sizeof( volNameBuffer ) );

    HANDLE volumeFindHandle = ::FindFirstVolumeW( volNameBuffer, MAX_PATH );
    if ( INVALID_HANDLE_VALUE == volumeFindHandle )
    {
        DWORD errorCode = ::GetLastError();
        if ( ERROR_NO_MORE_FILES == errorCode )
            return true;

        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "GetAllFileSystemStorageVolumes: FindFirstVolumeW failed with error code: " + ToString( (UInt32) errorCode ) );
        return false;
    }

    bool findMoreVolumes = true;
    do
    {
        // These Windows API functions actually return the volume GUID path
        // not the volume ID by itself. As such we will strip the path part to get the volume ID
        CString volumePath = ToString( volNameBuffer );
        CString volumeGuid = ExtractGuidSectionFromPath( volumePath );

        volumeIds.insert( volumeGuid );

        if ( 0 == ::FindNextVolumeW( volumeFindHandle, volNameBuffer, MAX_PATH ) )
        {
            if ( ERROR_NO_MORE_FILES == ::GetLastError() )
                findMoreVolumes = false;
        }
    }
    while ( findMoreVolumes );
    ::FindVolumeClose( volumeFindHandle );

    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    // A storage volume is a mounted filesystem

    CFileSystemIterator fsIterator;
    if ( fsIterator.FindFirst( "/dev/disk/by-uuid/" ) )
    {
        do
        {
            CString fsId = fsIterator.GetResourceName();
            volumeIds.insert( fsId );
        }
        while ( fsIterator.FindNext() );

        return true;
    }
    else
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "GetAllFileSystemStorageVolumes: Failed to open directory: /dev/disk/by-uuid/ switching to fallback" );

        TLinuxProcMountsInfoVector mounts;
        if ( ParseLinuxProcMounts( mounts ) )
        {
            bool foundAnyViaMounts = false;
            for ( size_t i=0; i<mounts.size(); ++i )
            {
                CLinuxProcMountsInfo& mountInfo = mounts[ i ];

                // This functionality is intended to work with storage volumes the way a user interprets them
                // as such we only consider a subset, the actual 'disk' devices
                if ( mountInfo.device.StartsWith( "/dev/" ) )
                {
                    CString uuid;
                    if ( GetDeviceUUIDForDeviceName( mountInfo.device, uuid ) )
                    {
                        volumeIds.insert( uuid );
                        foundAnyViaMounts = true;
                    }
                }
            }
            return foundAnyViaMounts;
        }

        return false;
    }

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
GetAllFileSystemPathNamesForVolume( const CString& volumeId       ,
                                    CString::StringSet& pathNames )
{GUCEF_TRACE;

    pathNames.clear();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    std::wstring volumeIdWide = ToWString( ConvertGuidToDirPath( volumeId ) );

    // first get the size of the buffer we need
    DWORD listSizeInWChars = 0;
    BOOL success = ::GetVolumePathNamesForVolumeNameW( volumeIdWide.c_str() ,
                                                       GUCEF_NULL                 ,
                                                       0                    ,
                                                       &listSizeInWChars    );
    if ( success == TRUE )
    {
        // there is nothing to fetch
        // if there is data we would expect ERROR_MORE_DATA
        return true;
    }
    DWORD errorCode = ::GetLastError();
    if ( ERROR_MORE_DATA != errorCode )
    {
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "GetAllFileSystemPathNamesForVolume: GetVolumePathNamesForVolumeNameW failed with error code: " + ToString( (UInt32) errorCode ) );
        return false;
    }

    UInt32 requiredBufferBytes = listSizeInWChars * sizeof( wchar_t );
    CORE::CDynamicBuffer volumePathsBuffer( requiredBufferBytes, true );
    volumePathsBuffer.SetBytes( 0 );
    volumePathsBuffer.SetDataSize( requiredBufferBytes );

    // Get the volume paths
    success = ::GetVolumePathNamesForVolumeNameW( volumeIdWide.c_str()                     ,
                                                  volumePathsBuffer.AsTypePtr< wchar_t >() ,
                                                  volumePathsBuffer.GetBufferSize()        ,
                                                  &listSizeInWChars                        );
    if ( success == TRUE )
    {
        wchar_t separatorCodePoint = 0;
        volumePathsBuffer.ParseUniqueWStringElements( separatorCodePoint, pathNames, false );

        GUCEF_DEBUG_LOG( LOGLEVEL_BELOW_NORMAL, "GetAllFileSystemPathNamesForVolume: GetVolumePathNamesForVolumeNameW Found " + ToString( pathNames.size() ) + " paths for volume " + volumeId );
        return true;
    }
    else
    {
        DWORD errorCode = ::GetLastError();
        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "GetAllFileSystemPathNamesForVolume: GetVolumePathNamesForVolumeNameW failed with error code: " + ToString( (UInt32) errorCode ) );
        return false;
    }

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    if ( !volumeId.StartsWith( "fakeuuid:" ) )
    {
        CString fsPathByUuid = CombinePath( "/dev/disk/by-uuid/", volumeId );
        CString fsDevPath;
        if ( TryResolveLinuxSymlinkPath( fsPathByUuid, fsDevPath ) )
        {
            CString deviceId = LastSubDir( fsDevPath );

            TLinuxProcMountsInfoVector mounts;
            if ( ParseLinuxProcMounts( mounts ) )
            {
                TLinuxProcMountsInfoVector::iterator i = mounts.begin();
                while ( i != mounts.end() )
                {
                    const CLinuxProcMountsInfo& info = (*i);
                    CString mountDeviceId = LastSubDir( info.device );
                    if ( mountDeviceId == deviceId )
                    {
                        pathNames.insert( info.mountPoint );
                    }
                    ++i;
                }
                return true;
            }
        }
    }
    else
    {
        // since we have a fake uuid we need to go based on device name
        CString deviceName;
        bool hasVersionInfo = false;
        int majorVersion = 0;
        int minorVersion = 0;
        if ( ParseFakeUUID( volumeId, deviceName, hasVersionInfo, majorVersion, minorVersion ) )
        {
            TLinuxProcMountsInfoVector mounts;
            if ( ParseLinuxProcMounts( mounts ) )
            {
                bool itemsAdded = false;
                TLinuxProcMountsInfoVector::const_iterator i = mounts.begin();
                while ( i != mounts.end() )
                {
                    const CLinuxProcMountsInfo& info = (*i);
                    CString mountDeviceId = LastSubDir( info.device );
                    if ( mountDeviceId == deviceName )
                    {
                        pathNames.insert( info.mountPoint );
                        itemsAdded = true;
                    }
                    ++i;
                }
                return itemsAdded;
            }
        }
    }
    return false;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

bool
GetAllFileSystemMountPointsForVolume( const CString& volumeId         ,
                                      CString::StringSet& mountPoints )
{GUCEF_TRACE;

    mountPoints.clear();

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    std::wstring volumeIdWide = ToWString( ConvertGuidToDirPath( volumeId ) );

    const DWORD MOUNT_POINT_BUFFER_SIZE = 1024;
    WCHAR volMountBuffer[ MOUNT_POINT_BUFFER_SIZE ];
    memset( volMountBuffer, 0, sizeof( volMountBuffer ) );

    // Get the Volume mount points as the windows equivalent of symlink based mounts
    // Volume mount points are alternative locations in the file system where volumes are mounted,
    // providing a way to access volumes indirectly or integrate them into the directory structure of another volume.

    HANDLE mountFindHandle = ::FindFirstVolumeMountPointW( volumeIdWide.c_str(), volMountBuffer, MOUNT_POINT_BUFFER_SIZE );
    if ( INVALID_HANDLE_VALUE == mountFindHandle )
    {
        DWORD errorCode = ::GetLastError();
        if ( ERROR_NO_MORE_FILES == errorCode )
            return true;

        GUCEF_DEBUG_LOG( LOGLEVEL_NORMAL, "GetAllFileSystemMountPointsForVolume: FindFirstVolumeMountPointW failed with error code: " + ToString( (UInt32) errorCode ) );
        return false;
    }

    bool findMoreMounts = true;
    do
    {
        mountPoints.insert( ToString( volMountBuffer ) );

        if ( 0 == ::FindNextVolumeMountPointW( mountFindHandle, volMountBuffer, MAX_PATH ) )
        {
            if ( ERROR_NO_MORE_FILES == ::GetLastError() )
                findMoreMounts = false;
        }
    }
    while ( findMoreMounts );
    ::FindVolumeMountPointClose( mountFindHandle );

    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) )

    return false;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

// Structure used to store dir iteration data which is O/S dependent
class CFileSystemIterator::CFileSystemIteratorOsData
{
 	public:

 	bool isActive;            // Flag indicating if the iterator is active
    CString rootPath;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

	intptr_t find_handle;        // Unique handle identifying the file or set of files that resulted from a findfirst with the filter provided
	struct _wfinddata64_t find;  // struct that stores entry data

	CFileSystemIteratorOsData( void )
        : isActive( false )  // we start with an inactive iterator. A call to FindFirst will activate it potentially
        , find_handle( 0 )
	{GUCEF_TRACE;

        memset( &find, 0, sizeof find );
	}

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    DIR* dir;                   // Directory stream
    struct dirent* entry;       // Pointer needed for functions to iterating directory entries. Stores entry name which is used to get stat
    struct stat statinfo;       // Struct needed for determining info about an entry with stat().
    CString linkedPath;         // Stores the resolved symlink linked path if any
    struct stat linkedStatinfo; // Struct needed for determining info about an entry with stat().
    CString resourceGlobFilter; // For Linux we need to keep track of the glob pattern filter ourselves

	CFileSystemIteratorOsData( void )
        : isActive( false )
        , rootPath()
        , dir( GUCEF_NULL )
        , entry( GUCEF_NULL )
        , statinfo()
        , linkedPath()
        , linkedStatinfo()
        , resourceGlobFilter()
	{GUCEF_TRACE;

        memset( &statinfo, 0, sizeof statinfo );
        memset( &linkedStatinfo, 0, sizeof statinfo );
	}

    void
    ClearSymlinkInfo( void )
    {GUCEF_TRACE;

        linkedPath.Clear();
        memset( &linkedStatinfo, 0, sizeof statinfo );
    }

    bool
    ResolveSymlink( void )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != entry && S_ISLNK( statinfo.st_mode ) > 0 )
        {
            if ( linkedPath.IsNULLOrEmpty() )
            {
                if ( TryResolveLinuxSymlinkPath( GetEntryPath(), linkedPath ) )
                {
                    // Relative link targets are relative to the dir containing the link
                    if ( !linkedPath.IsNULLOrEmpty() && '/' != linkedPath[ 0 ] )
                        linkedPath = CombinePath( rootPath, linkedPath );

                    // Get info on the entry.
                    if ( stat( linkedPath.C_String(), &linkedStatinfo ) >= 0 )
                    {
                        return true;
                    }
                }

                ClearSymlinkInfo();
                return false;
            }

            // Use cached info
            // Expectation is that ClearSymlinkInfo was used for every new entry
            return true;
        }
        else
        {
            ClearSymlinkInfo();
        }
        return false;
    }

    CString
    GetEntryPath( void ) const
    {GUCEF_TRACE;

        if ( GUCEF_NULL == entry )
            return CString::Empty;
        return CombinePath( rootPath, entry->d_name );
    }

    void
    StatEntry( void )
    {GUCEF_TRACE;

        // Note that we use the full path here on purpose instead of changing the
        // process wide working dir which would break concurrent iterators on other threads
        if ( 0 != ::lstat( GetEntryPath().C_String(), &statinfo ) )
            memset( &statinfo, 0, sizeof statinfo );
    }

    #else

    // -> empty struct because we don't support other OS's atm
    #error Unsupported OS

    #endif
};

/*-------------------------------------------------------------------------*/

CFileSystemIterator::CFileSystemIterator( void )
    : m_osData( GUCEF_NEW CFileSystemIteratorOsData() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFileSystemIterator::~CFileSystemIterator()
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_osData )
    {
        FindClose();
        GUCEF_DELETE m_osData;
        m_osData = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
CFileSystemIterator::FindFirst( const CString& path )
{GUCEF_TRACE;

    if ( path.IsNULLOrEmpty() )
        return false;
    if ( GUCEF_NULL == m_osData || m_osData->isActive )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    /*
     *	In Win32 we use _findfirst ect. because even though the posix
     *	functions are supported on windows NT they are not supported on
     *	Win98 and WinME and these functions are. No support for Win95 or
     *	older though.
     */

    if ( -1 == path.HasChar( '*', false ) )
    {
       m_osData->rootPath = path;
        CString filterPath = CombinePath( path, "*.*" );
       std::wstring wFilterPath = ToWString( filterPath );
       m_osData->find_handle = _wfindfirst64( wFilterPath.c_str(), &m_osData->find );
    }
    else
    {
        m_osData->rootPath = StripFilename( path );
        std::wstring wPath = ToWString( path );
        m_osData->find_handle = _wfindfirst64( wPath.c_str(), &m_osData->find );
    }

    // Check if findfirst was successful
    if ( m_osData->find_handle == -1 )
    {
        // There was an error
        _findclose( m_osData->find_handle );
        m_osData->find_handle = 0;

        m_osData->rootPath.Clear();
        return false;
    }

    // The listing has . and .., which are no entries of the directory: a caller recursing into them leaves it
    while ( 0 == wcscmp( L".", m_osData->find.name ) || 0 == wcscmp( L"..", m_osData->find.name ) )
    {
        if ( 0 != _wfindnext64( m_osData->find_handle, &m_osData->find ) )
        {
            _findclose( m_osData->find_handle );
            m_osData->find_handle = 0;
            m_osData->rootPath.Clear();
            return false;
        }
    }

    /*
     *	Successfully obtained first entry
     */
    m_osData->isActive = true;
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    /*
     *	In Linux we use POSIX functions because these are independant of
     *	the Linux distribution. It may also provide use with support for
     *	other Unix based systems.
     */

    // On Linux we cannot just pass along the glob pattern filter if there is one
    // we need to keep track of and implement that piece ourselves
    // Do keep in mind that * is a valid char in a path so at minimum the * should come after the dir seperator
    Int32 globIndex = path.HasChar( '*', false );
    Int32 dirSepCharIndex = path.HasChar( GUCEF_DIRSEPCHAR, false );
    if ( -1 < globIndex && -1 < dirSepCharIndex && globIndex > dirSepCharIndex )
    {
        m_osData->resourceGlobFilter = path.SubstrToIndex( dirSepCharIndex+1, false );
        m_osData->rootPath = path.SubstrToIndex( dirSepCharIndex, true );
    }
    else
    {
        m_osData->resourceGlobFilter.Clear();
        m_osData->rootPath = path;
    }

    // Attempt to open the directory
    m_osData->dir = ::opendir( m_osData->rootPath.C_String() );
    if ( GUCEF_NULL == m_osData->dir )
    {
        // Could not open directory
	    m_osData->rootPath.Clear();
        m_osData->resourceGlobFilter.Clear();
        return false;
    }
    m_osData->ClearSymlinkInfo();

    // Read first entry
    m_osData->entry = ::readdir( m_osData->dir );
    if ( GUCEF_NULL != m_osData->entry )
    {
        // Normally the first 2 entries are always '.' and '..'
        // We dont want to complicate the caller's lives so skip them here
        // We also need to take glob patterns into account
        bool isSkipable = false;
        do
        {
            isSkipable = false;
            if ( ( 0 == strcmp( ".", m_osData->entry->d_name ) )  ||
                 ( 0 == strcmp( "..", m_osData->entry->d_name ) ) )
            {
                isSkipable = true;
                m_osData->entry = ::readdir( m_osData->dir );
            }
            else
            if ( !m_osData->resourceGlobFilter.IsNULLOrEmpty() )
            {
                CString entryName( m_osData->entry->d_name );
                if ( !entryName.WildcardEquals( m_osData->resourceGlobFilter, '*', true, false ) )
                {
                    // Skip because we have a pattern to match and the current entry is not a match
                    isSkipable = true;
                    m_osData->entry = ::readdir( m_osData->dir );
                }
            }
        }
        while ( isSkipable && ( GUCEF_NULL != m_osData->entry ) );

        if ( GUCEF_NULL != m_osData->entry )
        {
            // Get info on the entry.
            m_osData->StatEntry();

            m_osData->isActive = true;
            return true;
        }
    }

    // Nothing to iterate: the directory is released here, FindClose() only acts on an active iteration
    ::closedir( m_osData->dir );
    m_osData->dir = GUCEF_NULL;
    m_osData->isActive = false;
    return false;

    #else

    // Unsupported O/S build
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "FileSystemIterator:FindFirst: Platform has no supported implementation" );
    return false;

    #endif

}

/*-------------------------------------------------------------------------*/

bool
CFileSystemIterator::FindNext( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_osData || !m_osData->isActive )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // . and .. are skipped wherever they are in the listing
    do
    {
        if ( 0 != _wfindnext64( m_osData->find_handle, &m_osData->find ) )
            return false;
    }
    while ( 0 == wcscmp( L".", m_osData->find.name ) || 0 == wcscmp( L"..", m_osData->find.name ) );
    return true;

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    // Read next entry
    m_osData->ClearSymlinkInfo();
    m_osData->entry = readdir( m_osData->dir );
    if ( GUCEF_NULL != m_osData->entry )
    {
        // . and .. are skipped wherever they are: the order of a listing is the file system's, often a hash order.
        // A caller recursing into them would leave the directory. We also need to take glob patterns into account
        bool isSkipable = false;
        do
        {
            isSkipable = false;
            if ( ( 0 == strcmp( ".", m_osData->entry->d_name ) )  ||
                 ( 0 == strcmp( "..", m_osData->entry->d_name ) ) )
            {
                isSkipable = true;
                m_osData->entry = ::readdir( m_osData->dir );
            }
            else
            if ( !m_osData->resourceGlobFilter.IsNULLOrEmpty() )
            {
                CString entryName( m_osData->entry->d_name );
                // The entry name is matched against the pattern, as in FindFirst(): a name is no pattern
                if ( !entryName.WildcardEquals( m_osData->resourceGlobFilter, '*', true, false ) )
                {
                    // Skip because we have a pattern to match and the current entry is not a match
                    isSkipable = true;
                    m_osData->entry = ::readdir( m_osData->dir );
                }
            }
        }
        while ( isSkipable && ( GUCEF_NULL != m_osData->entry ) );

        if ( GUCEF_NULL != m_osData->entry  )
        {
            // Get info on the entry.
            m_osData->StatEntry();
            return true;
        }
    }

    // The end of the listing: the directory is released here, FindClose() only acts on an active iteration
    ::closedir( m_osData->dir );
    m_osData->dir = GUCEF_NULL;
    m_osData->isActive = false;
    return false;

    #else

    // Unsupported O/S build
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "FileSystemIterator:FindNext: Platform has no supported implementation" );
    #endif

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CFileSystemIterator::FindClose( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_osData || !m_osData->isActive )
        return false;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    ::_findclose( m_osData->find_handle );
    m_osData->find_handle = 0; // find_handle is an integer type (intptr_t), not a pointer

    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    m_osData->ClearSymlinkInfo();
    m_osData->resourceGlobFilter.Clear();
    if ( GUCEF_NULL != m_osData->dir )
    {
        ::closedir( m_osData->dir );
        m_osData->dir = GUCEF_NULL;
    }

    #else

    // Unsupported O/S build
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "FileSystemIterator:FindClose: Platform has no supported implementation" );
    #endif

    m_osData->isActive = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFileSystemIterator::IsADirectory( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_osData && m_osData->isActive )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        return ( m_osData->find.attrib & _A_SUBDIR );

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        if ( S_ISDIR( m_osData->statinfo.st_mode ) > 0 )
            return true;

        // for symlinks check if the link refers to a file or dir
        if ( S_ISLNK( m_osData->statinfo.st_mode ) > 0 )
        {
            if ( m_osData->ResolveSymlink() )
            {
                if ( S_ISDIR( m_osData->linkedStatinfo.st_mode ) > 0 )
                    return true;
            }
        }

        return false;

        #else

        // Unsupported O/S build
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "FileSystemIterator:IsADirectory: Platform has no supported implementation" );
        #endif
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CFileSystemIterator::IsAFile( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_osData && m_osData->isActive )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        return !( m_osData->find.attrib & _A_SUBDIR );

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        if ( S_ISREG( m_osData->statinfo.st_mode ) > 0 )
            return true;

        // for symlinks check if the link refers to a file or dir
        if ( S_ISLNK( m_osData->statinfo.st_mode ) > 0 )
        {
            if ( m_osData->ResolveSymlink() )
            {
                if ( S_ISREG( m_osData->linkedStatinfo.st_mode ) > 0 )
                    return true;
            }
        }

        return false;

        #else

        // Unsupported O/S build
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "FileSystemIterator:IsAFile: Platform has no supported implementation" );
        #endif
    }

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CFileSystemIterator::IsSymlink( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_osData && m_osData->isActive )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        // A symbolic link or a junction is a reparse point
        std::wstring wEntryPath = ToWString( CombinePath( m_osData->rootPath, GetResourceName() ) );
        DWORD attributes = ::GetFileAttributesW( wEntryPath.c_str() );
        return INVALID_FILE_ATTRIBUTES != attributes && 0 != ( attributes & FILE_ATTRIBUTE_REPARSE_POINT );

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        // for symlinks check if the link refers to a file or dir
        if ( S_ISLNK( m_osData->statinfo.st_mode ) > 0 )
            return true;
        return false;

        #else

        // Unsupported O/S build
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "FileSystemIterator:IsSymlink: Platform has no supported implementation" );
        #endif
    }

    return false;
}

/*-------------------------------------------------------------------------*/

CString
CFileSystemIterator::GetResourceName( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_osData && m_osData->isActive )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        return m_osData->find.name;

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        // Even though we want to return the name of the symlink we will resolve the link
        // just so we know if its a dir or file which helps us to use the correct string function
        // while similar it matters for how trailing slashes are handled
        if ( S_ISLNK( m_osData->statinfo.st_mode ) > 0 )
        {
            if ( m_osData->ResolveSymlink() )
            {
                if ( S_ISREG( m_osData->linkedStatinfo.st_mode ) > 0 )
                {
                    return ExtractFilename( m_osData->entry->d_name );
                }
                else
                {
                    return LastSubDir( m_osData->entry->d_name );
                }
            }
        }

        if ( S_ISREG( m_osData->statinfo.st_mode ) > 0 )
        {
            return ExtractFilename( m_osData->entry->d_name );
        }
        else
        {
            return LastSubDir( m_osData->entry->d_name );
        }

        #else

        // Unsupported O/S build
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "FileSystemIterator:GetResourceName: Platform has no supported implementation" );
        #endif
    }
    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

CString
CFileSystemIterator::GetSymlinkedResourceName( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_osData && m_osData->isActive )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        // @TODO
        return CString::Empty;

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        // We want to return the name of resource beyond the symlink
        if ( S_ISLNK( m_osData->statinfo.st_mode ) > 0 )
        {
            if ( m_osData->ResolveSymlink() )
            {
                if ( S_ISREG( m_osData->linkedStatinfo.st_mode ) > 0 )
                {
                    return ExtractFilename( m_osData->linkedPath );
                }
                else
                {
                    return LastSubDir( m_osData->linkedPath );
                }
            }
        }
        return CString::Empty;

        #else

        // Unsupported O/S build
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "FileSystemIterator:GetResourceName: Platform has no supported implementation" );
        #endif
    }
    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

CString
CFileSystemIterator::GetResourcePath( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_osData && m_osData->isActive )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        return CombinePath( m_osData->rootPath, GetResourceName() );

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        return m_osData->GetEntryPath();

        #else

        // Unsupported O/S build
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "FileSystemIterator:GetResourcePath: Platform has no supported implementation" );
        #endif
    }
    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

CString
CFileSystemIterator::GetSymlinkedResourcePath( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_osData && m_osData->isActive )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        // @TODO
        return CString::Empty;

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        if ( S_ISLNK( m_osData->statinfo.st_mode ) > 0 )
        {
            if ( m_osData->ResolveSymlink() )
            {
                return m_osData->linkedPath;
            }
        }
        return CString::Empty;

        #else

        // Unsupported O/S build
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "FileSystemIterator:GetResourcePath: Platform has no supported implementation" );
        #endif
    }
    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CFileSystemIterator::TryReadMetaData( CResourceMetaData& metaData )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_osData && m_osData->isActive )
    {
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

        metaData.resourceSizeInBytes = m_osData->find.size;
        metaData.hasResourceSizeInBytes = true;
        metaData.creationDateTime = CDateTime( m_osData->find.time_create, true );
        metaData.hasCreationDateTime = true;
        metaData.modifiedDateTime = CDateTime( m_osData->find.time_write, true );
        metaData.hasModifiedDateTime = true;
        metaData.lastAccessedDateTime = CDateTime( m_osData->find.time_access, true );
        metaData.hasLastAccessedDateTime = true;

        m_osData->find.attrib & FILE_ATTRIBUTE_READONLY ? metaData.isReadOnly = true : metaData.isReadOnly = false;
        metaData.hasIsReadOnly = true;
        m_osData->find.attrib & FILE_ATTRIBUTE_HIDDEN ? metaData.isHidden = true : metaData.isHidden = false;
        metaData.hasIsHidden = true;
        m_osData->find.attrib & FILE_ATTRIBUTE_SYSTEM || m_osData->find.attrib & FILE_ATTRIBUTE_DEVICE ? metaData.isSystemResource = true : metaData.isSystemResource = false;
        metaData.hasIsSystemResource = true;
        m_osData->find.attrib & FILE_ATTRIBUTE_ARCHIVE ? metaData.isArchive = true : metaData.isArchive = false;
        metaData.hasIsArchive = true;
        m_osData->find.attrib & FILE_ATTRIBUTE_COMPRESSED ? metaData.isCompressed = true : metaData.isCompressed = false;
        metaData.hasIsCompressed = true;
        m_osData->find.attrib & FILE_ATTRIBUTE_ENCRYPTED ? metaData.isEncrypted = true : metaData.isEncrypted = false;
        metaData.hasIsEncrypted = true;
        m_osData->find.attrib & FILE_ATTRIBUTE_TEMPORARY ? metaData.isTemporary = true : metaData.isTemporary = false;
        metaData.hasIsTemporary = true;
        m_osData->find.attrib & FILE_ATTRIBUTE_OFFLINE ? metaData.isOffline = true : metaData.isOffline = false;
        metaData.hasIsOffline = true;

        metaData.name = GetResourceName();
        metaData.hasName = true;

        return true;

        #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

        metaData.creationDateTime = CDateTime( m_osData->statinfo.st_ctime, true );
        metaData.hasCreationDateTime = true;
        metaData.modifiedDateTime = CDateTime( GUCEF_STAT_MTIME( m_osData->statinfo ), true );
        metaData.hasModifiedDateTime = true;
        metaData.lastAccessedDateTime = CDateTime( GUCEF_STAT_ATIME( m_osData->statinfo ), true );
        metaData.hasLastAccessedDateTime = true;
        metaData.resourceSizeInBytes = (UInt64) m_osData->statinfo.st_size;
        metaData.hasResourceSizeInBytes = true;

        metaData.name = GetResourceName();
        metaData.hasName = true;

        return true;

        #else

        /*
         *	Unsupported O/S build
         */
        GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "FileSystemIterator:TryReadMetaData: Platform has no supported implementation" );
        #endif
    }

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CFileSystemIterator::TryReadSymlinkedMetaData( CResourceMetaData& metaData )
{GUCEF_TRACE;

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    if ( S_ISLNK( m_osData->statinfo.st_mode ) > 0 )
    {
        if ( m_osData->ResolveSymlink() )
        {
            metaData.creationDateTime = CDateTime( m_osData->linkedStatinfo.st_ctime, true );
            metaData.hasCreationDateTime = true;
            metaData.modifiedDateTime = CDateTime( GUCEF_STAT_MTIME( m_osData->linkedStatinfo ), true );
            metaData.hasModifiedDateTime = true;
            metaData.lastAccessedDateTime = CDateTime( GUCEF_STAT_ATIME( m_osData->linkedStatinfo ), true );
            metaData.hasLastAccessedDateTime = true;
            metaData.resourceSizeInBytes = (UInt64) m_osData->linkedStatinfo.st_size;
            metaData.hasResourceSizeInBytes = true;

            return true;
        }
    }

    return false;

    #else

    /*
     *	Unsupported O/S build
     */
    GUCEF_WARNING_LOG( LOGLEVEL_NORMAL, "FileSystemIterator:TryReadSymlinkMetaData: Platform has no supported implementation" );
    return false;
    #endif
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
