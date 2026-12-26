/*
 *  gucefLOADER: GUCEF module which loads up the GUCEF platform
 *  Copyright (C) 2002 - 2011.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>
#include <stdio.h>
#include <set>
#include <map>
#include <vector>

#ifndef GUCEF_CORE_ESTRUCTS_H
#include "EStructs.h"
#define GUCEF_CORE_ESTRUCTS_H
#endif /* GUCEF_CORE_ESTRUCTS_H ? */

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "gucefLOADER.h"

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )

#include <android/log.h>

void
android_syslog(int level, const char *format, ...)
{
    va_list arglist;
    va_start( arglist, format );
    __android_log_vprint( level, "GalaxyUnlimitedPlatform", format, arglist );
    va_end( arglist );
    return;
}


#define FLOGI( format, ... ) ( (void) android_syslog( ANDROID_LOG_INFO, format, __VA_ARGS__) )
#define FLOGW( format, ... ) ( (void) android_syslog( ANDROID_LOG_WARN, format, __VA_ARGS__) )
#define FLOGF( format, ... ) ( (void) android_syslog( ANDROID_LOG_FATAL, format, __VA_ARGS__) )
#define FLOGE( format, ... ) ( (void) android_syslog( ANDROID_LOG_ERROR, format, __VA_ARGS__) )
#define FLOGD( format, ... ) ( (void) android_syslog( ANDROID_LOG_DEBUG, format, __VA_ARGS__) )

#define LOGI(...) ((void)__android_log_print(ANDROID_LOG_INFO, "GalaxyUnlimitedPlatform", __VA_ARGS__))
#define LOGW(...) ((void)__android_log_print(ANDROID_LOG_WARN, "GalaxyUnlimitedPlatform", __VA_ARGS__))
#define LOGF(...) ((void)__android_log_print(ANDROID_LOG_FATAL, "GalaxyUnlimitedPlatform", __VA_ARGS__))
#define LOGE(...) ((void)__android_log_print(ANDROID_LOG_ERROR, "GalaxyUnlimitedPlatform", __VA_ARGS__))
#define LOGD(...) ((void)__android_log_print(ANDROID_LOG_DEBUG, "GalaxyUnlimitedPlatform", __VA_ARGS__))

#else

#define FLOGI( format, ... )
#define FLOGW( format, ... )
#define FLOGF( format, ... )
#define FLOGE( format, ... )
#define FLOGD( format, ... )

#define LOGI(...)
#define LOGW(...)
#define LOGF(...)
#define LOGE(...)
#define LOGD(...)

#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
namespace GUCEF {
namespace LOADER {
#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CORE::CString::StringSet        TStringSet;
typedef CORE::CString::StringVector     TStringVector;

/*-------------------------------------------------------------------------*/

struct SModuleInfo
{
    void* handle;
    CORE::TVersion version;
    CORE::CString name;
    CORE::CString path;
};
typedef struct SModuleInfo TModuleInfo;

typedef GUCEF::vector< TModuleInfo > TModuleInfoVector;

struct SModuleGroup
{
    TModuleInfoVector modules;
    CORE::CString name;
};
typedef struct SModuleGroup TModuleGroup;
typedef GUCEF::vector< TModuleGroup > TModuleGroupVector;

/*-------------------------------------------------------------------------*/

/*
 *  The following are type definitions for the CORE module C interface functions
 */
typedef int ( GUCEF_CALLSPEC_PREFIX *TGUCEFCORECINTERFACE_GucefMain ) ( int argc, char** argv, int runAppBool ) GUCEF_CALLSPEC_SUFFIX;
typedef int ( GUCEF_CALLSPEC_PREFIX *TGUCEFCORECINTERFACE_GucefLoadConfig ) ( const char* configPath, const char* dataCodec ) GUCEF_CALLSPEC_SUFFIX;
typedef int ( GUCEF_CALLSPEC_PREFIX *TGUCEFCORECINTERFACE_GucefLoadPlugin ) ( const char* pluginPath, const char* pluginType, const char* groupName, int argc, char** argv ) GUCEF_CALLSPEC_SUFFIX;
typedef void ( GUCEF_CALLSPEC_PREFIX *TGUCEFCORECINTERFACE_GucefAddPluginDir ) ( const char* pluginDir ) GUCEF_CALLSPEC_SUFFIX;
typedef void ( GUCEF_CALLSPEC_PREFIX *TGUCEFCORECINTERFACE_GucefSetDefaultPluginLoaderLogicType ) ( const char* pluginLoaderLogicTypeName ) GUCEF_CALLSPEC_SUFFIX;
typedef void ( GUCEF_CALLSPEC_PREFIX *TGUCEFCORECINTERFACE_GucefLog ) ( int logType, int logLevel, const char* msg ) GUCEF_CALLSPEC_SUFFIX;

struct SGucefCoreCInterface
{
    TGUCEFCORECINTERFACE_GucefMain gucefMain;
    TGUCEFCORECINTERFACE_GucefLoadConfig gucefLoadConfig;
    TGUCEFCORECINTERFACE_GucefLoadPlugin gucefLoadPlugin;
    TGUCEFCORECINTERFACE_GucefAddPluginDir gucefAddPluginDir;
    TGUCEFCORECINTERFACE_GucefSetDefaultPluginLoaderLogicType gucefSetDefaultPluginLoaderLogicType;
    TGUCEFCORECINTERFACE_GucefLog gucefLog;
};
typedef struct SGucefCoreCInterface TGucefCoreCInterface;

/*-------------------------------------------------------------------------*/

struct SGucefMainLoaderConfig
{
    TStringVector params;
    int runAppBool;
    bool invokeAppMain;
};
typedef struct SGucefMainLoaderConfig TGucefMainLoaderConfig;

/*-------------------------------------------------------------------------*/

/*
 *  The following is a struct containing info parsed from a loader
 *  config file. It is meant to drive the actions of the app load functions
 */
struct SLoaderAppData
{
    TModuleGroupVector modulesToLoad;
    TGucefMainLoaderConfig gucefMainConfig;
    TModuleInfo appModule;
    CORE::CString appConfigFile;
    CORE::CString appConfigFileCodec;
};
typedef struct SLoaderAppData TLoaderAppData;

/*-------------------------------------------------------------------------*/

struct SAppLaunchInfo
{
    CORE::CString appName;
    CORE::CString rootDir;
    CORE::CString resRootDir;
    CORE::CString libRootDir;
    TStringVector platformArgs;
    TStringVector appArgs;
    Int32 majorVersion;
    Int32 minorVersion;
    Int32 patchVersion;
    Int32 releaseVersion;
    TLoaderAppData* loaderAppData;
    CORE::CString appDir;
};
typedef struct SAppLaunchInfo TAppLaunchInfo;

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static TAppLaunchInfo* g_currentAppLaunchInfo = 0;
static TAppLaunchInfo* g_nextAppLaunchInfo = 0;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

//GUCEF_LOADER_PRIVATE_CPP void
//FindAnyParamKey( char** argv    ,
//                 int argc       ,
//                 int startIndex ,
//                 int* keyIndex  )
//{
//    int i=startIndex;
//
//    *keyIndex = -1;
//    for ( i; i<argc; ++i )
//    {
//        if ( argv[ i ][ 0 ] == '-' )
//        {
//            *keyIndex = i;
//            return;
//        }
//    }
//}
//
///*-------------------------------------------------------------------------*/
//
//GUCEF_LOADER_PRIVATE_CPP void
//FindParamKey( char** argv        ,
//              int argc           ,
//              int startIndex     ,
//              const char* keyStr ,
//              int* keyIndex      )
//{
//    int curKeyIndex = -1;
//    do
//    {
//        FindAnyParamKey( argv         ,
//                         argc         ,
//                         startIndex   ,
//                         &curKeyIndex );
//
//        if ( curKeyIndex > -1 )
//        {
//            if ( 0 == strcmp( argv[ curKeyIndex ], keyStr ) )
//            {
//                *keyIndex = curKeyIndex;
//                return;
//            }
//        }
//        startIndex = curKeyIndex+1;
//    }
//    while ( curKeyIndex  > -1 );
//}
//
///*-------------------------------------------------------------------------*/
//
//GUCEF_LOADER_PRIVATE_CPP void
//FindParam( const char* paramKey ,
//           int* paramStartIndex ,
//           int* paramEndIndex   ,
//           char** argv          ,
//           int argc             )
//{
//    int keyIndex = -1;
//
//    // Init return values
//    *paramStartIndex = -1;
//    *paramEndIndex = -1;
//
//    // First try to locate the requested key
//    FindParamKey( argv, argc, 0, paramKey, &keyIndex );
//    if ( keyIndex > -1 )
//    {
//        // Found it, now find the end delimeter which is either another key
//        // or the end of the string list
//        *paramStartIndex = keyIndex;
//        keyIndex = -1;
//
//        FindAnyParamKey( argv       ,
//                         argc       ,
//                         keyIndex+1 ,
//                         &keyIndex  );
//
//        if ( keyIndex > -1 )
//        {
//            // end delimiter is another key
//            *paramEndIndex = keyIndex;
//        }
//        else
//        {
//            // end delimiter is the end of the string set
//            *paramEndIndex = argc-1;
//        }
//    }
//}
//
///*-------------------------------------------------------------------------*/
//
//GUCEF_LOADER_PRIVATE_CPP CORE::CString
//GetModuleRootPath( char** argv ,
//                   int argc    )
//{
//    CORE::CString moduleRoot;
//    int paramStartIndex = -1;
//    int paramEndIndex = -1;
//
//    FindParam( "-moduleRoot"    ,
//               &paramStartIndex ,
//               &paramEndIndex   ,
//               argv             ,
//               argc             );
//
//    if ( ( paramStartIndex > -1 && paramEndIndex > -1 ) &&
//         ( paramStartIndex != paramEndIndex )            )
//    {
//        if ( paramStartIndex+1 < argc-1 )
//        {
//            moduleRoot = CORE::RelativePath( argv[ paramStartIndex+1 ] );
//        }
//    }
//
//    if ( moduleRoot.IsNULLOrEmpty() )
//    {
//        moduleRoot = CORE::RelativePath( "$MODULEDIR$" );
//    }
//
//    return moduleRoot;
//}
//
///*-------------------------------------------------------------------------*/
//
//GUCEF_LOADER_PRIVATE_C void
//ParseListOfExtraModulestoLoad( char** argv        ,
//                               int argc           ,
//                               char*** moduleList ,
//                               int* moduleCount   )
//{
//    int paramStartIndex = -1;
//    int paramEndIndex = -1;
//
//    FindParam( "-gucefModules",
//               &paramStartIndex ,
//               &paramEndIndex   ,
//               argv             ,
//               argc             );
//
//    if ( ( paramStartIndex > -1 && paramEndIndex > -1 ) &&
//         ( paramStartIndex != paramEndIndex > -1 )       )
//    {
//        if ( paramStartIndex+1 < argc-1 )
//        {
//            *moduleList = argv+paramStartIndex+1;
//            *moduleCount = (paramEndIndex-paramStartIndex)+1;
//            return;
//        }
//    }
//
//    *moduleList = NULL;
//    *moduleCount = 0;
//}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP void
CopyArgMatrixToVector( TStringVector& destVector ,
                       const Int32 argc          ,
                       char** argv               )
{
    for ( Int32 i=0; i<argc; ++i )
    {
        destVector.push_back( argv[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP bool
GetHighestVersionAvailableFromDir( const CORE::CString& rootDir ,
                                   CORE::Int16& patchVersion    ,
                                   CORE::Int16& releaseVersion  )
{
    typedef std::map< CORE::Int16, CORE::Int16 > TVersionMap;

    TVersionMap versionMap;
    struct CORE::SDI_Data* itData = CORE::DI_First_Dir_Entry( rootDir.C_String() );
    if ( GUCEF_NULL != itData )
    {
        do
        {
            // We only care about dirs
            if ( 0 == CORE::DI_Is_It_A_File( itData ) )
            {
                // Filter out . and .. dirs
                if ( 0 != strcmp( ".", CORE::DI_Name( itData ) ) &&
                     0 != strcmp( "..", CORE::DI_Name( itData ) ) )
                {
                    CORE::CString dirName = CORE::DI_Name( itData );
                    if ( -1 < dirName.HasChar( '.' ) )
                    {
                        CORE::Int16 dirPatchVersion = CORE::StringToInt16( dirName.SubstrToChar( '.', 0, true, false ) );
                        CORE::Int16 dirReleaseVersion = CORE::StringToInt16( dirName.SubstrToChar( '.', false ) );

                        TVersionMap::iterator i = versionMap.find( dirPatchVersion );
                        if ( i != versionMap.end() )
                        {
                            CORE::Int16& higestFoundReleaseVersion = (*i).second;
                            if ( dirReleaseVersion > higestFoundReleaseVersion )
                            {
                                higestFoundReleaseVersion = dirReleaseVersion;
                            }
                        }
                        else
                        {
                            versionMap[ dirPatchVersion ] = dirReleaseVersion;
                        }
                    }
                }
            }
        }
        while ( 0 != CORE::DI_Next_Dir_Entry( itData ) );

        CORE::DI_Cleanup( itData );
    }

    if ( patchVersion > -1 )
    {
        // We need to match a specific patch version so we only look at the release version
        TVersionMap::iterator n = versionMap.find( patchVersion );
        if ( n != versionMap.end() )
        {
            releaseVersion = (*n).second;
            return true;
        }

        // Unable to find anything for this patch version
        releaseVersion = -1;
        return false;
    }

    // if we get here then just get the highest patch/release combo
    if ( !versionMap.empty() )
    {
        TVersionMap::reverse_iterator n = versionMap.rbegin();
        patchVersion = (*n).first;
        releaseVersion = (*n).second;
        return true;
    }
    patchVersion = -1;
    releaseVersion = -1;
    return false;
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP bool
IsModuleVersionAlreadyLoadedIfNotUnloadExisting( const CORE::CString& moduleGroupName ,
                                                 const CORE::CString& moduleName      ,
                                                 const CORE::TVersion& moduleVersion  ,
                                                 TModuleGroup* previousLoadData       )
{
    if ( GUCEF_NULL == previousLoadData ) return false;

    try
    {
        if ( previousLoadData->name == moduleGroupName )
        {
            TModuleInfoVector::iterator i = previousLoadData->modules.begin();
            while ( i != previousLoadData->modules.end() )
            {
                TModuleInfo& moduleInfo = (*i);
                if ( moduleInfo.name == moduleName )
                {
                    // We found a module which is loaded which belongs to the same group
                    // it also has the same name. Lets check the version
                    if ( ( moduleInfo.version.major == moduleVersion.major )   &&
                         ( moduleInfo.version.minor == moduleVersion.minor )   &&
                         ( moduleInfo.version.patch == moduleVersion.patch )   &&
                         ( moduleInfo.version.release == moduleVersion.release ) )
                    {
                        return true;
                    }
                    else
                    {
                        // This module is already loaded but with a different version
                        // We should unload this module
                        CORE::UnloadModuleDynamicly( moduleInfo.handle );
                        moduleInfo.handle = GUCEF_NULL;
                        previousLoadData->modules.erase( i );
                        return false;
                    }
                }
                ++i;
            }
        }
        return false;
    }
    catch ( ... )
    {
        return false;
    }
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP void
UnloadModules( TModuleGroup& moduleGroup )
{
    try
    {
        TModuleInfoVector& moduleInfoVector = moduleGroup.modules;
        TModuleInfoVector::iterator n = moduleInfoVector.begin();
        while ( n != moduleInfoVector.end() )
        {
            TModuleInfo& moduleInfo = (*n);
            CORE::UnloadModuleDynamicly( moduleInfo.handle );
            moduleInfo.handle = GUCEF_NULL;

            ++n;
        }
    }
    catch ( ... )
    {
        // Don't allow exceptions to escape outside the loader
    }
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP void
UnloadModules( TLoaderAppData& loaderAppData )
{
    try
    {
        TModuleGroupVector::iterator i = loaderAppData.modulesToLoad.begin();
        while ( i != loaderAppData.modulesToLoad.end() )
        {
            TModuleGroup& moduleGroup = (*i);
            UnloadModules( moduleGroup );
            ++i;
        }

        CORE::UnloadModuleDynamicly( loaderAppData.appModule.handle );
        loaderAppData.appModule.handle = GUCEF_NULL;
    }
    catch ( ... )
    {
        // Don't allow exceptions to escape outside the loader
    }
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP UInt32
GetTheSystemPathForModule( CORE::CString& outputPath   ,
                           const char* moduleFilename  ,
                           const char* rootDir         ,
                           const char* moduleGroupName ,
                           Int32 majorVersion          ,
                           Int32 minorVersion          ,
                           Int32 patchVersion          ,
                           Int32 releaseVersion        )
{
    CORE::CString filePath = rootDir;
    CORE::AppendToPath( filePath, "libs" );

    if ( 0 == moduleGroupName )
    {
        CORE::AppendToPath( filePath, "_nogroup_" );
    }
    else
    {
        CORE::AppendToPath( filePath, moduleGroupName );
    }

    // adjust path for desired version
    // This gives us: <LoadRoot>/libs/<GroupName>/<MajorVersion>.<MinorVersion>
    CORE::AppendToPath( filePath, CORE::Int32ToString( majorVersion ) + '.' + CORE::Int32ToString( minorVersion ) );

    // Add the module name to our root path
    // This gives us: <LoadRoot>/libs/<GroupName>/<MajorVersion>.<MinorVersion>/<ModuleName>
    CORE::AppendToPath( filePath, moduleFilename );

    if ( patchVersion < 0 || releaseVersion < 0 )
    {
        // We will have to search for the latest version available
        // A patch version that is given is kept: only its newest release is looked for
        Int16 locatedPatchVersion = (Int16) patchVersion;
        Int16 locatedReleaseVersion = -1;
        if ( !GetHighestVersionAvailableFromDir( filePath              ,
                                                 locatedPatchVersion   ,
                                                 locatedReleaseVersion ) )
        {
            // Unable to find any versions in this dir for this module
            // Check if the major and minor versions are also <0 because if so we
            // can use our alternate search location which is the same dir as this module
            if ( patchVersion < 0    &&
                 releaseVersion < 0  &&
                 majorVersion < 0    &&
                 minorVersion < 0     )
            {
                CORE::Module_Path( outputPath.Reserve( 2048 ), 2048 );
                outputPath.DetermineLength();

                // Now we need to add the actual filename of the module to the path
                CORE::AppendToPath( outputPath, moduleFilename );
                return 0;
            }

            // No such module
            return 1;
        }

        patchVersion = locatedPatchVersion;
        releaseVersion = locatedReleaseVersion;
    }

    // Simply append with the specific version requested or if no specific version was
    // requested then the highest version located.
    // This gives us: <LoadRoot>/libs/<GroupName>/<MajorVersion>.<MinorVersion>/<ModuleName>/<PatchVersion>.<ReleaseVersion>
    CORE::AppendToPath( filePath, CORE::Int32ToString( patchVersion ) + '.' + CORE::Int32ToString( releaseVersion ) );

    // Now we need to add the actual filename of the module to the path
    CORE::AppendToPath( filePath, moduleFilename );

    outputPath = filePath;
    return 0;
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP bool
LoadASingleModule( const CORE::CString& rootDir   ,
                   const CORE::CString& groupName ,
                   TModuleInfo& moduleInfo        )
{
    CORE::CString filePath;
    if ( 0 == GetTheSystemPathForModule( filePath                   ,
                                         moduleInfo.name.C_String() ,
                                         rootDir.C_String()         ,
                                         groupName.C_String()       ,
                                         moduleInfo.version.major   ,
                                         moduleInfo.version.minor   ,
                                         moduleInfo.version.patch   ,
                                         moduleInfo.version.release ) )
    {
        // Now that we constructed the full load path for this module we will try and load it
        moduleInfo.handle = CORE::LoadModuleDynamicly( filePath.C_String() );
        if ( GUCEF_NULL != moduleInfo.handle )
        {
            // Successfully determined the module path and subsequently loaded the module
            moduleInfo.path = filePath.CutChars( moduleInfo.name.Length(), false );
            return true;
        }

        // Unable to load the module
        // Check if we can use our fallback, all versions would have to be set to <0
        if ( moduleInfo.version.major < 0 && moduleInfo.version.minor < 0 && moduleInfo.version.patch < 0 && moduleInfo.version.release < 0 )
        {
            // Try the fallback location which is the same location this module is stored
            filePath = CORE::RelativePath( "$MODULEDIR$/" + moduleInfo.name );
            moduleInfo.handle = CORE::LoadModuleDynamicly( filePath.C_String() );
            if ( GUCEF_NULL == moduleInfo.handle )
            {
                // One last chance,.. check for debug style module naming
                filePath += "_d";
                moduleInfo.handle = CORE::LoadModuleDynamicly( filePath.C_String() );
                if ( GUCEF_NULL != moduleInfo.handle )
                {
                    moduleInfo.path = filePath.CutChars( moduleInfo.name.Length()+3, false );
                    return true;
                }
                return false;
            }

            moduleInfo.path = filePath.CutChars( moduleInfo.name.Length()+1, false );
            return true;
        }
        return false;
    }

    // Unable to determine module path
    return false;
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP bool
LoadModules( const char* rootDir       ,
             TModuleGroup& moduleGroup )
{
    try
    {
        // check if all desired modules are present
        for ( int i=0; i<(int)moduleGroup.modules.size(); ++i )
        {
            TModuleInfo& moduleInfo = moduleGroup.modules[ i ];

            if ( !LoadASingleModule( rootDir          ,
                                     moduleGroup.name ,
                                     moduleInfo       ) )
            {
                UnloadModules( moduleGroup );
                return false;
            }
        }

        // Return a pointer to the loaded modules which the user
        // should give back to us later
        return true;
    }
    catch ( ... )
    {
        // Don't allow exceptions to escape outside the loader
        UnloadModules( moduleGroup );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP TModuleInfo*
GetModule( TModuleGroup& moduleGroup ,
           const char* moduleName    )
{
    try
    {
        TModuleInfoVector& moduleInfoVector = moduleGroup.modules;
        TModuleInfoVector::iterator n = moduleInfoVector.begin();
        while ( n != moduleInfoVector.end() )
        {
            if ( moduleName == (*n).name )
            {
                return &(*n);
            }
            ++n;
        }
    }
    catch ( ... )
    {
        // Don't allow exceptions to escape outside the loader
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP void*
GetModulePtr( TModuleGroup& moduleGroup ,
              const char* moduleName    )
{
    TModuleInfo* moduleInfo( GetModule( moduleGroup, moduleName ) );
    if ( GUCEF_NULL != moduleInfo )
    {
        return moduleInfo->handle;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP bool
LinkGucefCoreCInterface( TModuleGroup& moduleGroup        ,
                         TGucefCoreCInterface& cInterface )
{
    // grab pointer to gucefCORE module
    void* coreModulePtr = GetModulePtr( moduleGroup, "gucefCORE" );
    if ( GUCEF_NULL == coreModulePtr )
    {
        return false;
    }

    // Get pointers to the CORE functions we need
    // We use the C interface to be independent of class changes
    cInterface.gucefLoadConfig = (TGUCEFCORECINTERFACE_GucefLoadConfig)
             CORE::GetFunctionAddress( coreModulePtr                ,
                                       "GUCEF_CORE_GucefLoadConfig" ,
                                       sizeof(const char*)*2        ).funcPtr;
    cInterface.gucefMain = (TGUCEFCORECINTERFACE_GucefMain)
             CORE::GetFunctionAddress( coreModulePtr          ,
                                       "GUCEF_CORE_GucefMain" ,
                                       sizeof(int)    +
                                       sizeof(char**) +
                                       sizeof(int)            ).funcPtr;
    cInterface.gucefLoadPlugin = (TGUCEFCORECINTERFACE_GucefLoadPlugin)
             CORE::GetFunctionAddress( coreModulePtr                ,
                                       "GUCEF_CORE_GucefLoadPlugin" ,
                                       3*sizeof(const char*) +
                                       sizeof(int)         +
                                       sizeof(const char**)         ).funcPtr;
    cInterface.gucefAddPluginDir = (TGUCEFCORECINTERFACE_GucefAddPluginDir)
             CORE::GetFunctionAddress( coreModulePtr                  ,
                                       "GUCEF_CORE_GucefAddPluginDir" ,
                                       sizeof(const char*)  +
                                       sizeof(const char**)           ).funcPtr;
    cInterface.gucefSetDefaultPluginLoaderLogicType = (TGUCEFCORECINTERFACE_GucefSetDefaultPluginLoaderLogicType)
             CORE::GetFunctionAddress( coreModulePtr                                     ,
                                       "GUCEF_CORE_GucefSetDefaultPluginLoaderLogicType" ,
                                       sizeof(const char*)                               ).funcPtr;
    cInterface.gucefLog = (TGUCEFCORECINTERFACE_GucefLog)
             CORE::GetFunctionAddress( coreModulePtr         ,
                                       "GUCEF_CORE_GucefLog" ,
                                       sizeof(int)*2 +
                                       sizeof(const char*)   ).funcPtr;


    if ( GUCEF_NULL != cInterface.gucefLoadConfig                      &&
         GUCEF_NULL != cInterface.gucefLoadPlugin                      &&
         GUCEF_NULL != cInterface.gucefMain                            &&
         GUCEF_NULL != cInterface.gucefAddPluginDir                    &&
         GUCEF_NULL != cInterface.gucefSetDefaultPluginLoaderLogicType &&
         GUCEF_NULL != cInterface.gucefLog                              )
    {
        return true;
    }

    memset( &cInterface, 0, sizeof( cInterface ) );
    return false;
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP CORE::CString
GetPathToAppDir( const char* appName        ,
                 const char* rootDir        ,
                 CORE::TVersion& appVersion )
{
    CORE::CString pathToAppDir = rootDir;
    CORE::AppendToPath( pathToAppDir, "apps" );
    CORE::AppendToPath( pathToAppDir, appName );
    bool usingAutoMajorMinor = false;

    if ( appVersion.major < 0 || appVersion.minor < 0 )
    {
        usingAutoMajorMinor = true;
        if ( !GetHighestVersionAvailableFromDir( pathToAppDir     ,
                                                 appVersion.major ,
                                                 appVersion.minor ) )
        {
            if ( appVersion.patch < 0 || appVersion.release < 0 )
            {
                // All versions are <0 thus we can use our fallback location: the root dir
                return rootDir;
            }

            return CORE::CString();
        }
    }

    pathToAppDir += GUCEF_DIRSEPCHAR                        +
                    CORE::Int16ToString( appVersion.major ) +
                    '.'                                     +
                    CORE::Int16ToString( appVersion.minor ) ;

    if ( usingAutoMajorMinor || ( appVersion.patch < 0 || appVersion.release < 0 ) )
    {
        if ( !GetHighestVersionAvailableFromDir( pathToAppDir       ,
                                                 appVersion.patch   ,
                                                 appVersion.release ) )
        {
            return CORE::CString();
        }
    }

    pathToAppDir += GUCEF_DIRSEPCHAR                          +
                    CORE::Int16ToString( appVersion.patch )   +
                    '.'                                       +
                    CORE::Int16ToString( appVersion.release ) ;

    return pathToAppDir;
}

/*-------------------------------------------------------------------------*/

UInt32
GetSystemPathForAppModule( char* pathOutputBuffer  ,
                           UInt32 outputBufferSize ,
                           const char* appName     ,
                           const char* rootDir     ,
                           Int32 majorVersion      ,
                           Int32 minorVersion      ,
                           Int32 patchVersion      ,
                           Int32 releaseVersion    )
{
    CORE::TVersion appVersion = { (Int16)majorVersion, (Int16)minorVersion, (Int16)patchVersion, (Int16)releaseVersion };
    CORE::CString appPath = GetPathToAppDir( appName    ,
                                             rootDir    ,
                                             appVersion );

    if ( appPath.Length() > 0 )
    {
        // Check to see if we can fit the resulting path in the output buffer
        if ( ( appPath.ByteSize() > 0 ? appPath.ByteSize() - 1 : 0 )+1 <= outputBufferSize )
        {
            memcpy( pathOutputBuffer, appPath.C_String(), ( appPath.ByteSize() > 0 ? appPath.ByteSize() - 1 : 0 )+1 );
            return 0;
        }

        // Cannot fit this path into the output buffer
        return 2;
    }

    // Unable to determine app path
    return 1;
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP bool
ParseVersion( const CORE::CString& versionString ,
              CORE::Int16& versionMajor          ,
              CORE::Int16& versionMinor          ,
              CORE::Int16& versionPatch          ,
              CORE::Int16& versionRelease        )
{
    TStringVector versionSegments = versionString.ParseElements( '.', false );
    if ( versionSegments.size() >= 2 )
    {
        versionMajor = CORE::StringToUInt16( versionSegments[ 0 ] );
        versionMinor = CORE::StringToUInt16( versionSegments[ 1 ] );
    }
    else
    {
        // Corrupt version string
        return false;
    }

    // Check for a more granular version definition (optional)
    if ( versionSegments.size() >= 4 )
    {
        versionPatch = CORE::StringToInt16( versionSegments[ 2 ] );
        versionRelease = CORE::StringToInt16( versionSegments[ 3 ] );
    }

    return true;
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP void
ParseModulesToLoad( const CORE::CString& commandText ,
                    TLoaderAppData& appConfig        )
{
    TStringVector cmdParams = commandText.ParseElements( ' ', false );
    TModuleGroup moduleGroup;

    // The first param is the name of the module group
    TStringVector::iterator i = cmdParams.begin();
    if ( i != cmdParams.end() )
    {
        moduleGroup.name = (*i);
        ++i;
    }
    else
    {
        // Invalid command, this is a mandatory param
        return;
    }

    // The second param is the version of the module group in the
    // format <majorVersion>.<minorVersion>
    CORE::Int16 groupVersionMajor = -1;
    CORE::Int16 groupVersionMinor = -1;
    CORE::Int16 groupVersionPatch = -1;
    CORE::Int16 groupVersionRelease = -1;
    if ( i != cmdParams.end() )
    {
        if ( !ParseVersion( (*i)                ,
                            groupVersionMajor   ,
                            groupVersionMinor   ,
                            groupVersionPatch   ,
                            groupVersionRelease ) )
        {
            // Invalid version param
            return;
        }
        ++i;
    }
    else
    {
        // Invalid command, this is a mandatory param
        return;
    }

    while ( i != cmdParams.end() )
    {
        // the remaining segments are all module names and optionally also
        // a specific version for that module
        CORE::CString& moduleString = (*i);

        // Check if the module string has a version attached to it
        if ( ')' == moduleString[ moduleString.Length()-1 ] )
        {
            // Seperate the version string from the module name
            CORE::CString versionString = moduleString.SubstrToChar( '(', moduleString.Length()-2, false );
            CORE::CString moduleName = moduleString.CutChars( versionString.Length()+2, false );

            // Further parse the versions string
            CORE::Int16 moduleVersionPatch = -1;
            CORE::Int16 moduleVersionRelease = -1;
            CORE::Int16 dummy = -1;
            if ( !ParseVersion( versionString        ,
                                moduleVersionPatch   ,
                                moduleVersionRelease ,
                                dummy                ,
                                dummy                ) )
            {
                // Invalid version param
                return;
            }

            // Define the module
            TModuleInfo moduleInfo;
            moduleInfo.handle = GUCEF_NULL;
            moduleInfo.name = moduleName;
            moduleInfo.version.major = (CORE::UInt16) groupVersionMajor;
            moduleInfo.version.minor = (CORE::UInt16) groupVersionMinor;
            moduleInfo.version.patch = moduleVersionPatch > -1 ? moduleVersionPatch : (CORE::UInt16) groupVersionPatch;
            moduleInfo.version.release = moduleVersionRelease > -1 ? moduleVersionRelease : (CORE::UInt16) groupVersionRelease;
            moduleGroup.modules.push_back( moduleInfo );
        }
        else
        {
            // No version suffix. The module string is the module name
            TModuleInfo moduleInfo;
            moduleInfo.handle = GUCEF_NULL;
            moduleInfo.name = moduleString;
            moduleInfo.version.major = (CORE::UInt16) groupVersionMajor;
            moduleInfo.version.minor = (CORE::UInt16) groupVersionMinor;
            moduleInfo.version.patch = (CORE::UInt16) groupVersionPatch;
            moduleInfo.version.release = (CORE::UInt16) groupVersionRelease;
            moduleGroup.modules.push_back( moduleInfo );
        }
        ++i;
    }

    appConfig.modulesToLoad.push_back( moduleGroup );
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP void
ParseGucefMainCommand( const CORE::CString& commandText ,
                       TLoaderAppData& appConfig        )
{
    // The first item is a boolean telling us whether to run the app's main loop
    // Most apps will use 'true' for this although some may wish to execute via the
    // load of the app module itself
    TStringVector cmdParams = commandText.ParseElements( ' ', false );
    TStringVector::iterator i = cmdParams.begin();
    if ( i != cmdParams.end() )
    {
        appConfig.gucefMainConfig.runAppBool = CORE::StringToBool( (*i) ) ? 1 : 0;
        appConfig.gucefMainConfig.invokeAppMain = true;
        ++i;
    }
    else
    {
        // Invalid command, we need the first param always
        appConfig.gucefMainConfig.runAppBool = false;
        appConfig.gucefMainConfig.invokeAppMain = false;
        appConfig.gucefMainConfig.params.clear();
        return;
    }

    // The next params (if any) are the params that will be passed to the app main
    while ( i != cmdParams.end() )
    {
        appConfig.gucefMainConfig.params.push_back( *i );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP void
ParseAppConfigCommand( const CORE::CString& commandText ,
                       TLoaderAppData& appConfig        )
{
    CORE::CString segment = commandText.SubstrToChar( ' ', false );
    if ( segment.Length() != commandText.Length() )
    {
        appConfig.appConfigFileCodec = segment;
        appConfig.appConfigFile = commandText.CutChars( appConfig.appConfigFileCodec.Length()+1, false );
    }
    else
    {
        appConfig.appConfigFileCodec.Clear();
        appConfig.appConfigFile = segment;
    }
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP bool
LoadLoaderAppConfig( const CORE::CString& appDir ,
                     TLoaderAppData& appConfig   )
{
    CORE::CString appLoaderConfigPath = appDir;
    CORE::AppendToPath( appLoaderConfigPath, "LoaderConfig.txt" );

    // Load the file as a string into memory
    CORE::CString configFile;
    if ( CORE::LoadTextFileAsString( appLoaderConfigPath, configFile, true, "\n" ) )
    {
        // Seperate the different lines for easy processing
        TStringVector lines = configFile.ParseElements( '\n', false );
        configFile.Clear();

        TStringVector::iterator i = lines.begin();
        while ( i != lines.end() )
        {
            const CORE::CString& lineText = (*i);
            CORE::CString instructionTag = lineText.SubstrToChar( ' ', true );

            if ( instructionTag == "APPMODULE" )
            {
                appConfig.appModule.version.major = -1;
                appConfig.appModule.version.minor = -1;
                appConfig.appModule.version.patch = -1;
                appConfig.appModule.version.release = -1;
                appConfig.appModule.handle = GUCEF_NULL;
                appConfig.appModule.name = lineText.CutChars( 10, true );
            }
            else
            if ( instructionTag == "LOADMODULES" )
            {
                ParseModulesToLoad( lineText.CutChars( 12, true ) ,
                                    appConfig                     );
            }
            else
            if ( instructionTag == "APPCONFIG" )
            {
                ParseAppConfigCommand( lineText.CutChars( 10, true ) ,
                                       appConfig                     );
            }
            else
            if ( instructionTag == "GUCEFMAIN" )
            {
                ParseGucefMainCommand( lineText.CutChars( 10, true ) ,
                                       appConfig                     );
            }
            ++i;
        }
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP TModuleGroup*
GetModuleGroup( TLoaderAppData* appLoaderData  ,
                const CORE::CString& groupName )
{
    if ( GUCEF_NULL == appLoaderData ) return GUCEF_NULL;

    TModuleGroupVector::iterator i = appLoaderData->modulesToLoad.begin();
    while ( i != appLoaderData->modulesToLoad.end() )
    {
        if ( (*i).name == groupName )
        {
            return &(*i);
        }
        ++i;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP bool
LoadMultipleModuleGroups( const char* rootDir              ,
                          TLoaderAppData& appLoaderData    ,
                          TLoaderAppData* previousLoadData )
{
    // Load the groups in the order they are specified in the list
    TModuleGroupVector::iterator i = appLoaderData.modulesToLoad.begin();
    while ( i != appLoaderData.modulesToLoad.end() )
    {
        TModuleGroup& moduleGroup = (*i);
        TModuleGroup* previousLoadGroup = GetModuleGroup( previousLoadData, moduleGroup.name );

        if ( !LoadModules( rootDir, moduleGroup ) )
        {
            // Failure during the load of one of the prereq module groups
            return false;
        }
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP bool
LoadApplicationModule( TLoaderAppData& loaderAppData    ,
                       const CORE::CString& appDir      ,
                       TGucefCoreCInterface& cInterface ,
                       int appArgc                      ,
                       char** appArgv                   )
{
    try
    {
        CORE::CString appModulePath = appDir;
        CORE::AppendToPath( appModulePath, loaderAppData.appModule.name );
        loaderAppData.appModule.handle = GUCEF_NULL;

        // Note that APP modules are always generic style plugins
        return 0 != cInterface.gucefLoadPlugin( appModulePath.C_String() ,
                                                "GucefGenericPlugin"     ,
                                                "APP"                    ,
                                                appArgc                  ,
                                                appArgv                  );
    }
    catch ( ... )
    {
        return false;
    }
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP void
InitLoaderAppData( TLoaderAppData& data )
{
    data.appModule.handle = GUCEF_NULL;
    data.appModule.version.major = -1;
    data.appModule.version.minor = -1;
    data.appModule.version.patch = -1;
    data.appModule.version.release = -1;
    data.appModule.name.Clear();
    data.modulesToLoad.clear();
    data.gucefMainConfig.invokeAppMain = false;
    data.gucefMainConfig.runAppBool = false;
    data.gucefMainConfig.params.clear();
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP bool
ProcessFirstTimeInitialization( const CORE::CString& resRootDir ,
                                const CORE::CString& rootDir    )
{
    CORE::CString firstRunFilePath = CORE::CombinePath( resRootDir, "firstrun.txt" );
    if ( CORE::FileExists( firstRunFilePath ) )
    {
        CORE::CString firstRunFile;
        if ( CORE::LoadTextFileAsString( firstRunFilePath, firstRunFile, true, "\n" ) )
        {
            LOGD( "loaded text file" );

            // Seperate the different lines for easy processing
            TStringVector lines = firstRunFile.ParseElements( '\n', false );
            firstRunFile.Clear();

            TStringVector::iterator i = lines.begin();
            while ( i != lines.end() )
            {
                const CORE::CString& lineText = (*i);
                CORE::CString instructionTag = lineText.SubstrToChar( ' ', true );

                if ( instructionTag == "MOVEFILE" )
                {
                    CORE::CString remainder = lineText.CutChars( 9, true );
                    CORE::CString srcPath = rootDir;
                    CORE::CString srcPathSeg = remainder.SubstrToChar( ' ', true );
                    CORE::AppendToPath( srcPath, srcPathSeg );
                    CORE::CString destPath = rootDir;
                    CORE::AppendToPath( destPath, remainder.CutChars( srcPathSeg.Length()+1, true ) );

                    // make sure the target location is not obstructed, delete if needed
                    if ( CORE::FileExists( destPath ) )
                    {
                        if ( !CORE::DeleteFile( destPath ) )
                        {
                            return false;
                        }
                    }

                    if ( !CORE::MoveFile( srcPath, destPath, true ) )
                    {
                        // Failed to execute command
                        return false;
                    }
                }
                else
                if ( instructionTag == "COPYFILE" )
                {
                    CORE::CString remainder = lineText.CutChars( 9, true );
                    CORE::CString srcPath = rootDir;
                    CORE::CString srcPathSeg = remainder.SubstrToChar( ' ', true );
                    CORE::AppendToPath( srcPath, srcPathSeg );
                    CORE::CString destPath = rootDir;
                    CORE::AppendToPath( destPath, remainder.CutChars( srcPathSeg.Length()+1, true ) );

                    // make sure the target location is not obstructed, delete if needed
                    if ( CORE::FileExists( destPath ) )
                    {
                        if ( !CORE::DeleteFile( destPath ) )
                        {
                            return false;
                        }
                    }

                    if ( 0 == CORE::Copy_File( destPath.C_String(), srcPath.C_String() ) )
                    {
                        // Failed to execute command
                        return false;
                    }
                }
                ++i;
            }

            // Now that we have successfully carried out all the actions we can rename the file
            // This keeps the file for later review but it wont trigger another initialization
            CORE::CString afterFirstRunFilePath = CORE::CombinePath( resRootDir, "firstrun.completed.txt" );
            CORE::DeleteFile( afterFirstRunFilePath );
            if ( !CORE::MoveFile( firstRunFilePath, afterFirstRunFilePath, true ) )
            {
                return false;
            }
            return true;

        }

        // Failed to load the first run file even though it exists
        return false;
    }

    // Nothing to do, success
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
GetSystemPathForModule( char* pathOutputBuffer      ,
                        UInt32 outputBufferSize     ,
                        const char* moduleFilename  ,
                        const char* rootDir         ,
                        const char* moduleGroupName ,
                        Int32 majorVersion          ,
                        Int32 minorVersion          ,
                        Int32 patchVersion          ,
                        Int32 releaseVersion        )
{
    CORE::CString pathStr;
    Int32 resultValue = GetTheSystemPathForModule( pathStr         ,
                                                   moduleFilename  ,
                                                   rootDir         ,
                                                   moduleGroupName ,
                                                   majorVersion    ,
                                                   minorVersion    ,
                                                   patchVersion    ,
                                                   releaseVersion  );

    // Check to see if we were able to determine the path
    if ( 0 == resultValue )
    {
        // Check to see if we can fit the resulting path in the output buffer
        if ( ( pathStr.ByteSize() > 0 ? pathStr.ByteSize() - 1 : 0 )+1 <= outputBufferSize )
        {
            memcpy( pathOutputBuffer, pathStr.C_String(), ( pathStr.ByteSize() > 0 ? pathStr.ByteSize() - 1 : 0 )+1 );
            return 0;
        }

        // Cannot fit this path into the output buffer
        return 2;
    }
    return resultValue;
}

/*-------------------------------------------------------------------------*/

GUCEF_LOADER_PRIVATE_CPP bool
LoadAppConfig( TLoaderAppData& loaderAppData    ,
               TGucefCoreCInterface& cInterface ,
               const CORE::CString& rootDir     ,
               const CORE::CString& resRootDir  )
{
    if ( loaderAppData.appConfigFile.IsNULLOrEmpty() ) return true;

    // The file is looked for as it is named, in the root dir, in the resource dir and beside the app module
    CORE::CString configFile = loaderAppData.appConfigFile;
    TStringVector candidates;
    candidates.push_back( configFile );
    candidates.push_back( CORE::CombinePath( rootDir, configFile ) );
    candidates.push_back( CORE::CombinePath( resRootDir, configFile ) );
    candidates.push_back( CORE::CombinePath( loaderAppData.appModule.path, configFile ) );

    TStringVector::iterator i = candidates.begin();
    while ( i != candidates.end() )
    {
        if ( 0 != cInterface.gucefLoadConfig( (*i).C_String()                              ,
                                              loaderAppData.appConfigFileCodec.C_String() ) )
        {
            loaderAppData.appConfigFile = (*i);
            return true;
        }
        ++i;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/**
 *  Runs the app that was named with SetNextGucefPlatformAppToLoadAndRun() while the app that ended was running.
 *  Returns the result of the last app of the chain, or the given result when no app was named.
 */
GUCEF_LOADER_PRIVATE_CPP Int32
RunNextApp( Int32 resultOfEndedApp )
{
    if ( GUCEF_NULL == g_nextAppLaunchInfo ) return resultOfEndedApp;

    // The app that starts can name a next app of its own
    TAppLaunchInfo* next = g_nextAppLaunchInfo;
    g_nextAppLaunchInfo = GUCEF_NULL;

    GUCEF::vector< char* > platformArgv;
    for ( size_t i=0; i<next->platformArgs.size(); ++i )
        platformArgv.push_back( next->platformArgs[ i ].C_String() );
    GUCEF::vector< char* > appArgv;
    for ( size_t i=0; i<next->appArgs.size(); ++i )
        appArgv.push_back( next->appArgs[ i ].C_String() );

    Int32 result = LoadAndRunGucefPlatformAppEx( next->appName.C_String()                                               ,
                                                 next->rootDir.IsNULLOrEmpty() ? GUCEF_NULL : next->rootDir.C_String()       ,
                                                 next->resRootDir.IsNULLOrEmpty() ? GUCEF_NULL : next->resRootDir.C_String() ,
                                                 next->libRootDir.IsNULLOrEmpty() ? GUCEF_NULL : next->libRootDir.C_String() ,
                                                 (Int32) platformArgv.size()                                            ,
                                                 platformArgv.empty() ? GUCEF_NULL : &platformArgv[ 0 ]                 ,
                                                 (Int32) appArgv.size()                                                 ,
                                                 appArgv.empty() ? GUCEF_NULL : &appArgv[ 0 ]                           ,
                                                 next->majorVersion                                                     ,
                                                 next->minorVersion                                                     ,
                                                 next->patchVersion                                                     ,
                                                 next->releaseVersion                                                   );
    GUCEF_DELETE next;
    return result;
}

/*-------------------------------------------------------------------------*/

Int32
LoadAndRunGucefPlatformAppEx( const char* appName    ,
                              const char* rootDir    ,
                              const char* resRootDir ,
                              const char* libRootDir ,
                              Int32 platformArgc     ,
                              char** platformArgv    ,
                              int appArgc            ,
                              char** appArgv         ,
                              Int32 majorVersion     ,
                              Int32 minorVersion     ,
                              Int32 patchVersion     ,
                              Int32 releaseVersion   )
{
    // Apps load from: <LoadRoot>/apps/<AppName>/<MajorVersion>.<MinorVersion>/<PatchVersion>.<ReleaseVersion>
    // For the app we will check the config file and based on that we will load correct platform.
    // Platform loads from: <LoadRoot>/libs/<Groupname>/<MajorVersion>.<MinorVersion>/<ModuleName>/<PatchVersion>.<ReleaseVersion>

    // We only support a single launch at a time
    if ( g_currentAppLaunchInfo != GUCEF_NULL ) return -1;

    CORE::CString rootDirStr;
    if ( GUCEF_NULL == rootDir )
    {
        // If no rootdir is specified then we use the module dir as a fallback
        // This is especially useful for debugging from the build dir
        rootDirStr = CORE::RelativePath( "$MODULEDIR$" );
        rootDir = rootDirStr.C_String();
    }
    else 
    {
        rootDirStr = CORE::RelativePath( rootDir );
        rootDir = rootDirStr.C_String();
    }

    // If the resources root dir is NULL then we will use the generic root dir as the root for resources as well
    if ( GUCEF_NULL == resRootDir )
    {
        resRootDir = rootDirStr.C_String();
    }

    // If the library root dir is NULL then we will use the resource root dir as the root for libraries as well
    if ( GUCEF_NULL == libRootDir )
    {
        libRootDir = resRootDir;
    }

    g_currentAppLaunchInfo = GUCEF_NEW TAppLaunchInfo();
    g_currentAppLaunchInfo->appName = appName;
    g_currentAppLaunchInfo->rootDir = rootDir;
    g_currentAppLaunchInfo->resRootDir = resRootDir;
    g_currentAppLaunchInfo->libRootDir = libRootDir;
    g_currentAppLaunchInfo->libRootDir = libRootDir;
    CopyArgMatrixToVector( g_currentAppLaunchInfo->platformArgs, platformArgc, platformArgv );
    CopyArgMatrixToVector( g_currentAppLaunchInfo->appArgs, appArgc, appArgv );
    g_currentAppLaunchInfo->majorVersion = majorVersion;
    g_currentAppLaunchInfo->minorVersion = minorVersion;
    g_currentAppLaunchInfo->patchVersion = patchVersion;
    g_currentAppLaunchInfo->releaseVersion = releaseVersion;

    // Process first time initialization (if needed)
    if ( !ProcessFirstTimeInitialization( resRootDir ,
                                          rootDir    ) )
    {
        // Abort: failed to run first time init
        GUCEF_DELETE g_currentAppLaunchInfo;
        g_currentAppLaunchInfo = GUCEF_NULL;
        return -2;
    }

    // First get the path to the app dir because we need the loader config for this app
    CORE::TVersion appVersion;
    appVersion.major = (CORE::Int16) majorVersion;
    appVersion.minor = (CORE::Int16) minorVersion;
    appVersion.patch = (CORE::Int16) patchVersion;
    appVersion.release = (CORE::Int16) releaseVersion;
    CORE::CString appDir = GetPathToAppDir( appName    ,
                                            libRootDir ,
                                            appVersion );
    // Sanity check on the path
    if ( appDir.IsNULLOrEmpty() )
    {
        GUCEF_DELETE g_currentAppLaunchInfo;
        g_currentAppLaunchInfo = GUCEF_NULL;
        return -3;
    }

    // Check if we have a patchlist for the app
    // if there is a patchlist then the patcher app has to successfully patch the app before
    // we continue with the application launch. The app may not even exist locally yet at this point.
    {
        CORE::CString patchListPath = appDir;
        CORE::AppendToPath( patchListPath, "patchlist.xml" );
        if ( CORE::FileExists( patchListPath ) )
        {
            // Since there is a patch list we have to launch the patcher app first
            if ( false )  //@TODO: Implement
            {
                // Error while running the patcher app, abort
                return -4;
            }
            // else: Successfully ran the patcher app, we can continue,..
        }
    }

    g_currentAppLaunchInfo->appDir = appDir;

    // Get the loader application config file
    TLoaderAppData loaderAppData;
    InitLoaderAppData( loaderAppData );
    loaderAppData.appModule.name = appName;
    g_currentAppLaunchInfo->loaderAppData = &loaderAppData; 
    if ( !LoadLoaderAppConfig( appDir        ,
                               loaderAppData ) )
    {
        // Failed to load a loader config for this app
        // Now we dont know what to do which is a fatal error
        GUCEF_DELETE g_currentAppLaunchInfo;
        g_currentAppLaunchInfo = GUCEF_NULL; 
        return -5;
    }

    // First try to load the platform version required for this application
    // Modules are loaded in the order they are written in the config
    if ( !LoadMultipleModuleGroups( libRootDir, loaderAppData, GUCEF_NULL ) )
    {
        // Failed to load prereq modules for this app
        GUCEF_DELETE g_currentAppLaunchInfo;
        g_currentAppLaunchInfo = GUCEF_NULL;
        return -6;
    }

    TModuleGroup* coreModuleGroup = GetModuleGroup( &loaderAppData, "GUCEF" );
    if ( GUCEF_NULL == coreModuleGroup )
    {
        // Since this is a GUCEF App loader we don't support apps not using GUCEF
        UnloadModules( loaderAppData );
        GUCEF_DELETE g_currentAppLaunchInfo;
        g_currentAppLaunchInfo = GUCEF_NULL;
        return -7;
    }

    // Link the GUCEF::CORE C interface so we can invoke functions
    // as specified by the loader app config
    TGucefCoreCInterface cInterface;
    if ( !LinkGucefCoreCInterface( *coreModuleGroup ,
                                   cInterface       ) )
    {
        UnloadModules( loaderAppData );
        GUCEF_DELETE g_currentAppLaunchInfo;
        g_currentAppLaunchInfo = GUCEF_NULL;
        return -8;
    }

    // Before we load anything else we want to make sure that the application can load plugins on its own
    // In order to do this in cases where the plugins are not stored with the other app modules we have to
    // make the gucefLOADER load logic available to the rest of the app. Basically we make it possible to route
    // plugin load calls trough this module for correct path lookup. This works because the gucefCORE module
    // is aware of this module and will work with it to complete the circuit and link the logic transparently.
    // The advantage here is that you have a central loader which is easy to upgrade without making it harder on
    // C++ interface based modules.
    cInterface.gucefSetDefaultPluginLoaderLogicType( "gucefLOADER" );
    cInterface.gucefAddPluginDir( rootDir );

    // Now that the correct prereq modules are loaded we can load the application
    // module itself
    if ( !LoadApplicationModule( loaderAppData ,
                                 appName       ,
                                 cInterface    ,
                                 appArgc       ,
                                 appArgv       ) )
    {
        // There was an error loading the application module
        UnloadModules( loaderAppData );
        GUCEF_DELETE g_currentAppLaunchInfo;
        g_currentAppLaunchInfo = GUCEF_NULL;
        return -9;
    }
    if ( loaderAppData.appModule.path.IsNULLOrEmpty() )
    {
        // The module was already in the process, for example of an earlier launch
        loaderAppData.appModule.path = appDir;
    }

    // Now load the app config if so desired
    if ( !LoadAppConfig( loaderAppData                      ,
                         cInterface                         ,
                         g_currentAppLaunchInfo->rootDir    ,
                         g_currentAppLaunchInfo->resRootDir ) )
    {
        // Failed to load application config
        UnloadModules( loaderAppData );
        GUCEF_DELETE g_currentAppLaunchInfo;
        g_currentAppLaunchInfo = GUCEF_NULL;
        return -10;
    }

    // Now invoke the Application class main if so desired
    if ( loaderAppData.gucefMainConfig.invokeAppMain )
    {
        // Add the paths as params to main
        loaderAppData.gucefMainConfig.params.push_back( "LOADERAPPDIR=" + appDir );
        loaderAppData.gucefMainConfig.params.push_back( "LOADERLIBDIR=" + CORE::CString( libRootDir ) );
        loaderAppData.gucefMainConfig.params.push_back( "LOADERRESDIR=" + CORE::CString( resRootDir ) );
        loaderAppData.gucefMainConfig.params.push_back( "LOADERROOTDIR=" + CORE::CString( rootDir ) );

        // Make a C style param list
        // We combine the param list given to this function with the params
        // we fetch from the app's loader config. This way we offer multiple ways
        // of passing application argument information
        int paramCount = (int) loaderAppData.gucefMainConfig.params.size();
        GUCEF::vector< char* > paramArray( paramCount + platformArgc );
        int i=0;
        for ( ; i<platformArgc; ++i )
        {
            paramArray[ i ] = platformArgv[ i ];
        }
        int n=i;
        for ( i=0; i<(int)loaderAppData.gucefMainConfig.params.size(); ++i )
        {
            paramArray[ n ] = loaderAppData.gucefMainConfig.params[ i ].C_String();
            ++n;
        }

        LOGD( "calling cInterface.gucefMain" );

        int mainReturnValue = cInterface.gucefMain( n                                                ,
                                                    paramArray.empty() ? GUCEF_NULL : &paramArray[ 0 ] ,
                                                    loaderAppData.gucefMainConfig.runAppBool ? 1 : 0 );

        GUCEF_DELETE g_currentAppLaunchInfo;
        g_currentAppLaunchInfo = GUCEF_NULL;
        return RunNextApp( mainReturnValue );
    }

    GUCEF_DELETE g_currentAppLaunchInfo;
    g_currentAppLaunchInfo = GUCEF_NULL;
    return RunNextApp( 0 );
}

/*-------------------------------------------------------------------------*/

int
LoadAndRunGucefPlatformApp( const char* appName    ,
                            const char* rootDir    ,
                            const char* resRootDir ,
                            const char* libRootDir ,
                            int platformArgc       ,
                            char** platformArgv    ,
                            int appArgc            ,
                            char** appArgv         )
{
    return LoadAndRunGucefPlatformAppEx( appName      ,
                                         rootDir      ,
                                         resRootDir   ,
                                         libRootDir   ,
                                         platformArgc ,
                                         platformArgv ,
                                         appArgc      ,
                                         appArgv      ,
                                         -1           ,
                                         -1           ,
                                         -1           ,
                                         -1           );
}

/*-------------------------------------------------------------------------*/

void
UnloadSpecificModule( void* modulePtr )
{
    // We don't do anything special here since we don't keep state
    CORE::UnloadModuleDynamicly( modulePtr );
}

/*-------------------------------------------------------------------------*/

void*
LoadSpecificModule( const char* moduleFilename  ,
                    const char* rootDir         ,
                    const char* moduleGroupName ,
                    Int32 majorVersion          ,
                    Int32 minorVersion          ,
                    Int32 patchVersion          ,
                    Int32 releaseVersion        )
{
    // The app module of the app being launched is in the dir of the app version that was selected
    const bool isAppModule = GUCEF_NULL != g_currentAppLaunchInfo                &&
                             GUCEF_NULL != g_currentAppLaunchInfo->loaderAppData &&
                             GUCEF_NULL != moduleGroupName                       &&
                             0 == strcmp( "APP", moduleGroupName )               &&
                             g_currentAppLaunchInfo->loaderAppData->appModule.name == moduleFilename;
    if ( isAppModule )
    {
        TModuleInfo& appModule = g_currentAppLaunchInfo->loaderAppData->appModule;
        CORE::CString appModulePath = CORE::CombinePath( g_currentAppLaunchInfo->appDir, appModule.name );
        void* appModuleHandle = CORE::LoadModuleDynamicly( appModulePath.C_String() );
        if ( GUCEF_NULL != appModuleHandle )
        {
            appModule.path = g_currentAppLaunchInfo->appDir;
            return appModuleHandle;
        }
    }

    TModuleInfo moduleInfo;
    moduleInfo.name = moduleFilename;
    moduleInfo.version.major = (CORE::Int16) majorVersion;
    moduleInfo.version.minor = (CORE::Int16) minorVersion;
    moduleInfo.version.patch = (CORE::Int16) patchVersion;
    moduleInfo.version.release = (CORE::Int16) releaseVersion;
    moduleInfo.handle = GUCEF_NULL;

    TModuleGroup moduleGroup;
    moduleGroup.modules.push_back( moduleInfo );
    moduleGroup.name = moduleGroupName;

    if ( LoadModules( rootDir     ,
                      moduleGroup ) )
    {
        TModuleInfo* moduleInfo = GetModule( moduleGroup    ,
                                             moduleFilename );
        
        // If the module being loaded is our own app module then set its actual path
        if ( isAppModule )
        {
            g_currentAppLaunchInfo->loaderAppData->appModule.path = moduleInfo->path;
        }

        return moduleInfo->handle;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Int32
SetNextGucefPlatformAppToLoadAndRunEx( const char* appName    ,
                                       const char* rootDir    ,
                                       const char* resRootDir ,
                                       const char* libRootDir ,
                                       Int32 platformArgc     ,
                                       char** platformArgv    ,
                                       Int32 appArgc          ,
                                       char** appArgv         ,
                                       Int32 majorVersion     ,
                                       Int32 minorVersion     ,
                                       Int32 patchVersion     ,
                                       Int32 releaseVersion   )
{
    // Delete whatever was already set as the next app
    GUCEF_DELETE g_nextAppLaunchInfo;
    g_nextAppLaunchInfo = 0;

    // Set the new next app launch info
    g_nextAppLaunchInfo = GUCEF_NEW TAppLaunchInfo();
    g_nextAppLaunchInfo->appName = appName;
    g_nextAppLaunchInfo->rootDir = rootDir;
    g_nextAppLaunchInfo->resRootDir = resRootDir;
    g_nextAppLaunchInfo->libRootDir = libRootDir;
    g_nextAppLaunchInfo->libRootDir = libRootDir;
    CopyArgMatrixToVector( g_nextAppLaunchInfo->platformArgs, platformArgc, platformArgv );
    CopyArgMatrixToVector( g_nextAppLaunchInfo->appArgs, appArgc, appArgv );
    g_nextAppLaunchInfo->majorVersion = majorVersion;
    g_nextAppLaunchInfo->minorVersion = minorVersion;
    g_nextAppLaunchInfo->patchVersion = patchVersion;
    g_nextAppLaunchInfo->releaseVersion = releaseVersion;

    return 0;
}

/*-------------------------------------------------------------------------*/

Int32
SetNextGucefPlatformAppToLoadAndRun( const char* appName    ,
                                     const char* rootDir    ,
                                     const char* resRootDir ,
                                     const char* libRootDir ,
                                     Int32 platformArgc     ,
                                     char** platformArgv    ,
                                     Int32 appArgc          ,
                                     char** appArgv         )
{
    return SetNextGucefPlatformAppToLoadAndRunEx( appName      ,
                                                  rootDir      ,
                                                  resRootDir   ,
                                                  libRootDir   ,
                                                  platformArgc ,
                                                  platformArgv ,
                                                  appArgc      ,
                                                  appArgv      ,
                                                  -1           ,
                                                  -1           ,
                                                  -1           ,
                                                  -1           );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus
}; /* namespace LOADER */
}; /* namespace GUCEF */
#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------*/
