/*
 *  ProjectGen: GUCEF module providing the business logic to generate module/project files
 *
 *  Copyright (C) 1998 - 2025.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDSTORECODECPLUGINMANAGER_H
#include "CDStoreCodecPluginManager.h"
#define GUCEF_CORE_CDSTORECODECPLUGINMANAGER_H
#endif /* GUCEF_CORE_CDSTORECODECPLUGINMANAGER_H ? */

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

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTGROUP_H
#include "gucefCORE_CFutureResultGroup.h"
#define GUCEF_CORE_CFUTURERESULTGROUP_H
#endif /* GUCEF_CORE_CFUTURERESULTGROUP_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#include "gucefProjectGen_CProjectGenGlobal.h"
#define GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#endif /* GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H ? */

#ifndef GUCEF_PROJECTGEN_CDIRPREPROCESSORMANAGER_H
#include "gucefProjectGen_CDirPreprocessorManager.h"
#define GUCEF_PROJECTGEN_CDIRPREPROCESSORMANAGER_H
#endif /* GUCEF_PROJECTGEN_CDIRPREPROCESSORMANAGER_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTINFO_H
#include "gucefProjectGen_CProjectInfo.h"
#define GUCEF_PROJECTGEN_CPROJECTINFO_H
#endif /* GUCEF_PROJECTGEN_CPROJECTINFO_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_PROJECTGEN_CPACKAGEMANAGER_H
#include "gucefProjectGen_CPackageManager.h"
#define GUCEF_PROJECTGEN_CPACKAGEMANAGER_H
#endif /* GUCEF_PROJECTGEN_CPACKAGEMANAGER_H ? */

#include "gucefProjectGen_CDirCrawlingProjectInfoGatherer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

//  Forward declarations:

const TDirProcessingInstructions*
GetProcessingInstructions( const CProjectInfo& projectInfo ,
                           const CORE::CString& dir        );

/*---------------------------------------------------------------------------*/

static TStringVector
CreateSourceFileExtensions( void )
{
    TStringVector fileTypes;
    fileTypes.push_back( "c" );
    fileTypes.push_back( "cc" );
    fileTypes.push_back( "cpp" );
    fileTypes.push_back( "cxx" );
    fileTypes.push_back( "asm" );
    fileTypes.push_back( "cs" );
    return fileTypes;
}

/*---------------------------------------------------------------------------*/

static TStringVector
CreateHeaderFileExtensions( void )
{
    TStringVector fileTypes;
    fileTypes.push_back( "h" );
    fileTypes.push_back( "hpp" );
    fileTypes.push_back( "hxx" );
    return fileTypes;
}

/*---------------------------------------------------------------------------*/

// Initialized at module load time, before any of the concurrent module processing tasks run
static const TStringVector g_sourceFileExtensions = CreateSourceFileExtensions();
static const TStringVector g_headerFileExtensions = CreateHeaderFileExtensions();

/*---------------------------------------------------------------------------*/

const TStringVector&
GetSourceFileExtensions( void )
{GUCEF_TRACE;

    // Note: the list is created at module load time. Lazily filling a function local static here was not thread-safe
    // and this is called concurrently from the module processing tasks, causing modules to randomly lose their files
    return g_sourceFileExtensions;
}

/*--------------------------------------------------------------------------*/

const TStringVector&
GetHeaderFileExtensions( void )
{GUCEF_TRACE;

    // Note: the list is created at module load time, see GetSourceFileExtensions()
    return g_headerFileExtensions;
}

/*---------------------------------------------------------------------------*/

bool
IsDirAPlatformDir( const CProjectInfo& projectInfo  ,
                   const CORE::CString& path        ,
                   bool checkProcessingInstructions )
{GUCEF_TRACE;

    if ( checkProcessingInstructions )
    {
        // First check the processing instructions

        CORE::CString instructionPath = path;
        UInt32 lastPathLenght = 0;
        CORE::CString prevLastSubDir, lastSubDir;
        do
        {
            lastPathLenght = instructionPath.Length();
            lastSubDir = CORE::LastSubDir( instructionPath );

            const TDirProcessingInstructions* instructionStorage = GetProcessingInstructions( projectInfo, instructionPath );
            if ( GUCEF_NULL != instructionStorage )
            {
                TStringVectorMap::const_iterator i = instructionStorage->dirIncludeList.begin();
                while ( i != instructionStorage->dirIncludeList.end() )
                {
                    const CORE::CString& platform = (*i).first;
                    if ( !platform.IsNULLOrEmpty() && platform != KnownPlatforms::AllPlatforms )
                    {
                        if ( IsStringInList( (*i).second, true, lastSubDir ) )
                            return true;
                        if ( !prevLastSubDir.IsNULLOrEmpty() && IsStringInList( (*i).second, true, prevLastSubDir ) )
                            return true;
                    }
                    ++i;
                }
            }

            prevLastSubDir = lastSubDir;
            instructionPath = CORE::StripLastSubDir( instructionPath );
        }
        while ( lastPathLenght != instructionPath.Length() );
    }

    // A directory is a platform dir not only if the last subdir matches a platform dir name
    // but also if a parent dir is a platform dir, since platform dirs can also have dir hierarchies of course

    TStringVector searchPathSegs = path.Lowercase().ReplaceChar( '\\', '/' ).ParseElements( '/', false );

    CORE::CStringSet platformsDirs;
    projectInfo.GetKnownPlatformDirs( platformsDirs );

    TStringVector::const_iterator i = searchPathSegs.begin();
    while ( i != searchPathSegs.end() )
    {
        if ( platformsDirs.end() != platformsDirs.find( (*i) ) )
        {
            // Found a platform dir in the path hierarchy
            return true;
        }
        ++i;
    }
    return false;
}

/*---------------------------------------------------------------------------*/

bool
IsDirAPlatformDirForPlatform( const CProjectInfo& projectInfo  ,
                              const CORE::CString& path        ,
                              const CORE::CString& platform    ,
                              bool checkProcessingInstructions )
{GUCEF_TRACE;

    if ( checkProcessingInstructions )
    {
        // First check the processing instructions
        // We need to check all segments of the path because the processing instructions could have been defined at a higher level dir
        CORE::CString instructionPath = path;
        UInt32 lastPathLenght = 0;
        CORE::CString prevLastSubDir, lastSubDir;
        do
        {
            lastPathLenght = instructionPath.Length();
            lastSubDir = CORE::LastSubDir( instructionPath );

            const TDirProcessingInstructions* instructionStorage = GetProcessingInstructions( projectInfo, instructionPath );
            if ( GUCEF_NULL != instructionStorage )
            {
                TStringVectorMap::const_iterator i = instructionStorage->dirIncludeList.find( platform );
                if ( i != instructionStorage->dirIncludeList.end() )
                {
                    if ( IsStringInList( (*i).second, true, lastSubDir ) )
                        return true;
                    if ( !prevLastSubDir.IsNULLOrEmpty() && IsStringInList( (*i).second, true, prevLastSubDir ) )
                        return true;
                }
            }

            prevLastSubDir = lastSubDir;
            instructionPath = CORE::StripLastSubDir( instructionPath );
        }
        while ( lastPathLenght != instructionPath.Length() );
    }

    // Next check the actual path name against reserved directory names for certain platforms

    CORE::CStringMapSet platformsDirMap;
    projectInfo.GetKnownPlatformDirsPerPlatform( platformsDirMap );

    CORE::CStringMapSet::const_iterator i = platformsDirMap.find( platform );
    if ( i != platformsDirMap.end() )
    {
        // A directory is a platform dir not only if the last subdir matches a platform dir name
        // but also if a parent dir is a platform dir, since platform dirs can also have dir hierachies of course
        TStringVector searchPathSegs = path.Lowercase().ReplaceChar( '\\', '/' ).ParseElements( '/', false );
        const TStringSet& dirsForPlatform = (*i).second;

        TStringVector::const_iterator n = searchPathSegs.begin();
        while ( n != searchPathSegs.end() )
        {
            if ( dirsForPlatform.end() != dirsForPlatform.find( (*n) ) )
            {
                // Found a platform dir belonging to the given platform in the path hierarchy
                return true;
            }
            ++n;
        }
    }
    return false;
}

/*--------------------------------------------------------------------------*/

bool
RemoveString( TStringVector& list            ,
              const CORE::CString& searchStr )
{GUCEF_TRACE;

    //@TODO: make wildcard processing more advanced then this :)
    if ( searchStr == "*" )
    {
        list.clear();
        return true;
    }

    // A pattern with wildcards, such as "*_neon.c", removes everything it matches
    bool removedString = false;
    bool isWildcardPattern = searchStr.HasChar( '*', true ) >= 0;
    TStringVector::iterator i = list.begin();
    while ( i != list.end() )
    {
        if ( (*i) == searchStr || ( isWildcardPattern && (*i).WildcardEquals( searchStr, '*', true ) ) )
        {
            list.erase( i );
            i = list.begin();
            removedString = true;
        }
        else
        {
            ++i;
        }
    }
    return removedString;
}

/*--------------------------------------------------------------------------*/

bool
RemoveString( TStringSet& list               ,
              const CORE::CString& searchStr )
{GUCEF_TRACE;

    //@TODO: make wildcard processing more advanced then this :)
    if ( searchStr == "*" )
    {
        list.clear();
        return true;
    }

    // A pattern with wildcards, such as "*_neon.c", removes everything it matches
    bool removedString = false;
    bool isWildcardPattern = searchStr.HasChar( '*', true ) >= 0;
    TStringSet::iterator i = list.begin();
    while ( i != list.end() )
    {
        if ( (*i) == searchStr || ( isWildcardPattern && (*i).WildcardEquals( searchStr, '*', true ) ) )
        {
            list.erase( i );
            i = list.begin();
            removedString = true;
        }
        else
        {
            ++i;
        }
    }
    return removedString;
}

/*-------------------------------------------------------------------------*/

CModuleInfoEntryPtr
FindNextModuleAccordingToBuildOrder( CProjectInfo& projectInfo               ,
                                     CModuleInfoEntryPtr& currentModuleEntry ,
                                     const CORE::CString& targetPlatform     ,
                                     Int64 desiredBuildOrder = -1            )
{GUCEF_TRACE;

    if ( desiredBuildOrder == -1 )
    {
        desiredBuildOrder = currentModuleEntry->GetBuildOrder( targetPlatform ) + 1;
    }

    CModuleInfoEntryPtr platformEntry = projectInfo.FindModuleAccordingToBuildOrder( targetPlatform    ,
                                                                                     desiredBuildOrder );
    if ( platformEntry.IsNULL() && targetPlatform != KnownPlatforms::AllPlatforms )
    {
        // If we get here we did not find a module with build order 0
        // instead of a platform specific build order check the AllPlatforms build order
        platformEntry = projectInfo.FindModuleAccordingToBuildOrder( KnownPlatforms::AllPlatforms ,
                                                                     desiredBuildOrder            );
    }

    return platformEntry;
}

/*---------------------------------------------------------------------------*/

void
FilterStringVectorForFilesWithExtensions( TStringVector& outputVector         ,
                                          const TStringVector& extensions     ,
                                          const TStringVector& originalVector )
{GUCEF_TRACE;

    TStringVector::const_iterator i = originalVector.begin();
    while ( i != originalVector.end() )
    {
        CORE::CString foundExtension = CORE::ExtractFileExtention( (*i) );
        if ( IsStringInList( extensions, false, foundExtension ) )
        {
            outputVector.push_back( (*i) );
        }
        ++i;
    }
}

/*---------------------------------------------------------------------------*/

CORE::CString
GetProcessingInstructionsPath( const CORE::CString& dir )
{GUCEF_TRACE;

    CORE::CString instructionsFile = dir;
    CORE::AppendToPath( instructionsFile, "ProjectGenInstructions.xml" );
    return instructionsFile;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GetLegacyProcessingInstructionsPath( const CORE::CString& dir )
{GUCEF_TRACE;

    CORE::CString instructionsFile = dir;
    CORE::AppendToPath( instructionsFile, "CMakeGenInstructions.xml" );
    return instructionsFile;
}

/*---------------------------------------------------------------------------*/

bool
GetProcessingInstructions( const CORE::CString& dir      ,
                           CORE::CDataNode& instructions )
{GUCEF_TRACE;

    CORE::CString instructionsFile = GetProcessingInstructionsPath( dir );
    if ( !CORE::FileExists( instructionsFile ) )
    {
        instructionsFile = GetLegacyProcessingInstructionsPath( dir );
        if ( !CORE::FileExists( instructionsFile ) )
        {
            return false;
        }
    }

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codecPtr = GetXmlDStoreCodec();
    if ( !codecPtr.IsNULL() )
    {
        if ( codecPtr->BuildDataTree( &instructions    ,
                                      instructionsFile ) )
        {
            return true;
        }
    }
    return false;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GetExcludeListPath( const CORE::CString& dir )
{GUCEF_TRACE;

    CORE::CString excludeFile = dir;
    CORE::AppendToPath( excludeFile, "ProjectGenExcludeList.txt" );
    return excludeFile;
}

/*---------------------------------------------------------------------------*/

CORE::CString
GetLegacyExcludeListPath( const CORE::CString& dir )
{GUCEF_TRACE;

    CORE::CString excludeFile = dir;
    CORE::AppendToPath( excludeFile, "CMakeGenExcludeList.txt" );
    return excludeFile;
}

/*---------------------------------------------------------------------------*/

TStringVector
GetExcludeList( const CORE::CString& dir )
{GUCEF_TRACE;

    CORE::CString excludeFile = GetExcludeListPath( dir );
    if ( !CORE::FileExists( excludeFile ) )
    {
        // try legacy filename
        excludeFile = GetLegacyExcludeListPath( dir );
        if ( !CORE::FileExists( excludeFile ) )
        {
            return TStringVector();
        }
    }

    CORE::CString excludeFileContent;
    if ( CORE::LoadTextFileAsString( excludeFile        ,
                                     excludeFileContent ) )
    {
        excludeFileContent = excludeFileContent.RemoveChar( '\r' );

        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Loaded simple exclude list for directory \"" + dir + "\"" );
        return excludeFileContent.ParseElements( '\n' );
    }
    return TStringVector();
}

/*---------------------------------------------------------------------------*/

void
ExcludeOrIncludeEntriesAsSpecifiedForDir( const TDirProcessingInstructions& allInstructions ,
                                          const CORE::CString& platform                     ,
                                          TStringSet& allEntries                            )
{GUCEF_TRACE;

    // see if we have info for this platform
    TStringVectorMap::const_iterator q = allInstructions.dirExcludeList.find( platform );
    if ( q != allInstructions.dirExcludeList.end() )
    {
        // apply changes
        const TStringVector& excludeList = (*q).second;
        TStringVector::const_iterator n = excludeList.begin();
        while ( n != excludeList.end() )
        {
            if ( RemoveString( allEntries, (*n) ) )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Excluded the directory \"" + (*n) + "\" based on the exclude list for this dir" );
            }
            ++n;
        }
    }

    // see if we have info for this platform
    q = allInstructions.dirIncludeList.find( platform );
    if ( q != allInstructions.dirIncludeList.end() )
    {
        // apply changes
        const TStringVector& includeList = (*q).second;
        TStringVector::const_iterator n = includeList.begin();
        while ( n != includeList.end() )
        {
            allEntries.insert( (*n) );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Included the directory \"" + (*n) + "\" based on the include list for this dir" );
            ++n;
        }
    }
}

/*---------------------------------------------------------------------------*/

void
ExcludeEntriesAsSpecifiedForFile( const TDirProcessingInstructions& allInstructions ,
                                  const CORE::CString& platform                     ,
                                  TStringSet& allEntries                            )
{GUCEF_TRACE;

    // see if we have info for this platform
    TStringVectorMap::const_iterator q = allInstructions.fileExcludeList.find( platform );
    if ( q != allInstructions.fileExcludeList.end() )
    {
        // apply changes
        const TStringVector& excludeList = (*q).second;
        TStringVector::const_iterator n = excludeList.begin();
        while ( n != excludeList.end() )
        {
            if ( RemoveString( allEntries, (*n) ) )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Excluded the file \"" + (*n) + "\" based on the exclude list for this dir" );
            }
            ++n;
        }
    }
}

/*---------------------------------------------------------------------------*/

/**
 *  Provides the dir, relative to the root of the module, and the name of a file which an include list names
 */
void
GetPathOfIncludedFile( const CORE::CString& fullEntry   ,
                       const CORE::CString& currentPath ,
                       CORE::CString& path              ,
                       CORE::CString& filename          )
{GUCEF_TRACE;

    filename = CORE::ExtractFilename( fullEntry );
    if ( 0 == fullEntry.HasSubstr( "$ENVVAR:", true ) )
    {
        // A file of another project, as $ENVVAR:PROJECT_ROOT_<NAME>$/<path>: the dir stays in that portable
        // form, which the generators write with the root variable of the project
        path = fullEntry.CutChars( filename.Length(), false ).ReplaceChar( '\\', '/' );
        while ( path.Length() > 0 && '/' == path[ path.Length()-1 ] )
            path = path.CutChars( 1, false );
    }
    else
    {
        path = currentPath;
        CORE::AppendToPath( path, fullEntry.CutChars( filename.Length(), false ) );
        path = CORE::RelativePath( path );
        path = path.ReplaceChar( '\\', '/' );
    }
}

/*---------------------------------------------------------------------------*/

/**
 *  Whether a file which an include list names is of one of the given file types.
 *  Objective-C and Objective-C++ sources are not found by scanning a dir, they only become part of a module when an include
 *  list names them. They are sources: they are taken when the list of source file types is the one asked for
 */
bool
IsIncludedFileOfType( const CORE::CString& fullEntry ,
                      const TStringVector& fileTypes )
{GUCEF_TRACE;

    const CORE::CString fileExt = CORE::ExtractFileExtention( fullEntry );
    const bool isObjectiveCSource = ( fileExt.Equals( "mm", false ) || fileExt.Equals( "m", false ) ) && IsStringInList( fileTypes, false, "cpp" );
    return isObjectiveCSource || IsStringInList( fileTypes, false, fileExt );
}

/*---------------------------------------------------------------------------*/

void
IncludeEntriesAsSpecifiedForFile( const TDirProcessingInstructions& allInstructions ,
                                  const CORE::CString& platform                     ,
                                  const CORE::CString& currentPath                  ,
                                  TStringSetMap& allEntries                         ,
                                  const TStringVector& fileTypes                    )
{GUCEF_TRACE;

    // see if we have info for this platform
    TStringVectorMap::const_iterator q = allInstructions.fileIncludeList.find( platform );
    if ( q != allInstructions.fileIncludeList.end() )
    {
        // apply changes
        const TStringVector& includeList = (*q).second;
        TStringVector::const_iterator n = includeList.begin();
        while ( n != includeList.end() )
        {
            const CORE::CString& fullEntry = (*n);

            if ( IsIncludedFileOfType( fullEntry, fileTypes ) )
            {
                CORE::CString filename;
                CORE::CString path;
                GetPathOfIncludedFile( fullEntry, currentPath, path, filename );

                allEntries[ path ].insert( filename );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Included the file \"" + filename + "\" based on the include list for this dir using path " + path );
            }
            ++n;
        }
    }
}

/*---------------------------------------------------------------------------*/

void
ExcludeOrIncludeDirEntriesAsSpecifiedForDir( const CORE::CString& dir                          ,
                                             const TDirProcessingInstructions& allInstructions ,
                                             const CORE::CString& platform                     ,
                                             bool applyPlatformChangesOnly                     ,
                                             TStringSet& allEntries                            )
{GUCEF_TRACE;

    if ( !applyPlatformChangesOnly )
    {
        ExcludeOrIncludeEntriesAsSpecifiedForDir( allInstructions              ,
                                                  KnownPlatforms::AllPlatforms ,
                                                  allEntries                   );

    }

    if ( !platform.IsNULLOrEmpty() && platform != KnownPlatforms::AllPlatforms )
    {
        ExcludeOrIncludeEntriesAsSpecifiedForDir( allInstructions ,
                                                  platform        ,
                                                  allEntries      );
    }
}

/*---------------------------------------------------------------------------*/

void
ExcludeFileEntriesAsSpecifiedForDir( const TDirProcessingInstructions& allInstructions ,
                                     const CORE::CString& platform                     ,
                                     bool applyPlatformChangesOnly                     ,
                                     TStringSet& allEntries                            )
{GUCEF_TRACE;

    if ( !applyPlatformChangesOnly )
    {
        ExcludeEntriesAsSpecifiedForFile( allInstructions              ,
                                          KnownPlatforms::AllPlatforms ,
                                          allEntries                   );
    }

    if ( !platform.IsNULLOrEmpty() && platform != KnownPlatforms::AllPlatforms )
    {
        ExcludeEntriesAsSpecifiedForFile( allInstructions ,
                                          platform        ,
                                          allEntries      );
    }
}

/*---------------------------------------------------------------------------*/

void
IncludeFileEntriesAsSpecifiedForDir( const TDirProcessingInstructions& allInstructions ,
                                     const CORE::CString& platform                     ,
                                     const CORE::CString& currentPath                  ,
                                     bool applyPlatformChangesOnly                     ,
                                     TStringSetMap& allEntries                         ,
                                     const TStringVector& fileTypes                    )
{GUCEF_TRACE;

    if ( !applyPlatformChangesOnly )
    {
        IncludeEntriesAsSpecifiedForFile( allInstructions              ,
                                          KnownPlatforms::AllPlatforms ,
                                          currentPath                  ,
                                          allEntries                   ,
                                          fileTypes                    );
    }

    if ( !platform.IsNULLOrEmpty() && platform != KnownPlatforms::AllPlatforms )
    {
        IncludeEntriesAsSpecifiedForFile( allInstructions ,
                                          platform        ,
                                          currentPath     ,
                                          allEntries      ,
                                          fileTypes       );
    }
}

/*---------------------------------------------------------------------------*/

bool
IsProcessingInstructionsItemADir( const CORE::CString& instructionDir ,
                                  const CORE::CString& itemName       )
{GUCEF_TRACE;

    CORE::CString itemPath = instructionDir;
    CORE::AppendToPath( itemPath, itemName );

    if ( CORE::FileExists( itemPath ) )
    {
        return false;
    }
    else
    if ( CORE::IsPathValid( itemPath ) )
    {
        return true;
    }
    else
    {
        // Unable to determine by checking if the item exists on disk because it isnt there
        // As a fallback we will try to check for an extension, its the best we can do
        return CORE::ExtractFileExtention( itemName ).Length() == 0;
    }
}

/*---------------------------------------------------------------------------*/

bool
IsProcessingInstructionsItemADir( const CORE::CString& instructionDir ,
                                  const CORE::CString& itemName       ,
                                  const CORE::CString& itemType       )
{GUCEF_TRACE;

    if ( itemType.IsNULLOrEmpty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "The type of an item (\"" + itemName + "\") in the processing instructions is not specified, will try to auto-determine the type" );
        if ( IsProcessingInstructionsItemADir( instructionDir, itemName ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Determined that item \"" + itemName + "\" is a directory" );
            return true;
        }
        else
        {
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Determined that item \"" + itemName + "\" is a file" );
            return false;
        }
    }
    else
    {
        static const CORE::CString typeAttribDirValue = "DIR";
        return itemType.Equals( typeAttribDirValue, false );
    }
}

/*---------------------------------------------------------------------------*/

/**
 *  Adds the CPU architectures to the ones the item has for the platform
 */
void
AddCpusForItem( TCpuSelectionMapMap& cpusPerPlatform ,
                const CORE::CString& platformName    ,
                const CORE::CString& itemName        ,
                const CCpuSelection& cpus            )
{GUCEF_TRACE;

    const CORE::CString& platform = platformName.IsNULLOrEmpty() ? KnownPlatforms::AllPlatforms : platformName;
    TCpuSelectionMap& cpusPerItem = cpusPerPlatform[ platform ];
    TCpuSelectionMap::iterator i = cpusPerItem.find( itemName );
    if ( i != cpusPerItem.end() )
        (*i).second.Add( cpus );
    else
        cpusPerItem[ itemName ] = cpus;
}

/*---------------------------------------------------------------------------*/

/**
 *  Parses an EXCLUDES or INCLUDES section with a CPU attribute: one that applies to certain CPU architectures only
 */
void
ParseCpuSpecificProcessingInstructions( const CORE::CDataNode& sectionNode             ,
                                        const TStringSet& platforms                    ,
                                        const CORE::CString& cpusText                  ,
                                        bool isExcludesSection                         ,
                                        const CORE::CString& instructionsDir           ,
                                        TDirProcessingInstructions& instructionStorage )
{GUCEF_TRACE;

    CCpuSelection cpus;
    if ( !cpus.FromString( cpusText ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "The section " << sectionNode.GetName() << " with CPU \"" << cpusText << "\" in the processing instructions of dir \"" <<
                         instructionsDir << "\" is ignored: it names an unknown CPU or mixes names with and without '!'" );
        return;
    }

    CORE::CDataNode::const_iterator n = sectionNode.ConstBegin();
    while ( n != sectionNode.ConstEnd() )
    {
        const CORE::CDataNode* itemNode = (*n);
        ++n;
        if ( itemNode->GetName() != "ITEM" )
            continue;

        const CORE::CString itemName = itemNode->GetAttributeValue( "NAME" );
        const CORE::CString itemType = itemNode->GetAttributeValue( "TYPE" );
        if ( itemName.IsNULLOrEmpty() )
            continue;

        const bool isDirAndFilePattern = itemName.HasChar( '*' ) != -1 && itemType.IsNULLOrEmpty();
        const bool isIncludeDir = itemType.Equals( "INCLUDEDIR", false );
        const bool isADir = !isIncludeDir && !isDirAndFilePattern && IsProcessingInstructionsItemADir( instructionsDir, itemName, itemType );
        if ( isIncludeDir || ( isADir && !isExcludesSection ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Item \"" << itemName << "\" of the section " << sectionNode.GetName() << " with CPU \"" << cpusText <<
                             "\" in the processing instructions of dir \"" << instructionsDir << "\" is ignored: only files, and the dirs of an EXCLUDES section, can be CPU specific" );
            continue;
        }

        TStringSet::const_iterator p = platforms.begin();
        while ( p != platforms.end() )
        {
            if ( !isExcludesSection )
            {
                AddCpusForItem( instructionStorage.fileCpuIncludeList, (*p), itemName, cpus );
            }
            else
            {
                if ( isADir || isDirAndFilePattern )
                    AddCpusForItem( instructionStorage.dirCpuExcludeList, (*p), itemName, cpus );
                if ( !isADir )
                    AddCpusForItem( instructionStorage.fileCpuExcludeList, (*p), itemName, cpus );
            }
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added " << sectionNode.GetName() << " entry \"" << itemName << "\" for platform " << (*p) << " and CPU " << cpus.ToString() <<
                       " based on the processing instructions for this dir" );
            ++p;
        }
    }
}

/*---------------------------------------------------------------------------*/

void
ParseProcessingInstructions( const CProjectInfo& projectInfo                ,
                             const CORE::CString& instructionsDir           ,
                             TDirProcessingInstructions& instructionStorage )
{GUCEF_TRACE;

    // Now we exclude based on the processing instructions for this dir
    // if any exist
    const CORE::CDataNode& instructions = instructionStorage.processingInstructions;
    if ( instructions.HasChildren() )
    {
        // write down the tags we will parse for
        static const CORE::CString oldRootNodeName = "CMAKELISTGENERATOR";
        static const CORE::CString rootNodeName = "PROJECTGENERATOR";
        static const CORE::CString excludesNodeName = "EXCLUDES";
        static const CORE::CString includesNodeName = "INCLUDES";
        static const CORE::CString platformNodeName = "PLATFORM";
        static const CORE::CString platformsNodeName = "PLATFORMS";
        static const CORE::CString cpuAttribName = "CPU";
        static const CORE::CString itemNodeName = "ITEM";
        static const CORE::CString nameAttribName = "NAME";
        static const CORE::CString typeAttribName = "TYPE";
        static const CORE::CString typeAttribIncludeDirValue = "INCLUDEDIR";
        static const CORE::CString allPlatformsValue = "ALL";

        // Parse the instructions for the information we are looking for
        CORE::CString leftOver;
        const CORE::CDataNode* rootNode = instructions.Find( rootNodeName );
        if ( 0 == rootNode )
        {
            rootNode = instructions.Find( oldRootNodeName );
        }
        if ( 0 != rootNode )
        {
            CORE::CDataNode::TConstDataNodeSet platformsNodes = rootNode->FindChildrenOfType( platformsNodeName, false );
            CORE::CDataNode::TConstDataNodeSet::iterator w = platformsNodes.begin();
            while ( w != platformsNodes.end() )
            {
                // The platform definitions are children of the PLATFORMS node
                CORE::CDataNode::TConstDataNodeSet platformNodes = (*w)->FindChildrenOfType( platformNodeName, false );
                CORE::CDataNode::TConstDataNodeSet::iterator q = platformNodes.begin();
                while ( q != platformNodes.end() )
                {
                    const CORE::CDataNode* platformNode = (*q);
                    TStringVector platformNames = platformNode->GetAttributeValueOrChildValueByName( "NAME" ).AsString().Lowercase().ParseElements( ';', false );
                    TStringVector::iterator j = platformNames.begin();
                    while ( j != platformNames.end() )
                    {
                        const CORE::CString& platformName = (*j);
                        if ( !platformName.IsNULLOrEmpty() )
                        {
                            TPlatformDefinition& platformDefinition = instructionStorage.platforms[ platformName ];
                            platformDefinition.name = platformName;
                            platformDefinition.aliases = StringVectorToStringSet( platformNode->GetAttributeValueOrChildValueByName( "ALIASES" ).AsString().Lowercase().ParseElements( ';', false ) );
                            platformDefinition.platformDirs = StringVectorToStringSet( platformNode->GetAttributeValueOrChildValueByName( "PLATFORMDIRS" ).AsString().ParseElements( ';', false ) );
                        }
                        ++j;
                    }
                    ++q;
                }
                ++w;
            }

            CORE::CDataNode::const_iterator i = rootNode->ConstBegin();
            while ( i != rootNode->End() )
            {
                const CORE::CDataNode* curNode = (*i);
                if ( curNode->GetName() == excludesNodeName )
                {
                    // Store whether the instructions apply to a particular platform
                    CORE::CString platformValue = curNode->GetAttributeValue( platformNodeName ).AsString().Lowercase();

                    // apply 1 to n platform mappings if applicable
                    TStringSet platforms;
                    if ( !projectInfo.GetPlatformDefinitions().empty() )
                        platforms = ResolveMultiPlatformName( platformValue, &projectInfo.GetPlatformDefinitions() );
                    if ( !instructionStorage.platforms.empty() )
                        MergeStringSet( platforms, ResolveMultiPlatformName( platformValue, &instructionStorage.platforms ), false );

                    // What applies to certain CPU architectures only is stored apart, nothing is left to do for the section
                    const CORE::CString cpusText = curNode->GetAttributeValue( cpuAttribName );
                    if ( !cpusText.IsNULLOrEmpty() )
                    {
                        ParseCpuSpecificProcessingInstructions( *curNode                                ,
                                                                platforms                               ,
                                                                cpusText                                ,
                                                                curNode->GetName() == excludesNodeName  ,
                                                                instructionsDir                         ,
                                                                instructionStorage                      );
                        platforms.clear();
                    }

                    TStringSet::iterator p = platforms.begin();
                    while ( p != platforms.end() )
                    {
                        const CORE::CString& platformName = (*p);

                        // Parse instructions
                        const CORE::CDataNode* excludesNode = curNode;
                        CORE::CDataNode::const_iterator n = excludesNode->ConstBegin();
                        while ( n != excludesNode->ConstEnd() )
                        {
                            // Process all the items in this instruction set
                            const CORE::CDataNode* curNode2 = (*n);
                            if ( curNode2->GetName() == itemNodeName )
                            {
                                // Get the name and type of the item to add to the list
                                CORE::CString itemName = curNode2->GetAttributeValue( nameAttribName );
                                CORE::CString itemType = curNode2->GetAttributeValue( typeAttribName );
                                if ( !itemName.IsNULLOrEmpty() && itemType.Equals( typeAttribIncludeDirValue, false ) )
                                {
                                    // This is not a processing exclusion: the files in the dir remain part of the module
                                    // The dir is merely not to be used as an include search path. "." refers to the dir holding the instructions
                                    if ( platformName.IsNULLOrEmpty() || platformName.Equals( allPlatformsValue, false ) )
                                    {
                                        instructionStorage.includeDirExcludeList[ KnownPlatforms::AllPlatforms ].push_back( itemName );
                                        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added include search path exclude entry \"" + itemName + "\" based on the processing instructions for this dir" );
                                    }
                                    else
                                    {
                                        instructionStorage.includeDirExcludeList[ platformName ].push_back( itemName );
                                        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added include search path exclude entry \"" + itemName + "\" for platform " + platformName + " based on the processing instructions for this dir" );
                                    }
                                }
                                else
                                if ( !itemName.IsNULLOrEmpty() )
                                {
                                    bool itemIsADir = IsProcessingInstructionsItemADir( instructionsDir, itemName, itemType );

                                    // We found an item to add to our list
                                    if ( platformName.IsNULLOrEmpty() || platformName.Equals( allPlatformsValue, false ) )
                                    {
                                        // Add as non-platform specific
                                        if ( itemName.HasChar( '*' ) != -1 && itemType.IsNULLOrEmpty() )
                                        {
                                            instructionStorage.dirExcludeList[ KnownPlatforms::AllPlatforms ].push_back( itemName );
                                            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added wildcard directory exclude entry \"" + itemName + "\" based on the processing instructions for this dir" );
                                            instructionStorage.fileExcludeList[ KnownPlatforms::AllPlatforms ].push_back( itemName );
                                            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added wildcard file exclude entry \"" + itemName + "\" based on the processing instructions for this dir" );
                                        }
                                        else
                                        {
                                            if ( itemIsADir )
                                            {
                                                instructionStorage.dirExcludeList[ KnownPlatforms::AllPlatforms ].push_back( itemName );
                                                GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added directory exclude entry \"" + itemName + "\" based on the processing instructions for this dir" );
                                            }
                                            else
                                            {
                                                instructionStorage.fileExcludeList[ KnownPlatforms::AllPlatforms ].push_back( itemName );
                                                GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added file exclude entry \"" + itemName + "\" based on the processing instructions for this dir" );
                                            }
                                        }
                                    }
                                    else
                                    {
                                        // Add for the given platform
                                        if ( itemName.HasChar( '*' ) != -1 && itemType.IsNULLOrEmpty() )
                                        {
                                            instructionStorage.dirExcludeList[ platformName ].push_back( itemName );
                                            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added wildcard directory exclude entry \"" + itemName + "\" for platform " + platformName + " based on the processing instructions for this dir" );
                                            instructionStorage.fileExcludeList[ platformName ].push_back( itemName );
                                            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added wildcard file exclude entry \"" + itemName + "\" for platform " + platformName + " based on the processing instructions for this dir" );
                                        }
                                        else
                                        {
                                            if ( itemIsADir )
                                            {
                                                instructionStorage.dirExcludeList[ platformName ].push_back( itemName );
                                                GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added directory exclude entry \"" + itemName + "\" for platform " + platformName + " based on the processing instructions for this dir" );
                                            }
                                            else
                                            {
                                                instructionStorage.fileExcludeList[ platformName ].push_back( itemName );
                                                GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added file exclude entry \"" + itemName + "\" for platform " + platformName + " based on the processing instructions for this dir" );
                                            }
                                        }
                                    }
                                }
                            }
                            ++n;
                        }
                        ++p;
                    }
                }
                else
                if ( curNode->GetName() == includesNodeName )
                {
                    // Store whether the instructions apply to a particular platform
                    CORE::CString platformValue = curNode->GetAttributeValue( platformNodeName ).AsString().Lowercase();

                    // apply 1 to n platform mappings if applicable
                    TStringSet platforms;
                    if ( !projectInfo.GetPlatformDefinitions().empty() )
                        platforms = ResolveMultiPlatformName( platformValue, &projectInfo.GetPlatformDefinitions() );
                    if ( !instructionStorage.platforms.empty() )
                        MergeStringSet( platforms, ResolveMultiPlatformName( platformValue, &instructionStorage.platforms ), false );

                    // What applies to certain CPU architectures only is stored apart, nothing is left to do for the section
                    const CORE::CString cpusText = curNode->GetAttributeValue( cpuAttribName );
                    if ( !cpusText.IsNULLOrEmpty() )
                    {
                        ParseCpuSpecificProcessingInstructions( *curNode                                ,
                                                                platforms                               ,
                                                                cpusText                                ,
                                                                curNode->GetName() == excludesNodeName  ,
                                                                instructionsDir                         ,
                                                                instructionStorage                      );
                        platforms.clear();
                    }

                    TStringSet::iterator p = platforms.begin();
                    while ( p != platforms.end() )
                    {
                        CORE::CString platformName = (*p);

                        // Parse instructions
                        const CORE::CDataNode* includesNode = curNode;
                        CORE::CDataNode::const_iterator n = includesNode->ConstBegin();
                        while ( n != includesNode->ConstEnd() )
                        {
                            // Process all the items in this instruction set
                            const CORE::CDataNode* curNode2 = (*n);
                            if ( curNode2->GetName() == itemNodeName )
                            {
                                // Get the name of the item to add to the list
                                CORE::CString itemName = curNode2->GetAttributeValue( nameAttribName );
                                if ( !itemName.IsNULLOrEmpty() )
                                {
                                    CORE::CString itemType = curNode2->GetAttributeValue( typeAttribName );
                                    bool itemIsADir = IsProcessingInstructionsItemADir( instructionsDir, itemName, itemType );

                                    // We found an item to add to our list
                                    if ( platformName.IsNULLOrEmpty() || platformName.Equals( allPlatformsValue, false ) )
                                    {
                                        // Add as non-platform specific
                                        if ( itemName.HasChar( '*' ) != -1 && itemType.IsNULLOrEmpty() )
                                        {
                                            instructionStorage.dirIncludeList[ KnownPlatforms::AllPlatforms ].push_back( itemName );
                                            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added wildcard directory include entry \"" + itemName + "\" based on the processing instructions for this dir" );
                                            instructionStorage.fileIncludeList[ KnownPlatforms::AllPlatforms ].push_back( itemName );
                                            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added wildcard file include entry \"" + itemName + "\" based on the processing instructions for this dir" );
                                        }
                                        else
                                        if ( itemIsADir )
                                        {
                                            instructionStorage.dirIncludeList[ KnownPlatforms::AllPlatforms ].push_back( itemName );
                                            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added directory include entry \"" + itemName + "\" based on the processing instructions for this dir" );
                                        }
                                        else
                                        {
                                            instructionStorage.fileIncludeList[ KnownPlatforms::AllPlatforms ].push_back( itemName );
                                            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added file include entry \"" + itemName + "\" based on the processing instructions for this dir" );
                                        }
                                    }
                                    else
                                    {
                                        // Add for the given platform
                                        if ( itemName.HasChar( '*' ) != -1 && itemType.IsNULLOrEmpty() )
                                        {
                                            instructionStorage.dirIncludeList[ platformName ].push_back( itemName );
                                            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added wildcard directory include entry \"" + itemName + "\" for platform " + platformName + " based on the processing instructions for this dir" );
                                            instructionStorage.fileIncludeList[ platformName ].push_back( itemName );
                                            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added wildcard file include entry \"" + itemName + "\" for platform " + platformName + " based on the processing instructions for this dir" );
                                        }
                                        else
                                        {
                                            if ( itemIsADir )
                                            {
                                                instructionStorage.dirIncludeList[ platformName ].push_back( itemName );
                                                GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added directory include entry \"" + itemName + "\" for platform " + platformName + " based on the processing instructions for this dir" );
                                            }
                                            else
                                            {
                                                instructionStorage.fileIncludeList[ platformName ].push_back( itemName );
                                                GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Added file include entry \"" + itemName + "\" for platform " + platformName + " based on the processing instructions for this dir" );
                                            }
                                        }
                                    }
                                }
                            }
                            ++n;
                        }
                        ++p;
                    }
                }

                ++i;
            }
        }
    }
}

/*---------------------------------------------------------------------------*/

bool
AreProcessingInstructionsOnDisk( const CORE::CString& dir )
{GUCEF_TRACE;

    return CORE::FileExists( GetExcludeListPath( dir ) )               ||
           CORE::FileExists( GetLegacyExcludeListPath( dir ) )         ||
           CORE::FileExists( GetProcessingInstructionsPath( dir ) )    ||
           CORE::FileExists( GetLegacyProcessingInstructionsPath( dir ) );
}

/*---------------------------------------------------------------------------*/

const TDirProcessingInstructions*
GetProcessingInstructions( const CProjectInfo& projectInfo                          ,
                           const CORE::CString& dir                                 ,
                           TDirProcessingInstructionsMap& newProcessingInstructions )
{GUCEF_TRACE;

    // See if we have already stored instructions for this directory
    TDirProcessingInstructionsMap::const_iterator i = projectInfo.dirProcessingInstructions.find( dir );
    if ( i != projectInfo.dirProcessingInstructions.end() )
    {
        return &( (*i).second );
    }

    // Perhaps it was newly added but not added to the overall collection yet
    i = newProcessingInstructions.find( dir );
    if ( i != newProcessingInstructions.end() )
    {
        return &( (*i).second );
    }

    // We have nothing for this directory yet, see if we can find instructions on disk
    if ( AreProcessingInstructionsOnDisk( dir ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Located processing instructions for directory \"" + dir + "\"" );

        // See if we can load instructions for this directory
        TDirProcessingInstructions& instructions = newProcessingInstructions[ dir ];

        // Load the simple exclude list and put the excludes in the correct list
        TStringVector simpleExcludeList = GetExcludeList( dir );
        TStringVector::iterator n = simpleExcludeList.begin();
        while ( n != simpleExcludeList.end() )
        {
            CORE::CString& entry = (*n);
            if ( !entry.IsNULLOrEmpty() )
            {
                if ( entry.HasChar( '*' ) != -1 )
                {
                    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Determined that the simple exclude list wildcard item \"" + entry + "\" is a directory" );
                    instructions.dirExcludeList[ KnownPlatforms::AllPlatforms ].push_back( entry );
                    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Determined that the simple exclude list wildcard item \"" + entry + "\" is a file" );
                    instructions.fileExcludeList[ KnownPlatforms::AllPlatforms ].push_back( entry );
                }
                else
                if ( IsProcessingInstructionsItemADir( dir, entry ) )
                {
                    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Determined that the simple exclude list item \"" + entry + "\" is a directory" );
                    instructions.dirExcludeList[ KnownPlatforms::AllPlatforms ].push_back( entry );
                }
                else
                {
                    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Determined that the simple exclude list item \"" + entry + "\" is a file" );
                    instructions.fileExcludeList[ KnownPlatforms::AllPlatforms ].push_back( entry );
                }
            }
            ++n;
        }

        // Now process the more fancy processing instructions
        if ( GetProcessingInstructions( dir, instructions.processingInstructions ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Parsing advanced processing instructions for directory \"" + dir + "\"" );
            ParseProcessingInstructions( projectInfo, dir, instructions );
        }
        return &instructions;
    }

    return GUCEF_NULL;
}

/*---------------------------------------------------------------------------*/

const TDirProcessingInstructions*
GetProcessingInstructions( const CProjectInfo& projectInfo ,
                           const CORE::CString& dir        )
{GUCEF_TRACE;

    TDirProcessingInstructionsMap::const_iterator i = projectInfo.dirProcessingInstructions.find( dir );
    if ( i != projectInfo.dirProcessingInstructions.end() )
    {
        return &( (*i).second );
    }
    return GUCEF_NULL;
}

/*---------------------------------------------------------------------------*/

void
LoadAllProcessingInstructions( const CProjectInfo& projectInfo                          ,
                               const CORE::CString& rootDir                             ,
                               TDirProcessingInstructionsMap& newProcessingInstructions )
{GUCEF_TRACE;

    // Load instructions for the root dir itself
    const TDirProcessingInstructions* dirInstructions = GetProcessingInstructions( projectInfo, rootDir, newProcessingInstructions );

    // Recurse through sub-dirs to find more instructions
    CORE::SDI_Data* sdiData = CORE::DI_First_Dir_Entry( rootDir.C_String() );
    if ( GUCEF_NULL != sdiData )
    {
        do
        {
            // make sure we are dealing with a directory
            if ( 0 == DI_Is_It_A_File( sdiData ) )
            {
                CORE::CString dirName = DI_Name( sdiData );
                if ( ( dirName != "." ) && ( dirName != ".." ) )
                {
                    CORE::CString subRoot = rootDir;
                    CORE::AppendToPath( subRoot, dirName );

                    // Optimization: Check to see if the sub-dir is excluded
                    // If so then we don't even look for processing instructions in said sub-dir
                    // Note that this optimization can only be applied for dirs that are excluded on all platforms
                    bool skipSubDir = false;
                    if ( IsStringInList( projectInfo.globalDirExcludeList, true, dirName, true ) )
                    {
                        skipSubDir = true;
                        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Skipping the search for processing instructions, based on global dir exclude list, for dir \"" + subRoot + "\"" );
                    }
                    else
                    if ( GUCEF_NULL != dirInstructions )
                    {
                        TStringVectorMap::const_iterator i = dirInstructions->dirExcludeList.find( KnownPlatforms::AllPlatforms );
                        if ( i != dirInstructions->dirExcludeList.end() )
                        {
                            skipSubDir = IsStringInList( (*i).second, true, dirName, true );
                            if ( skipSubDir )
                            {
                                GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Skipping the search for processing instructions, based on already located processing instructions, for dir \"" + subRoot + "\"" );
                            }
                        }
                    }

                    if ( !skipSubDir )
                    {
                        // Recurse into sub-dir
                        LoadAllProcessingInstructions( projectInfo, subRoot, newProcessingInstructions );
                    }
                }
            }
        }
        while ( 0 != DI_Next_Dir_Entry( sdiData ) );
        DI_Cleanup( sdiData );
    }
}

/*---------------------------------------------------------------------------*/

void
ExcludeOrIncludeDirEntriesAsSpecifiedForDir( const CProjectInfo& projectInfo                          ,
                                             const CORE::CString& dir                                 ,
                                             const CORE::CString& platform                            ,
                                             bool applyPlatformChangesOnly                            ,
                                             TStringSet& allEntries                                   ,
                                             TDirProcessingInstructionsMap& newProcessingInstructions )
{GUCEF_TRACE;

    // Fetch processing instructions from directory
    const TDirProcessingInstructions* instructionStorage = GetProcessingInstructions( projectInfo, dir, newProcessingInstructions );

    // Perform processing of global dir excludes
    TStringVector::const_iterator n = projectInfo.globalDirExcludeList.begin();
    while ( n != projectInfo.globalDirExcludeList.end() )
    {
        if ( RemoveString( allEntries, (*n) ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Excluded the dir \"" + (*n) + "\" based on the global dir exclude list" );
        }
        ++n;
    }

    if ( GUCEF_NULL != instructionStorage )
    {
        // Carry out the process using the fetched instructions
        ExcludeOrIncludeDirEntriesAsSpecifiedForDir( dir, *instructionStorage, platform, applyPlatformChangesOnly, allEntries );
    }
}

/*---------------------------------------------------------------------------*/

void
ExcludeFileEntriesAsSpecifiedForDir( const CProjectInfo& projectInfo                          ,
                                     const CORE::CString& dir                                 ,
                                     const CORE::CString& platform                            ,
                                     bool applyPlatformChangesOnly                            ,
                                     TStringSet& allEntries                                   ,
                                     TDirProcessingInstructionsMap& newProcessingInstructions )
{GUCEF_TRACE;

    // Fetch processing instructions from directory
    const TDirProcessingInstructions* instructionStorage = GetProcessingInstructions( projectInfo, dir, newProcessingInstructions );

    if ( GUCEF_NULL != instructionStorage )
    {
        // Carry out the process using the fetched instructions
        ExcludeFileEntriesAsSpecifiedForDir( *instructionStorage, platform, applyPlatformChangesOnly, allEntries );
    }
}

/*---------------------------------------------------------------------------*/

void
IncludeFileEntriesAsSpecifiedForDir( const CProjectInfo& projectInfo                          ,
                                     const CORE::CString& dir                                 ,
                                     const CORE::CString& platform                            ,
                                     const CORE::CString& currentPath                         ,
                                     bool applyPlatformChangesOnly                            ,
                                     TStringSetMap& allEntries                                ,
                                     const TStringVector& fileTypes                           ,
                                     TDirProcessingInstructionsMap& newProcessingInstructions )
{GUCEF_TRACE;

    // Fetch processing instructions from directory
    const TDirProcessingInstructions* instructionStorage = GetProcessingInstructions( projectInfo, dir, newProcessingInstructions );

    if ( GUCEF_NULL != instructionStorage )
    {
        // Carry out the process using the fetched instructions
        IncludeFileEntriesAsSpecifiedForDir( *instructionStorage      ,
                                             platform                 ,
                                             currentPath              ,
                                             applyPlatformChangesOnly ,
                                             allEntries               ,
                                             fileTypes                );
    }
}

/*---------------------------------------------------------------------------*/

void
ExcludeOrIncludeDirEntriesAsSpecifiedForDir( const CProjectInfo& projectInfo                          ,
                                             const CORE::CString& dir                                 ,
                                             TStringSet& allEntries                                   ,
                                             TDirProcessingInstructionsMap& newProcessingInstructions )
{GUCEF_TRACE;

    ExcludeOrIncludeDirEntriesAsSpecifiedForDir( projectInfo               ,
                                                 dir                       ,
                                                 CORE::CString::Empty      ,
                                                 false                     ,
                                                 allEntries                ,
                                                 newProcessingInstructions );
}

/*---------------------------------------------------------------------------*/

void
ExcludeFileEntriesAsSpecifiedForDir( const CProjectInfo& projectInfo                          ,
                                     const CORE::CString& dir                                 ,
                                     TStringSet& allEntries                                   ,
                                     TDirProcessingInstructionsMap& newProcessingInstructions )
{GUCEF_TRACE;

    ExcludeFileEntriesAsSpecifiedForDir( projectInfo               ,
                                         dir                       ,
                                         CORE::CString::Empty      ,
                                         false                     ,
                                         allEntries                ,
                                         newProcessingInstructions );
}

/*---------------------------------------------------------------------------*/

void
IncludeFileEntriesAsSpecifiedForDir( const CProjectInfo& projectInfo                          ,
                                     const CORE::CString& dir                                 ,
                                     TStringSetMap& allEntries                                ,
                                     const TStringVector& fileTypes                           ,
                                     const CORE::CString& currentPath                         ,
                                     TDirProcessingInstructionsMap& newProcessingInstructions )
{GUCEF_TRACE;

    IncludeFileEntriesAsSpecifiedForDir( projectInfo               ,
                                         dir                       ,
                                         CORE::CString::Empty      ,
                                         currentPath               ,
                                         false                     ,
                                         allEntries                ,
                                         fileTypes                 ,
                                         newProcessingInstructions );
}

/*-------------------------------------------------------------------------*/

void
PopulateFileListFromDir( const CProjectInfo& projectInfo ,
                         const CORE::CString& path       ,
                         const TStringVector& fileTypes  ,
                         TStringSet& fileList            ,
                         const CORE::CString& platform   )
{GUCEF_TRACE;

    if ( platform.IsNULLOrEmpty() || platform == KnownPlatforms::AllPlatforms )
    {
        // current dir cannot be a platform dir
        if ( IsDirAPlatformDir( projectInfo, path, true ) )
            return;
    }
    else
    {
        // current dir must be a dir which is considered to be a platform dir
        // for the platform specified
        if ( !IsDirAPlatformDirForPlatform( projectInfo, path, platform, true ) )
            return;
    }

    CORE::CFileSystemIterator fsIterator;
    if ( fsIterator.FindFirst( path ) )
    {
        do
        {
            if ( fsIterator.IsAFile() )
            {
                CORE::CString filename = fsIterator.GetResourceName();
                CORE::CString fileExt = CORE::ExtractFileExtention( filename );
                if ( IsStringInList( fileTypes, false, fileExt ) )
                {
                    fileList.insert( filename );
                }
            }
        }
        while ( fsIterator.FindNext() );
    }
}

/*---------------------------------------------------------------------------*/

void
PopulateDirListFromDir( const CProjectInfo& projectInfo ,
                        const CORE::CString& path       ,
                        TStringSet& dirList             ,
                        const CORE::CString& platform   ,
                        bool excludeGenericDirs         )
{GUCEF_TRACE;

    if ( ( platform.IsNULLOrEmpty() || platform == KnownPlatforms::AllPlatforms ) || !excludeGenericDirs )
    {
        // Get a list of all platform dirs

        CORE::CStringSet platformsDirs;
        projectInfo.GetKnownPlatformDirs( platformsDirs );

        // Go through the dir adding dirs which qualify
        CORE::CFileSystemIterator fsIterator;
        if ( fsIterator.FindFirst( path ) )
        {
            do
            {
                if ( fsIterator.IsADirectory() )
                {
                    // Add the dir if it is a real dir and if its not a platform dir
                    CORE::CString dirName = fsIterator.GetResourceName();
                    if ( ( dirName != "." ) && ( dirName != ".." )               &&
                         ( platformsDirs.find( dirName ) == platformsDirs.end() ) )
                    {
                        dirList.insert( dirName );
                    }
                }
            }
            while ( fsIterator.FindNext() );
        }
    }

    if ( !platform.IsNULLOrEmpty() && platform != KnownPlatforms::AllPlatforms )
    {
        // We are looking for dirs for the given platform

        CORE::CStringMapSet platformsDirMap;
        projectInfo.GetKnownPlatformDirsPerPlatform( platformsDirMap );

        CORE::CStringMapSet::const_iterator i = platformsDirMap.find( platform );
        if ( i != platformsDirMap.end() )
        {
            const CORE::CStringSet& dirsForPlatform = (*i).second;

            // Check each dir to see if it exists
            CORE::CFileSystemIterator fsIterator;
            if ( fsIterator.FindFirst( path ) )
            {
                do
                {
                    if ( fsIterator.IsADirectory() )
                    {
                        // Add the dir if it is a real dir and if its a platform dir for
                        // the specified platform
                        CORE::CString dirName = fsIterator.GetResourceName();
                        if ( ( dirName != "." ) && ( dirName != ".." )                               &&
                             ( dirsForPlatform.find( dirName.Lowercase() ) != dirsForPlatform.end() ) )
                        {
                            dirList.insert( dirName );
                        }
                    }
                }
                while ( fsIterator.FindNext() );
            }
        }
    }
}

/*---------------------------------------------------------------------------*/

void
GetListOfAllModuleDirs( CModuleInfoPtr& moduleInfo   ,
                        TStringSet& moduleDirs       ,
                        bool relativePaths           ,
                        const CORE::CString& rootDir )
{GUCEF_TRACE;

    TStringSetMap::const_iterator i = moduleInfo->GetIncludeDirs().begin();
    while ( i != moduleInfo->GetIncludeDirs().end() )
    {
        if ( relativePaths )
        {
            moduleDirs.insert( (*i).first );
        }
        else
        {
            CORE::CString fullPath = rootDir;
            CORE::AppendToPath( fullPath, (*i).first );

            moduleDirs.insert( fullPath );
        }
        ++i;
    }
    i = moduleInfo->GetSourceDirs().begin();
    while ( i != moduleInfo->GetSourceDirs().end() )
    {
        if ( relativePaths )
        {
            moduleDirs.insert( (*i).first );
        }
        else
        {
            CORE::CString fullPath = rootDir;
            CORE::AppendToPath( fullPath, (*i).first );

            moduleDirs.insert( fullPath );
        }
        ++i;
    }
}

/*---------------------------------------------------------------------------*/

void
GetListOfAllModuleDirs( CModuleInfoEntryPtr& moduleInfoEntry ,
                        TStringSet& moduleDirs               ,
                        bool relativePaths                   ,
                        const CORE::CString& platform        )
{GUCEF_TRACE;

    TModuleInfoPtrMap::const_iterator i = moduleInfoEntry->GetModulesPerPlatform().find( platform );
    if ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        CModuleInfoPtr moduleInfo = (*i).second;
        GetListOfAllModuleDirs( moduleInfo                                        ,
                                moduleDirs                                        ,
                                relativePaths                                     ,
                                moduleInfoEntry->GetAbsolutePathToModuleRootDir() );
    }
}

/*---------------------------------------------------------------------------*/

void
GetListOfAllModuleDirs( const CProjectInfo& projectInfo      ,
                        CModuleInfoEntryPtr& moduleInfoEntry ,
                        TStringSet& moduleDirs               ,
                        bool relativePaths                   )
{GUCEF_TRACE;

    // Add generic dirs
    GetListOfAllModuleDirs( moduleInfoEntry              ,
                            moduleDirs                   ,
                            relativePaths                ,
                            KnownPlatforms::AllPlatforms );

    // Add all platform dirs
    CORE::CStringSet platforms;
    projectInfo.GetKnownPlatformDirs( platforms );

    CORE::CStringSet::const_iterator i = platforms.begin();
    while ( i != platforms.end() )
    {
        GetListOfAllModuleDirs( moduleInfoEntry ,
                                moduleDirs      ,
                                relativePaths   ,
                                (*i)            );
        ++i;
    }
}

/*---------------------------------------------------------------------------*/

TStringVector
CMakeParseFileLines( const CORE::CString& fileSuffix )
{GUCEF_TRACE;

    CORE::CString testStr = fileSuffix.ReplaceChar( '\r', '\n' );
    testStr = testStr.CompactRepeatingChar( '\n' );
    return testStr.ParseElements( '\n', false );
}

/*---------------------------------------------------------------------------*/

TStringSet
CMakeParseIncludeDirs( const CORE::CString& fileSuffix )
{GUCEF_TRACE;

    TStringSet includeDirs;

    TStringVector suffixFileLines = CMakeParseFileLines( fileSuffix );
    TStringVector::iterator i = suffixFileLines.begin();
    while ( i != suffixFileLines.end() )
    {
        CORE::CString testStr = (*i).Lowercase();
        CORE::Int32 subStrIdx = testStr.HasSubstr( "include_directories(", true );
        CORE::Int32 commentCharIdx = testStr.HasChar( '#', true );

        // Is this function call commented out?
        if ( commentCharIdx > -1 && commentCharIdx < subStrIdx )
        {
            // Then ignore it
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Found include_directories function in suffix file but it is commented out, ignoring it" );
            ++i;
            continue;
        }

        // Does this line have the function call we are looking for?
        if ( subStrIdx >= 0 )
        {
            // It does, parse the parameters
            CORE::CString dependenciesStr = (*i).SubstrToChar( ')', (CORE::UInt32)subStrIdx+20, true );
            dependenciesStr = dependenciesStr.CompactRepeatingChar( ' ' );
            dependenciesStr = dependenciesStr.Trim( true );
            dependenciesStr = dependenciesStr.Trim( false );
            TStringVector elements = dependenciesStr.ParseElements( ' ' );
            if ( !elements.empty() )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Found " + CORE::ToString( elements.size() ) + " include dirs in suffix file" );
            }

            // Add this collection to the list of all include dirs we found
            TStringVector::iterator n = elements.begin();
            while ( n != elements.end() )
            {
                includeDirs.insert( (*n) );
                ++n;
            }
        }
        ++i;
    }
    return includeDirs;
}

/*---------------------------------------------------------------------------*/

void
CMakeParseSuffixFile( CModuleInfo& moduleInfo, const CORE::CString& cmakeListSuffixFileContent )
{GUCEF_TRACE;

    TStringVector suffixFileLines = CMakeParseFileLines( cmakeListSuffixFileContent );
    TStringVector::iterator i = suffixFileLines.begin();
    while ( i != suffixFileLines.end() )
    {
        CORE::CString testStr = (*i).Lowercase();
        CORE::Int32 subStrIdx = testStr.HasSubstr( "target_link_libraries(", true );
        CORE::Int32 commentCharIdx = testStr.HasChar( '#', true );

        // Is this function call commented out?
        if ( commentCharIdx > -1 && commentCharIdx < subStrIdx )
        {
            // Then ignore it
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Found target_link_libraries function in suffix file but it is commented out, ignoring it" );
            ++i;
            continue;
        }

        // Does this line have the function call we are looking for?
        if ( subStrIdx >= 0 )
        {
            // It does, parse the parameters
            CORE::CString dependenciesStr = (*i).SubstrToChar( ')', (CORE::UInt32)subStrIdx+22, true );
            dependenciesStr = dependenciesStr.CompactRepeatingChar( ' ' );
            dependenciesStr = dependenciesStr.Trim( true );
            dependenciesStr = dependenciesStr.Trim( false );
            TStringVector elements = dependenciesStr.ParseElements( ' ' );
            if ( !elements.empty() )
            {
                // the first element is the name of the module, we don't need it
                elements.erase( elements.begin() );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Found " + CORE::ToString( elements.size() ) + " libraries to link to in suffix file" );
            }

            // Add this collection to the list of all linked libraries we found
            TStringVector::iterator n = elements.begin();
            while ( n != elements.end() )
            {
                CLinkedLibrarySettingsPtr linkedLibrary;
                if ( moduleInfo.linkerSettings.TryGetLinkedLibrary( (*n), linkedLibrary, true ) )
                    linkedLibrary->SetModuleType( MODULETYPE_UNDEFINED );
                ++n;
            }
        }
        ++i;
    }
}

/*---------------------------------------------------------------------------*/

TStringSet
CMakeParseDependencies( const CORE::CString& fileSuffix ,
                        CORE::CString& moduleName       )
{GUCEF_TRACE;

    TStringSet dependencies;

    TStringVector suffixFileLines = CMakeParseFileLines( fileSuffix );
    TStringVector::iterator i = suffixFileLines.begin();
    while ( i != suffixFileLines.end() )
    {
        CORE::CString testStr = (*i).Lowercase();
        CORE::Int32 subStrIdx = testStr.HasSubstr( "add_dependencies(", true );
        CORE::Int32 commentCharIdx = testStr.HasChar( '#', true );

        // Is this function call commented out?
        if ( commentCharIdx > -1 && commentCharIdx < subStrIdx )
        {
            // Then ignore it
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Found add_dependencies function in suffix file but it is commented out, ignoring it" );
            ++i;
            continue;
        }

        // Does this line have the function call we are looking for?
        if ( subStrIdx >= 0 )
        {
            // It does, parse the parameters
            CORE::CString dependenciesStr = (*i).SubstrToChar( ')', (CORE::UInt32)subStrIdx+17, true );
            dependenciesStr = dependenciesStr.CompactRepeatingChar( ' ' );
            dependenciesStr = dependenciesStr.Trim( true );
            dependenciesStr = dependenciesStr.Trim( false );
            TStringVector elements = dependenciesStr.ParseElements( ' ' );
            if ( !elements.empty() )
            {
                moduleName = *(elements.begin());
                elements.erase( elements.begin() );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Found " + CORE::ToString( elements.size() ) + " dependencies in suffix file" );
            }

            // Add this collection to the list of all dependencies we found
            TStringVector::iterator n = elements.begin();
            while ( n != elements.end() )
            {
                dependencies.insert( (*n) );
                ++n;
            }
        }
        ++i;
    }
    return dependencies;
}

/*---------------------------------------------------------------------------*/

bool
CMakeParseModuleProperties( const CORE::CString& fileSuffix ,
                            CORE::CString& moduleName       ,
                            bool& isExecutable              )
{GUCEF_TRACE;

    CORE::CString testStr = fileSuffix.Lowercase();
    CORE::Int32 subStrIdx = testStr.HasSubstr( "add_library(", true );
    if ( subStrIdx >= 0 )
    {
        isExecutable = false;

        CORE::CString dependenciesStr = fileSuffix.SubstrToChar( ')', (CORE::UInt32)subStrIdx+12, true );
        dependenciesStr = dependenciesStr.CompactRepeatingChar( ' ' );
        dependenciesStr = dependenciesStr.Trim( true );
        dependenciesStr = dependenciesStr.Trim( false );
        TStringVector elements = dependenciesStr.ParseElements( ' ' );
        if ( !elements.empty() )
        {
            moduleName = *(elements.begin());
            return true;
        }

        // Malformed file!
        return false;
    }
    else
    {
        subStrIdx = testStr.HasSubstr( "add_executable(", true );
        if ( subStrIdx >= 0 )
        {
            isExecutable = true;

            CORE::CString dependenciesStr = fileSuffix.SubstrToChar( ')', (CORE::UInt32)subStrIdx+15, true );
            dependenciesStr = dependenciesStr.CompactRepeatingChar( ' ' );
            dependenciesStr = dependenciesStr.Trim( true );
            dependenciesStr = dependenciesStr.Trim( false );
            TStringVector elements = dependenciesStr.ParseElements( ' ' );
            if ( !elements.empty() )
            {
                moduleName = *(elements.begin());
                return true;
            }

            // Malformed file!
            return false;
        }
    }

    return false;
}

/*---------------------------------------------------------------------------*/

/**
 *  Takes the CPU architectures for which the exclude list has the file or dir out of the given ones
 */
void
RemoveCpusExcludedForItem( const TCpuSelectionMapMap& excludeList ,
                           const CORE::CString& platform          ,
                           const CORE::CString& name              ,
                           CCpuSelection& cpus                    )
{GUCEF_TRACE;

    TCpuSelectionMapMap::const_iterator i = excludeList.find( platform );
    if ( i == excludeList.end() )
        return;

    TCpuSelectionMap::const_iterator n = (*i).second.begin();
    while ( n != (*i).second.end() )
    {
        const CORE::CString& pattern = (*n).first;
        if ( name == pattern || ( pattern.HasChar( '*', true ) >= 0 && name.WildcardEquals( pattern, '*', true ) ) )
        {
            cpus.Remove( (*n).second );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Excluded \"" << name << "\" for CPU " << (*n).second.ToString() << " based on the exclude list for this dir" );
        }
        ++n;
    }
}

/*---------------------------------------------------------------------------*/

/**
 *  Takes the CPU architectures for which the instructions of a dir exclude a file or sub dir of it out of the given ones
 */
void
RemoveCpusExcludedByInstructions( const TDirProcessingInstructions* instructions ,
                                  bool isADir                                    ,
                                  const CORE::CString& platform                  ,
                                  bool applyOnlyPlatformInstructions             ,
                                  const CORE::CString& name                      ,
                                  CCpuSelection& cpus                            )
{GUCEF_TRACE;

    if ( GUCEF_NULL == instructions )
        return;

    const TCpuSelectionMapMap& excludeList = isADir ? instructions->dirCpuExcludeList : instructions->fileCpuExcludeList;
    if ( !applyOnlyPlatformInstructions )
        RemoveCpusExcludedForItem( excludeList, KnownPlatforms::AllPlatforms, name, cpus );
    if ( !platform.IsNULLOrEmpty() && platform != KnownPlatforms::AllPlatforms )
        RemoveCpusExcludedForItem( excludeList, platform, name, cpus );
}

/*---------------------------------------------------------------------------*/

void
IncludeFilesForCpus( const TCpuSelectionMapMap& includeList ,
                     const CORE::CString& platform          ,
                     const CORE::CString& currentPath       ,
                     const TStringVector& fileTypes         ,
                     TStringSetMap& files                   ,
                     TCpuSelectionMapMap& fileCpus          )
{GUCEF_TRACE;

    TCpuSelectionMapMap::const_iterator i = includeList.find( platform );
    if ( i == includeList.end() )
        return;

    TCpuSelectionMap::const_iterator n = (*i).second.begin();
    while ( n != (*i).second.end() )
    {
        if ( IsIncludedFileOfType( (*n).first, fileTypes ) )
        {
            CORE::CString path;
            CORE::CString filename;
            GetPathOfIncludedFile( (*n).first, currentPath, path, filename );
            AddFileForCpus( files, fileCpus, path, filename, (*n).second );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Included the file \"" << filename << "\" for CPU " << (*n).second.ToString() << " based on the include list for this dir using path " << path );
        }
        ++n;
    }
}

/*---------------------------------------------------------------------------*/

void
FindSubDirsWithFileTypes( const CProjectInfo& projectInfo                          ,
                          TStringSetMap& fileMap                                   ,
                          const TStringVector& fileTypes                           ,
                          const CORE::CString& platform                            ,
                          bool applyOnlyPlatformInstructions                       ,
                          const CORE::CString& curRootDir                          ,
                          const CORE::CString& curRootDirSeg                       ,
                          TDirProcessingInstructionsMap& newProcessingInstructions ,
                          bool processSubDirsUnderCurRootDir                       ,
                          TCpuSelectionMapMap* fileCpus = GUCEF_NULL               ,
                          const CCpuSelection& dirCpus = CCpuSelection()           )
{GUCEF_TRACE;

    // fileCpus gets the CPU architectures the found files are for, dirCpus are the ones the current dir is for. Without
    // fileCpus the CPU specific instructions are not considered, which is for files that are not compiled: headers
    const TDirProcessingInstructions* instructions = GUCEF_NULL;
    if ( GUCEF_NULL != fileCpus )
        instructions = GetProcessingInstructions( projectInfo, curRootDir, newProcessingInstructions );

    TStringSet fileList;
    PopulateFileListFromDir( projectInfo, curRootDir, fileTypes, fileList, platform );

    // Now we add/subtract files based on generator instructions
    ExcludeFileEntriesAsSpecifiedForDir( projectInfo                   ,
                                         curRootDir                    ,
                                         platform                      ,
                                         applyOnlyPlatformInstructions ,
                                         fileList                      ,
                                         newProcessingInstructions     );
    TStringSetMap includedFiles;
    IncludeFileEntriesAsSpecifiedForDir( projectInfo                                      ,
                                         curRootDir                                       ,
                                         platform                                         ,
                                         curRootDirSeg                                    ,
                                         applyOnlyPlatformInstructions                    ,
                                         GUCEF_NULL == fileCpus ? fileMap : includedFiles ,
                                         fileTypes                                        ,
                                         newProcessingInstructions                        );

    if ( GUCEF_NULL != fileCpus )
    {
        MergeFilesForCpus( fileMap, *fileCpus, includedFiles, TCpuSelectionMapMap(), true );
        if ( GUCEF_NULL != instructions )
        {
            if ( !applyOnlyPlatformInstructions )
                IncludeFilesForCpus( instructions->fileCpuIncludeList, KnownPlatforms::AllPlatforms, curRootDirSeg, fileTypes, fileMap, *fileCpus );
            if ( !platform.IsNULLOrEmpty() && platform != KnownPlatforms::AllPlatforms )
                IncludeFilesForCpus( instructions->fileCpuIncludeList, platform, curRootDirSeg, fileTypes, fileMap, *fileCpus );
        }

        TStringSet::const_iterator f = fileList.begin();
        while ( f != fileList.end() )
        {
            CCpuSelection cpus( dirCpus );
            RemoveCpusExcludedByInstructions( instructions, false, platform, applyOnlyPlatformInstructions, (*f), cpus );
            AddFileForCpus( fileMap, *fileCpus, curRootDirSeg, (*f), cpus );
            ++f;
        }
    }
    else
    if ( fileList.size() > 0 )
    {
        // found files in the current root
        TStringSetMap::iterator i = fileMap.find( curRootDirSeg );
        if ( i == fileMap.end() )
        {
            if ( !fileMap.insert( std::pair< CORE::CString, TStringSet >( curRootDirSeg, fileList ) ).second )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Failed to add files to the file map for subdir \"" + curRootDirSeg + "\"" );
            }
        }
        else
        {
            // We already have a list of files for this dir,.. merge
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Subdir \"" + curRootDirSeg + "\" already has files defined that "
                     "should be used for the module, this list of files will be merged with files we automatically locate in the same dir" );

            MergeStringSet( (*i).second, fileList, true );
        }
    }

    if ( processSubDirsUnderCurRootDir )
    {
        // Get a list of sub-dirs
        TStringSet dirList;
        PopulateDirListFromDir( projectInfo, curRootDir, dirList, platform, false );

        // Now we add/subtract dirs based on generator instructions
        ExcludeOrIncludeDirEntriesAsSpecifiedForDir( projectInfo                   ,
                                                     curRootDir                    ,
                                                     platform                      ,
                                                     applyOnlyPlatformInstructions ,
                                                     dirList                       ,
                                                     newProcessingInstructions     );

        TStringSet::iterator i = dirList.begin();
        while ( i != dirList.end() )
        {
            CORE::CString subDir = CORE::CombinePath( curRootDir, (*i) );

            // Do not recurse into other module dirs, nor into the dirs of fetched packages
            if ( !IsDirAModuleDir( subDir ) && !CORE::FileExists( CORE::CombinePath( subDir, CPackageManager::FeedMarkerFileName ) ) )
            {
                CORE::CString subDirSeg = curRootDirSeg;
                subDirSeg = CORE::CombinePath( subDirSeg, (*i) );
                subDirSeg = subDirSeg.ReplaceChar( '\\', '/' );

                CCpuSelection subDirCpus( dirCpus );
                RemoveCpusExcludedByInstructions( instructions, true, platform, applyOnlyPlatformInstructions, (*i), subDirCpus );

                FindSubDirsWithFileTypes( projectInfo                   ,
                                          fileMap                       ,
                                          fileTypes                     ,
                                          platform                      ,
                                          applyOnlyPlatformInstructions ,
                                          subDir                        ,
                                          subDirSeg                     ,
                                          newProcessingInstructions     ,
                                          processSubDirsUnderCurRootDir ,
                                          fileCpus                      ,
                                          subDirCpus                    );
            }
            ++i;
        }
    }
}

/*---------------------------------------------------------------------------*/

bool
IsIncludeDirSearchPathExcludedByInstructions( const CProjectInfo& projectInfo                          ,
                                              const CORE::CString& instructionsDir                     ,
                                              const CORE::CString& itemName                            ,
                                              const CORE::CString& platform                            ,
                                              TDirProcessingInstructionsMap& newProcessingInstructions )
{GUCEF_TRACE;

    const TDirProcessingInstructions* instructions = GetProcessingInstructions( projectInfo, instructionsDir, newProcessingInstructions );
    if ( GUCEF_NULL == instructions )
        return false;

    // Check both the entries specific to the given platform and those which apply to all platforms
    TStringVectorMap::const_iterator i = instructions->includeDirExcludeList.begin();
    while ( i != instructions->includeDirExcludeList.end() )
    {
        const CORE::CString& instructionsPlatform = (*i).first;
        if ( instructionsPlatform == KnownPlatforms::AllPlatforms || instructionsPlatform.Equals( platform, false ) )
        {
            const TStringVector& entries = (*i).second;
            TStringVector::const_iterator n = entries.begin();
            while ( n != entries.end() )
            {
                if ( (*n).Equals( itemName, false ) )
                    return true;
                ++n;
            }
        }
        ++i;
    }
    return false;
}

/*---------------------------------------------------------------------------*/

void
ApplyIncludeDirSearchPathExclusions( const CProjectInfo& projectInfo                          ,
                                     CModuleInfoEntryPtr& moduleInfoEntry                     ,
                                     TDirProcessingInstructionsMap& newProcessingInstructions )
{GUCEF_TRACE;

    const CORE::CString& moduleRootDir = moduleInfoEntry->GetAbsolutePathToModuleRootDir();

    TModuleInfoPtrMap::const_iterator m = moduleInfoEntry->GetModulesPerPlatform().begin();
    while ( m != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        const CORE::CString& platform = (*m).first;
        CModuleInfoPtr moduleInfo = (*m).second;

        TStringSetMap::const_iterator d = moduleInfo->GetIncludeDirs().begin();
        while ( d != moduleInfo->GetIncludeDirs().end() )
        {
            const CORE::CString& relIncludeDir = (*d).first;
            CORE::CString absIncludeDir = relIncludeDir.IsNULLOrEmpty() ? moduleRootDir : CORE::CombinePath( moduleRootDir, relIncludeDir );

            // The dir can be referred to as "." by instructions in the dir itself or by name by instructions in its parent dir
            bool isExcluded = IsIncludeDirSearchPathExcludedByInstructions( projectInfo, absIncludeDir, ".", platform, newProcessingInstructions );
            if ( !isExcluded && !relIncludeDir.IsNULLOrEmpty() )
            {
                isExcluded = IsIncludeDirSearchPathExcludedByInstructions( projectInfo                            ,
                                                                           CORE::StripLastSubDir( absIncludeDir ) ,
                                                                           CORE::LastSubDir( absIncludeDir )      ,
                                                                           platform                               ,
                                                                           newProcessingInstructions              );
            }

            if ( isExcluded )
            {
                moduleInfo->ExcludeIncludeDirFromSearchPaths( relIncludeDir );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Include dir \"" + relIncludeDir + "\" of module " + moduleInfo->name + " will not be used as an include search path per the processing instructions" );
            }
            ++d;
        }
        ++m;
    }
}

/*---------------------------------------------------------------------------*/

void
FillHeaderSubDirIncludes( const CProjectInfo& projectInfo      ,
                          CModuleInfoEntryPtr& moduleInfoEntry ,
                          const CORE::CString& platform        ,
                          const TStringSetMap& exclusions      )
{GUCEF_TRACE;

    TModuleInfoPtrMap::const_iterator n = moduleInfoEntry->GetModulesPerPlatform().find( platform );
    if ( n != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        CModuleInfoPtr moduleInfo = (*n).second;

        if ( MODULETYPE_HEADER_INCLUDE_LOCATION == moduleInfo->moduleType )
        {
            // the very notion of a header include location is that it is a location
            // as such we include the root dir as a include dir
            moduleInfo->AddIncludeFiles( CORE::CString::Empty, CORE::CString::EmptyStringSet );
        }
        
        if ( !moduleInfo->hasConsiderSubDirs || ( moduleInfo->hasConsiderSubDirs && moduleInfo->considerSubDirs ) )
        {
            TStringSetMap newDirs;
            TStringSetMap::const_iterator d = moduleInfo->GetIncludeDirs().begin();
            while ( d != moduleInfo->GetIncludeDirs().end() )
            {
                const CORE::CString fullDir = (*d).first;
                TStringVector elements = fullDir.ParseElements( '/', false );
                if ( elements.size() > 1 )
                {
                    CORE::CString segments;
                    TStringVector::iterator s = elements.begin();
                    while ( s != elements.end() )
                    {
                        if ( segments.IsNULLOrEmpty() )
                            segments = (*s);
                        else
                            segments += '/' + (*s);

                        if ( exclusions.find( segments ) == exclusions.end() )
                            newDirs[ segments ];
                        ++s;
                    }
                }
                ++d;
            }
            if ( !newDirs.empty() )
                moduleInfo->AddIncludeFiles( newDirs );
        }
    }
}

/*---------------------------------------------------------------------------*/

void
FillHeaderSubDirIncludes( const CProjectInfo& projectInfo      ,
                          CModuleInfoEntryPtr& moduleInfoEntry )
{GUCEF_TRACE;

    TModuleInfoPtrMap::const_iterator n = moduleInfoEntry->GetModulesPerPlatform().find( KnownPlatforms::AllPlatforms );
    if ( n != moduleInfoEntry->GetModulesPerPlatform().end() )
    {
        TStringSetMap dummy;
        FillHeaderSubDirIncludes( projectInfo                  ,
                                  moduleInfoEntry              ,
                                  KnownPlatforms::AllPlatforms ,
                                  dummy                        );

        CModuleInfoPtr allPlatformsModuleInfo = (*n).second;
        TModuleInfoPtrMap::const_iterator m = moduleInfoEntry->GetModulesPerPlatform().begin();
        while ( m != moduleInfoEntry->GetModulesPerPlatform().end() )
        {
            if ( !(*m).first.IsNULLOrEmpty() && (*m).first != KnownPlatforms::AllPlatforms )
            {
                FillHeaderSubDirIncludes( projectInfo                         ,
                                          moduleInfoEntry                     ,
                                          (*m).first                          ,
                                          allPlatformsModuleInfo->GetIncludeDirs() );
            }
            ++m;
        }
    }
}

/*---------------------------------------------------------------------------*/

void
FindSubDirsWithHeaders( const CProjectInfo& projectInfo                          ,
                        CModuleInfoEntryPtr& moduleInfoEntry                     ,
                        const CORE::CString& platform                            ,
                        TDirProcessingInstructionsMap& newProcessingInstructions ,
                        bool processSubDirsUnderCurRootDir                       )
{GUCEF_TRACE;

    TStringSetMap fileMap;
    FindSubDirsWithFileTypes( projectInfo                                       ,
                              fileMap                                           ,
                              GetHeaderFileExtensions()                         ,
                              platform                                          ,
                              false                                             ,
                              moduleInfoEntry->GetAbsolutePathToModuleRootDir() ,
                              CORE::CString::Empty                              ,
                              newProcessingInstructions                         ,
                              processSubDirsUnderCurRootDir                     );

    if ( !fileMap.empty() )
    {
        TModuleInfoPtrMap::const_iterator i = moduleInfoEntry->GetModulesPerPlatform().find( platform );
        if ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
        {
            CModuleInfoPtr moduleInfo = (*i).second;
            if ( !moduleInfo->hasConsiderSubDirs || ( moduleInfo->hasConsiderSubDirs && moduleInfo->considerSubDirs ) )
            {
                moduleInfo->AddIncludeFiles( fileMap );
            }
            else
            {
                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Skipping processing subdirs since recursive processing is disabled" );
            }
        }
        else
        {
            // If the files we are looking for are not by definition for a specific
            // platform via a platform dir then how they are processed depends on
            // the module definition. If the module is specific to a certain platform
            // then we don't want to add a all platforms definition but rather apply
            // the files to all platforms for which the module is valid according to
            // its module definition. This is a critical difference between 'AllPlatforms'
            // and specific platforms which is important for proper overrides/merging etc
            if ( KnownPlatforms::AllPlatforms == platform || platform.IsNULLOrEmpty() )
            {
                i = moduleInfoEntry->GetModulesPerPlatform().begin();
                while ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
                {
                    CModuleInfoPtr moduleInfo = (*i).second;
                    if ( !moduleInfo->hasConsiderSubDirs || ( moduleInfo->hasConsiderSubDirs && moduleInfo->considerSubDirs ) )
                    {
                        moduleInfo->AddIncludeFiles( fileMap );
                    }
                    else
                    {
                        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Skipping processing subdirs since recursive processing is disabled" );
                    }
                    ++i;
                }
            }
            else
            {
                CModuleInfoPtr moduleInfo = moduleInfoEntry->FindOrCreateModuleInfoForPlatform( platform, true );
                moduleInfo->SetIncludeFiles( fileMap );
            }
        }
    }
}

/*---------------------------------------------------------------------------*/

void
FindSubDirsWithHeaders( const CProjectInfo& projectInfo                          ,
                        CModuleInfoEntryPtr& moduleInfoEntry                     ,
                        TDirProcessingInstructionsMap& newProcessingInstructions ,
                        bool processSubDirsUnderCurRootDir                       )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Locating headers which apply to all platforms" );

    // Add all generic headers
    FindSubDirsWithHeaders( projectInfo                   ,
                            moduleInfoEntry               ,
                            KnownPlatforms::AllPlatforms  ,
                            newProcessingInstructions     ,
                            processSubDirsUnderCurRootDir );

    // Add platform specific headers

    CORE::CStringSet platforms;
    projectInfo.GetKnownPlatformDirs( platforms );

    CORE::CStringSet::const_iterator i = platforms.begin();
    while ( i != platforms.end() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Locating headers which apply to platform " + (*i) );

        FindSubDirsWithHeaders( projectInfo                   ,
                                moduleInfoEntry               ,
                                (*i)                          ,
                                newProcessingInstructions     ,
                                processSubDirsUnderCurRootDir );

        ++i;
    }

    // Various projects include part of the relative paths inside a include statement as a means of segregating
    // fairly generic file names from crashes, using dir names instead of more unique file names
    // Such projects are sensitive to the inclusion of header parent dirs as include dirs in order for the include paths
    // to be correct. To cover this case we add relative parent dirs of dirs with headers
    FillHeaderSubDirIncludes( projectInfo, moduleInfoEntry );

    // Some dirs with headers are not to be used as include search paths, for example because they contain
    // a 3rd party header named like a system header. Their headers do remain part of the module.
    ApplyIncludeDirSearchPathExclusions( projectInfo, moduleInfoEntry, newProcessingInstructions );
}

/*---------------------------------------------------------------------------*/

void
FindSubDirsWithSource( const CProjectInfo& projectInfo                          ,
                       CModuleInfoEntryPtr& moduleInfoEntry                     ,
                       const CORE::CString& platform                            ,
                       TDirProcessingInstructionsMap& newProcessingInstructions ,
                       bool processSubDirsUnderCurRootDir                       )
{GUCEF_TRACE;

    TStringSetMap fileMap;
    TCpuSelectionMapMap fileCpus;
    FindSubDirsWithFileTypes( projectInfo                                       ,
                              fileMap                                           ,
                              GetSourceFileExtensions()                         ,
                              platform                                          ,
                              false                                             ,
                              moduleInfoEntry->GetAbsolutePathToModuleRootDir() ,
                              CORE::CString::Empty                              ,
                              newProcessingInstructions                         ,
                              processSubDirsUnderCurRootDir                     ,
                              &fileCpus                                         );

    if ( !fileMap.empty() )
    {
        TModuleInfoPtrMap::const_iterator i = moduleInfoEntry->GetModulesPerPlatform().find( platform );
        if ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
        {
            CModuleInfoPtr moduleInfo = (*i).second;
            if ( !moduleInfo->hasConsiderSubDirs || ( moduleInfo->hasConsiderSubDirs && moduleInfo->considerSubDirs ) )
            {
                moduleInfo->AddSourceFiles( fileMap, fileCpus );
            }
            else
            {
                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Skipping processing subdirs since recursive processing is disabled" );
            }
        }
        else
        {
            // If the files we are looking for are not by definition for a specific
            // platform via a platform dir then how they are processed depends on
            // the module definition. If the module is specific to a certain platform
            // then we don't want to add a all platforms definition but rather apply
            // the files to all platforms for which the module is valid according to
            // its module definition. This is a critical difference between 'AllPlatforms'
            // and specific platforms which is important for proper overrides/merging etc
            if ( KnownPlatforms::AllPlatforms == platform || platform.IsNULLOrEmpty() )
            {
                i = moduleInfoEntry->GetModulesPerPlatform().begin();
                while ( i != moduleInfoEntry->GetModulesPerPlatform().end() )
                    {
                    CModuleInfoPtr moduleInfo = (*i).second;
                    if ( !moduleInfo->hasConsiderSubDirs || ( moduleInfo->hasConsiderSubDirs && moduleInfo->considerSubDirs ) )
                    {
                        moduleInfo->AddSourceFiles( fileMap, fileCpus );
                    }
                    else
                    {
                        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "Skipping processing subdirs since recursive processing is disabled" );
                    }

                    ++i;
                }
            }
            else
            {
                CModuleInfoPtr moduleInfo = moduleInfoEntry->FindOrCreateModuleInfoForPlatform( platform, true );
                moduleInfo->SetSourceFiles( fileMap );
                moduleInfo->SetSourceFileCpus( fileCpus );
            }
        }
    }
}

/*---------------------------------------------------------------------------*/

void
FindSubDirsWithSource( const CProjectInfo& projectInfo                          ,
                       CModuleInfoEntryPtr& moduleInfoEntry                     ,
                       TDirProcessingInstructionsMap& newProcessingInstructions ,
                       bool processSubDirsUnderCurRootDir                       )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Locating sources which apply to all platforms" );

    // Add all generic sources
    FindSubDirsWithSource( projectInfo                   ,
                           moduleInfoEntry               ,
                           KnownPlatforms::AllPlatforms  ,
                           newProcessingInstructions     ,
                           processSubDirsUnderCurRootDir );

    // Add platform specific source

    CORE::CStringSet platforms;
    projectInfo.GetKnownPlatformDirs( platforms );

    CORE::CStringSet::const_iterator i = platforms.begin();
    while ( i != platforms.end() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Locating sources which apply to platform " + (*i) );

        FindSubDirsWithSource( projectInfo                   ,
                               moduleInfoEntry               ,
                               (*i)                          ,
                               newProcessingInstructions     ,
                               processSubDirsUnderCurRootDir );

        ++i;
    }
}

/*---------------------------------------------------------------------------*/

void
LegacyCMakeProcessProjectDir( const CProjectInfo& projectInfo      ,
                              CModuleInfoEntryPtr& moduleInfoEntry )
{GUCEF_TRACE;

    CORE::CString pathToSuffixFile = moduleInfoEntry->GetAbsolutePathToModuleRootDir();
    CORE::AppendToPath( pathToSuffixFile, "CMakeListsSuffix.txt" );

    CORE::CString cmakeListSuffixFileContent;
    if ( !CORE::LoadTextFileAsString( pathToSuffixFile, cmakeListSuffixFileContent ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Failed to load legacy project file: " + pathToSuffixFile );
        return;
    }

    if ( CORE::LoadTextFileAsString( pathToSuffixFile, cmakeListSuffixFileContent ) )
    {
        // get a platform entry to use
        // this legacy system only supported AllPlatforms via CMake
        CModuleInfo& moduleInfo = *moduleInfoEntry->FindOrCreateModuleInfoForPlatform( KnownPlatforms::AllPlatforms, true );

        // Set a project name based off the module sub-dir name
        // Best we can do unless we can get it from the suffix file later
        moduleInfo.name = CORE::LastSubDir( moduleInfoEntry->GetAbsolutePathToModuleRootDir() );

        // Fill in the dependencies as specified in the suffix file
        CORE::CString actualModuleName;
        moduleInfo.SetNamesOfDependencies( CMakeParseDependencies( cmakeListSuffixFileContent, actualModuleName ) );
        moduleInfo.dependencyIncludeDirs = CMakeParseIncludeDirs( cmakeListSuffixFileContent );
        bool isExecutable = false;
        CMakeParseModuleProperties( cmakeListSuffixFileContent, actualModuleName, isExecutable );

        // This legacy system only supports this simple test
        moduleInfo.moduleType = isExecutable ? MODULETYPE_EXECUTABLE : MODULETYPE_SHARED_LIBRARY;

        CMakeParseSuffixFile( moduleInfo, cmakeListSuffixFileContent );
        if ( actualModuleName != moduleInfo.name )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Detected module name that differs from module sub-dir name, correcting module name from \"" + moduleInfo.name + "\" to \"" + actualModuleName + "\"" );
            moduleInfo.name = actualModuleName;
        }

        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Processed suffix file for project " + moduleInfo.name );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Unable to locate the required module file " + pathToSuffixFile );
    }
}

/*---------------------------------------------------------------------------*/

bool
ProcessProjectDir( CProjectInfoPtr projectInfo                                ,
                   CORE::CString rootDir                                      ,
                   TStringToModuleInfoEntryPtrMapPtr moduleInfoEntries        ,
                   TDirProcessingInstructionsMapPtr newProcessingInstructions )
{GUCEF_TRACE;

    MT::CObjectScopeReadOnlyLock projectInfoReaderLock( projectInfo.GetPointerAlways() );

    CORE::CString pathToModuleInfoFile = rootDir;
    CORE::AppendToPath( pathToModuleInfoFile, "ModuleInfo.xml" );

    if ( CORE::FileExists( pathToModuleInfoFile ) )
    {
        // temp hack: we need to ensure that the project info is set as user data on the settings object
        CORE::CDataNodeSerializableSettings settings;
        settings.SetUserData( projectInfo.GetPointerAlways() );

        // load the ModuleInfoEntry entries from the file
        // typically there is only 1 but its possible to have more
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Processing ModuleInfo file " + pathToModuleInfoFile );
        if ( projectInfo->DeserializeModuleEntries( pathToModuleInfoFile, settings, *moduleInfoEntries.GetPointer() ) )
        {
            // Do some extra processing which does not apply to the legacy cmake files...

            if ( !IsAnyLicenseDefined( *moduleInfoEntries.GetPointer() ) )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "No license information is available in the ModuleInfo" );

                CORE::CString licenceFilePath;
                if ( DirHasLicenseFile( rootDir, licenceFilePath ) )
                {
                    CORE::CString licenceFileContent;
                    if ( CORE::LoadTextFileAsString( licenceFilePath, licenceFileContent, false ) )
                    {
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Successfully loaded license file: " + licenceFilePath );

                        CORE::CString detectedLicense;
                        if ( TryAutoLicenceDetection( licenceFileContent,
                                                      detectedLicense   ) )
                        {
                            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Auto detected license: " + detectedLicense );

                            TStringToModuleInfoEntryPtrMap::iterator i = moduleInfoEntries->begin();
                            while ( i != moduleInfoEntries->end() )
                            {
                                CModuleInfoEntryPtr& moduleInfoEntry = (*i).second;
                                moduleInfoEntry->SetLicense( detectedLicense, KnownPlatforms::AllPlatforms );
                                ++i;
                            }
                        }
                    }
                    else
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Failed to load detected license file: " + licenceFilePath );
                    }
                }
            }

            if ( !IsAnySemVerDefined( *moduleInfoEntries.GetPointer() ) )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "No semver information is available in the ModuleInfo" );

                CORE::CString semverFilePath;
                if ( DirHasSemVerFile( rootDir, semverFilePath ) )
                {
                    CORE::CString semverFileContent;
                    if ( CORE::LoadTextFileAsString( semverFilePath, semverFileContent, false ) )
                    {
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Successfully loaded semver file: " + semverFilePath );

                        CORE::CVersion detectedSemVer;
                        if ( TryAutoSemVerDetection( semverFileContent ,
                                                     detectedSemVer    ) )
                        {
                            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Auto detected semver: " + detectedSemVer.ToString() );

                            TStringToModuleInfoEntryPtrMap::iterator i = moduleInfoEntries->begin();
                            while ( i != moduleInfoEntries->end() )
                            {
                                CModuleInfoEntryPtr& moduleInfoEntry = (*i).second;
                                moduleInfoEntry->SetSemVer( detectedSemVer, KnownPlatforms::AllPlatforms );
                                ++i;
                            }
                        }
                    }
                    else
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Failed to load detected semver file: " + semverFilePath );
                    }
                }
            }

            TStringToModuleInfoEntryPtrMap::iterator i = moduleInfoEntries->begin();
            while ( i != moduleInfoEntries->end() )
            {
                CModuleInfoEntryPtr& moduleInfoEntry = (*i).second;

                // If there is any module info specified for 'AllPlatforms' but it does not have a
                // module name set then we shall determine a default which is the based on the directory the
                // project is in. Note that platform specific info can overwrite this of course but at least
                // this gives us a default if they don't have a name specified either.
                CModuleInfoPtr moduleInfo = moduleInfoEntry->FindOrCreateModuleInfoForPlatform( KnownPlatforms::AllPlatforms, false );
                if ( !moduleInfo.IsNULL() && moduleInfo->name.IsNULLOrEmpty() )
                {
                    // Set a project name based off the module sub-dir name
                    moduleInfo->name = CORE::LastSubDir( moduleInfoEntry->GetAbsolutePathToModuleRootDir() );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Setting module name to " + moduleInfo->name + " based on the sub-dir name because no other name is available" );
                }
                ++i;
            }
        }
    }
    else
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Attempting to process legacy cmake suffix file" );

        CModuleInfoEntryPtr moduleInfoEntry = CModuleInfoEntry::CreateSharedObj();
        moduleInfoEntry->SetAbsolutePathToModuleRootDir( rootDir );
        moduleInfoEntry->SetProjectRelativePathToModuleRootDir( projectInfo->GetRelativePathFromProjectSubDirToProjectRootDir( rootDir ) );
        LegacyCMakeProcessProjectDir( *projectInfo.GetPointer(), moduleInfoEntry );
        (*moduleInfoEntries)[ moduleInfoEntry->GetConsensusName() ] = moduleInfoEntry;
    }

    TStringSet enabledPlatforms;
    projectInfo->GetKnownEnabledPlatforms( enabledPlatforms, false );

    TStringToModuleInfoEntryPtrMap::iterator i = moduleInfoEntries->begin();
    while ( i != moduleInfoEntries->end() )
    {
        CModuleInfoEntryPtr& moduleInfoEntry = (*i).second;

        // Assign the rootdir to the entry, we don't save this inside the files
        moduleInfoEntry->SetAbsolutePathToModuleRootDir( rootDir );
        moduleInfoEntry->SetProjectRelativePathToModuleRootDir( projectInfo->GetRelativePathFromProjectSubDirToProjectRootDir( rootDir ) );

        // If we have a module name then use it for our logging output
        // we want to be able to see in the log which modules where successfully processed
        const CORE::CString& consensusModuleName = moduleInfoEntry->GetConsensusName();

        bool processSubDirsUnderCurRootDir = moduleInfoEntry->ShouldSubDirsBeConsidered( enabledPlatforms );

        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Proceeding to process dirs for module " + consensusModuleName + " from project dir: " + moduleInfoEntry->GetAbsolutePathToModuleRootDir() );
        if ( !processSubDirsUnderCurRootDir )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Skipping sub-dirs for module " + consensusModuleName + " from project dir: " + moduleInfoEntry->GetAbsolutePathToModuleRootDir() );
        }

        FindSubDirsWithHeaders( *projectInfo.GetPointer(), moduleInfoEntry, *newProcessingInstructions.GetPointer(), processSubDirsUnderCurRootDir );
        FindSubDirsWithSource( *projectInfo.GetPointer(), moduleInfoEntry, *newProcessingInstructions.GetPointer(), processSubDirsUnderCurRootDir );

        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Processed module " + consensusModuleName + " from project dir: " + moduleInfoEntry->GetAbsolutePathToModuleRootDir() );

        ++i;
    }

    return true;
}

/*---------------------------------------------------------------------------*/

void
PreprocessDir( const CProjectInfo& projectInfo ,
               const CORE::CString& path       )
{GUCEF_TRACE;

    CDirPreprocessorManager& dirPreprocessorManager = CProjectGenGlobal::Instance()->GetDirPreprocessorManager();
    const CDirPreprocessorManager::TDirPreprocessorsList& dirPreprocessorsList = dirPreprocessorManager.GetDirPreprocessors();

    if ( dirPreprocessorsList.empty() )
        return;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "There are " + CORE::ToString( dirPreprocessorsList.size() ) + " preprocessors registered" );

    CDirPreprocessorManager::TDirPreprocessorsList::const_iterator i = dirPreprocessorsList.begin();
    while ( i != dirPreprocessorsList.end() )
    {
        if ( (*i)->ProccessDir( projectInfo, path ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Preprocessed directory " + path );
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Failed to preprocess directory " + path );
        }
        ++i;
    }
}

/*---------------------------------------------------------------------------*/

void
LocateModuleDirsRecursively( const CProjectInfo& projectInfo                          ,
                             const CORE::CString& topLevelDir                         ,
                             CORE::CStringSet& allProjectDirs                         ,
                             CORE::CStringSet& packageFeedDirs                        ,
                             TDirProcessingInstructionsMap& newProcessingInstructions )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_EVERYTHING, "Recursively processing directory for module info: " + topLevelDir );

    // The content of fetched packages is not searched, their modules come from their module definitions
    if ( CORE::FileExists( CORE::CombinePath( topLevelDir, CPackageManager::FeedMarkerFileName ) ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Found fetched packages in " + topLevelDir );
        packageFeedDirs.insert( topLevelDir );
        return;
    }

    // Run any custom preprocessing logic that's registered
    PreprocessDir( projectInfo, topLevelDir );

    // Is this a project dir or some other dir?
    if ( IsDirAModuleDir( topLevelDir ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Determined that the following directory is a project directory: " + topLevelDir );
        allProjectDirs.insert( topLevelDir );
    }

    // Get all subdir's
    TStringSet dirList;
    PopulateDirListFromDir( projectInfo, topLevelDir, dirList, KnownPlatforms::AllPlatforms, false );

    // Add/subtract dirs from the list based on generator instructions
    // This early application (before module definition) of processing instructions allows us
    // to limit the number of directories that need to be processed and thus speed things up a bit
    ExcludeOrIncludeDirEntriesAsSpecifiedForDir( projectInfo, topLevelDir, dirList, newProcessingInstructions );

    // Process all sub-dirs
    TStringSet::iterator i = dirList.begin();
    while ( i != dirList.end() )
    {
        CORE::CString subDir = topLevelDir;
        CORE::AppendToPath( subDir, (*i) );

        LocateModuleDirsRecursively( projectInfo, subDir, allProjectDirs, packageFeedDirs, newProcessingInstructions );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
ProcessModuleInformation_MergeASyncTaskResult( CORE::CTaskPtr processModuleDirTask                        ,
                                               bool processModuleDirResult                                ,
                                               CProjectInfoPtr projectInfo                                ,
                                               CORE::CString rootDir                                      ,
                                               TStringToModuleInfoEntryPtrMapPtr newModuleInfoEntries     ,
                                               TDirProcessingInstructionsMapPtr newProcessingInstructions )
{GUCEF_TRACE;

    bool totalSuccess = true;

    MT::CObjectScopeLock projectInfoWriterLock( projectInfo.GetPointerAlways() );

    if ( !newProcessingInstructions.IsNULL() )
        totalSuccess = MergeDirProcessingInstructionsMap( projectInfo->dirProcessingInstructions, (*newProcessingInstructions), true ) && totalSuccess;

    if ( !newModuleInfoEntries.IsNULL() )
        totalSuccess = MergeModuleInfoEntries( (*newModuleInfoEntries), projectInfo->modules ) && totalSuccess;

    return totalSuccess;
}

/*-------------------------------------------------------------------------*/

void
ProcessModuleInformation( CORE::ThreadPoolPtr threadPool        ,
                          CProjectInfoPtr projectInfo           ,
                          const CORE::CStringSet& allModuleDirs )
{GUCEF_TRACE;

    bool totalSuccess = true;

    CORE::CASync asyncTasks( threadPool );
    CORE::CStringSet::const_iterator p = allModuleDirs.begin();
    while ( p != allModuleDirs.end() )
    {
        CORE::CString moduleDir = (*p);
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Queueing processing task for module dir: " + moduleDir );

        // queue task chain for this module dir
        TStringToModuleInfoEntryPtrMapPtr newModuleInfoEntries = TStringToModuleInfoEntryPtrMapPtr( GUCEF_NEW TStringToModuleInfoEntryPtrMap() );
        TDirProcessingInstructionsMapPtr newProcessingInstructions = TDirProcessingInstructionsMapPtr( GUCEF_NEW TDirProcessingInstructionsMap() );
        
        CORE::CFutureResult future = asyncTasks.QueueCallback( &ProcessProjectDir        ,
                                                               projectInfo               ,
                                                               moduleDir                 ,
                                                               newModuleInfoEntries      , 
                                                               newProcessingInstructions ).ThenPassToCallback( &ProcessModuleInformation_MergeASyncTaskResult );
        if ( future.HasNoFuture() )
        {
            totalSuccess = false;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Encountered an error queueing processing task for module dir: " + moduleDir + " - TaskStatus: " + future.GetResult()->GetTaskStatusString() );
            asyncTasks.ClearChain();
        }

        ++p;
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Waiting for all processing tasks to finish for discovered modules" );
    while ( !threadPool->WaitForAllTasksToFinish( 5000 ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Waiting for processing tasks to finish for discovered modules" );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Processing tasks all finished for the discovered modules" );
}

/*-------------------------------------------------------------------------*/

/**
 *  Adds the modules of fetched packages. A module the sources define as well is built from the sources.
 *  The module paths in a package are relative to the root of the repository the package was built from, which is the
 *  dir the generator param "cmakegen:RootVariable:<SourceRootVariable of the feed>" names.
 */
bool
AddPackagedModules( CProjectInfoPtr projectInfo           ,
                    const CORE::CStringSet& packageFeedDirs ,
                    const CORE::CValueList& params        )
{GUCEF_TRACE;

    CORE::CStringSet::const_iterator f = packageFeedDirs.begin();
    while ( f != packageFeedDirs.end() )
    {
        const CORE::CString& feedDir = (*f);
        ++f;

        CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec = GetXmlDStoreCodec();
        CORE::CDataNode document;
        if ( codec.IsNULL() || !codec->BuildDataTree( &document, CORE::CombinePath( feedDir, CPackageManager::FeedMarkerFileName ) ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AddPackagedModules: Unable to read the package feed marker in " + feedDir );
            return false;
        }
        const CORE::CDataNode* marker = document.GetName() == "ProjectGenPackageFeed" ? &document : document.Find( "ProjectGenPackageFeed" );
        if ( GUCEF_NULL == marker )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AddPackagedModules: The package feed marker in " + feedDir + " is not valid" );
            return false;
        }

        CORE::CString rootVariable = marker->GetAttributeValueOrChildValueByName( "SourceRootVariable" ).AsString();
        CORE::CString sourceRoot;
        if ( !rootVariable.IsNULLOrEmpty() )
            sourceRoot = params.GetValueAlways( "cmakegen:RootVariable:" + rootVariable ).AsString( CORE::CString::Empty, true ).Trim( true ).Trim( false );

        CORE::CString modulesDir = CORE::CombinePath( feedDir, "modules" );
        CORE::SDI_Data* data = CORE::DI_First_Dir_Entry( modulesDir.C_String() );
        if ( GUCEF_NULL == data )
            continue;
        TStringSet moduleDirNames;
        do
        {
            CORE::CString name = CORE::DI_Name( data );
            if ( 0 == CORE::DI_Is_It_A_File( data ) && name != "." && name != ".." )
                moduleDirNames.insert( name );
        }
        while ( 0 != CORE::DI_Next_Dir_Entry( data ) );
        CORE::DI_Cleanup( data );

        if ( !moduleDirNames.empty() && sourceRoot.IsNULLOrEmpty() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AddPackagedModules: The modules in " + feedDir + " need to know the root of their repository. " +
                "Give the feed a SourceRootVariable and the generator the param \"cmakegen:RootVariable:<that variable>\"" );
            return false;
        }

        TStringSet::const_iterator m = moduleDirNames.begin();
        while ( m != moduleDirNames.end() )
        {
            CORE::CString definitionFile = CORE::CombinePath( CORE::CombinePath( modulesDir, (*m) ), "ModuleInfo.xml" );
            ++m;

            CORE::CDataNodeSerializableSettings settings;
            settings.SetUserData( projectInfo.GetPointerAlways() );
            TStringToModuleInfoEntryPtrMap entries;
            if ( !projectInfo->DeserializeModuleEntries( definitionFile, settings, entries ) )
                return false;

            TStringToModuleInfoEntryPtrMap::iterator e = entries.begin();
            while ( e != entries.end() )
            {
                CModuleInfoEntryPtr& entry = (*e).second;
                ++e;
                if ( entry.IsNULL() || projectInfo->modules.end() != projectInfo->modules.find( entry->GetConsensusName() ) )
                    continue;

                CORE::CString moduleRoot = CORE::CombinePath( CORE::RelativePath( sourceRoot ), entry->GetProjectRelativePathToModuleRootDir() );
                entry->SetAbsolutePathToModuleRootDir( CORE::RelativePath( moduleRoot ) );
                entry->SetProvidedByPackage( true );
                projectInfo->modules[ entry->GetConsensusName() ] = entry;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AddPackagedModules: Module " + entry->GetConsensusName() + " comes from a package" );
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  The Name of the Project node of a Project.xml, read from the start of the file only: a Project.xml can be large
 */
static CORE::CString
ReadNameOfProjectXml( const CORE::CString& path )
{GUCEF_TRACE;

    FILE* file = fopen( path.C_String(), "rb" );
    if ( GUCEF_NULL == file )
        return CORE::CString::Empty;
    char buffer[ 4096 ];
    size_t bytesRead = fread( buffer, 1, sizeof( buffer )-1, file );
    fclose( file );
    buffer[ bytesRead ] = '\0';

    std::string head( buffer );
    size_t start = head.find( "<Project" );
    while ( std::string::npos != start && start+8 < head.size() && !isspace( (unsigned char) head[ start+8 ] ) && '>' != head[ start+8 ] )
        start = head.find( "<Project", start+8 );
    if ( std::string::npos == start )
        return CORE::CString::Empty;
    size_t end = head.find( '>', start );
    if ( std::string::npos == end )
        return CORE::CString::Empty;

    std::string tag = head.substr( start, end-start );
    size_t attr = tag.find( "Name=\"" );
    while ( std::string::npos != attr && !isspace( (unsigned char) tag[ attr-1 ] ) )
        attr = tag.find( "Name=\"", attr+6 );
    if ( std::string::npos == attr )
        return CORE::CString::Empty;
    size_t valueEnd = tag.find( '"', attr+6 );
    if ( std::string::npos == valueEnd )
        return CORE::CString::Empty;
    return CORE::CString( tag.substr( attr+6, valueEnd-attr-6 ).c_str() );
}

/*-------------------------------------------------------------------------*/

/** The subdirs of a dir, without the hidden ones */
static void
GetSubDirs( const CORE::CString& dir, TStringVector& subDirs )
{GUCEF_TRACE;

    CORE::SDI_Data* data = CORE::DI_First_Dir_Entry( dir.C_String() );
    if ( GUCEF_NULL == data )
        return;
    TStringSet names;
    do
    {
        CORE::CString name = CORE::DI_Name( data );
        if ( 0 == CORE::DI_Is_It_A_File( data ) && !name.IsNULLOrEmpty() && '.' != name[ 0 ] )
            names.insert( name );
    }
    while ( 0 != CORE::DI_Next_Dir_Entry( data ) );
    CORE::DI_Cleanup( data );

    TStringSet::const_iterator n = names.begin();
    while ( n != names.end() )
    {
        subDirs.push_back( CORE::CombinePath( dir, (*n) ) );
        ++n;
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  Finds the dir with a Project.xml of the given project name below the parent dir of the consumer's root, breadth
 *  first, down to maxDepth. Two matches at the same depth are an error. Not found leaves foundRoot empty.
 */
static bool
FindProjectRootInSiblingDirs( const CORE::CString& consumerRootDir ,
                              const CORE::CString& projectName     ,
                              UInt32 maxDepth                      ,
                              CORE::CString& foundRoot             )
{GUCEF_TRACE;

    foundRoot.Clear();
    CORE::CString consumerRoot = CORE::RelativePath( consumerRootDir, true ).ReplaceChar( '\\', '/' );
    while ( consumerRoot.Length() > 1 && consumerRoot[ consumerRoot.Length()-1 ] == '/' )
        consumerRoot = consumerRoot.CutChars( 1, false );

    TStringVector level;
    level.push_back( CORE::StripLastSubDir( consumerRoot ) );
    for ( UInt32 depth=1; depth<=maxDepth; ++depth )
    {
        TStringVector nextLevel;
        TStringVector::const_iterator d = level.begin();
        while ( d != level.end() )
        {
            GetSubDirs( (*d), nextLevel );
            ++d;
        }

        TStringVector matches;
        d = nextLevel.begin();
        while ( d != nextLevel.end() )
        {
            CORE::CString projectXml = CORE::CombinePath( (*d), "Project.xml" );
            if ( CORE::FileExists( projectXml ) && ReadNameOfProjectXml( projectXml ) == projectName )
                matches.push_back( (*d) );
            ++d;
        }

        if ( matches.size() > 1 )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "FindProjectRootInSiblingDirs: Project " + projectName + " has a Project.xml in both " +
                matches[ 0 ] + " and " + matches[ 1 ] + ". Set the environment variable " + CProjectInfo::GetProjectRootVariableName( projectName ) +
                " to the one to use" );
            return false;
        }
        if ( 1 == matches.size() )
        {
            foundRoot = matches[ 0 ];
            return true;
        }
        level = nextLevel;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Finds the dir with share/<x>/Project.xml of the given project name in the fetched packages */
static CORE::CString
FindProjectRootInPackages( const CORE::CString& packagesDir ,
                           const CORE::CString& projectName )
{GUCEF_TRACE;

    TStringVector packageDirs;
    packageDirs.push_back( packagesDir );
    GetSubDirs( packagesDir, packageDirs );

    TStringVector::const_iterator p = packageDirs.begin();
    while ( p != packageDirs.end() )
    {
        TStringVector shareDirs;
        GetSubDirs( CORE::CombinePath( (*p), "share" ), shareDirs );
        ++p;

        TStringVector::const_iterator d = shareDirs.begin();
        while ( d != shareDirs.end() )
        {
            CORE::CString projectXml = CORE::CombinePath( (*d), "Project.xml" );
            if ( CORE::FileExists( projectXml ) && ReadNameOfProjectXml( projectXml ) == projectName )
                return (*d);
            ++d;
        }
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/**
 *  The root of a dependency project, in the order: the env var PROJECT_ROOT_<NAME>, the env var <NAME>_HOME, the
 *  sibling dirs of the consumer's root, the fetched packages
 */
static bool
ResolveProjectRoot( const CORE::CString& projectName     ,
                    const CORE::CString& consumerRootDir ,
                    const CORE::CValueList& params       ,
                    CORE::CString& projectRoot           ,
                    bool& isFromPackages                 )
{GUCEF_TRACE;

    isFromPackages = false;
    CORE::CString rootVariable = CProjectInfo::GetProjectRootVariableName( projectName );
    CORE::CString homeVariable = rootVariable.CutChars( 13, true ) + "_HOME";

    projectRoot = CORE::GetEnv( rootVariable ).Trim( true ).Trim( false );
    if ( !projectRoot.IsNULLOrEmpty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ResolveProjectRoot: Project " + projectName + " is at " + projectRoot + " per the environment variable " + rootVariable );
        return true;
    }
    projectRoot = CORE::GetEnv( homeVariable ).Trim( true ).Trim( false );
    if ( !projectRoot.IsNULLOrEmpty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ResolveProjectRoot: Project " + projectName + " is at " + projectRoot + " per the environment variable " + homeVariable );
        return true;
    }

    UInt32 searchDepth = params.GetValueAlways( "projectDependencySearchDepth", "3" ).AsUInt32( 3, true );
    if ( !FindProjectRootInSiblingDirs( consumerRootDir, projectName, searchDepth, projectRoot ) )
        return false;
    if ( !projectRoot.IsNULLOrEmpty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ResolveProjectRoot: Project " + projectName + " is at " + projectRoot + ", found next to the own project" );
        return true;
    }

    CORE::CString packagesDir = params.GetValueAlways( "packagesDir" ).AsString( CORE::CString::Empty, true );
    if ( packagesDir.IsNULLOrEmpty() )
        packagesDir = "$CURWORKDIR$/dependencies/external";
    projectRoot = FindProjectRootInPackages( CORE::RelativePath( packagesDir ), projectName );
    if ( !projectRoot.IsNULLOrEmpty() )
    {
        isFromPackages = true;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ResolveProjectRoot: Project " + projectName + " is at " + projectRoot + " in the fetched packages" );
        return true;
    }

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "ResolveProjectRoot: No root for project " + projectName + ": set the environment variable " +
        rootVariable + " (or " + homeVariable + ") to its checkout (or fetch its packages)" );
    return false;
}

/*-------------------------------------------------------------------------*/

/**
 *  Loads one dependency project after the projects it depends on itself. Each project is loaded once.
 *  'loadStack' holds the projects being loaded, to find cycles.
 */
static bool
LoadDependencyProject( CProjectInfo& projectInfo             ,
                       const CORE::CString& projectName      ,
                       const CORE::CString& consumerRootDir  ,
                       const CORE::CValueList& params        ,
                       TStringVector& loadStack              )
{GUCEF_TRACE;

    if ( GUCEF_NULL != projectInfo.FindDependencyProject( projectName ) )
        return true;

    if ( projectName == projectInfo.GetProjectName() ||
         loadStack.end() != std::find( loadStack.begin(), loadStack.end(), projectName ) )
    {
        CORE::CString chain = projectInfo.GetProjectName();
        TStringVector::const_iterator s = loadStack.begin();
        while ( s != loadStack.end() )
        {
            chain += " -> " + (*s);
            ++s;
        }
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "LoadDependencyProject: The project dependencies form a cycle: " + chain + " -> " + projectName );
        return false;
    }

    CORE::CString rootVariable = CProjectInfo::GetProjectRootVariableName( projectName );
    const TDependencyProjectVector& loaded = projectInfo.GetDependencyProjects();
    TDependencyProjectVector::const_iterator l = loaded.begin();
    while ( l != loaded.end() )
    {
        if ( (*l).rootVariable == rootVariable )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "LoadDependencyProject: Projects " + (*l).name + " and " + projectName +
                " have the same root variable " + rootVariable + ": project names must differ in more than case and punctuation" );
            return false;
        }
        ++l;
    }

    CORE::CString projectRoot;
    bool isFromPackages = false;
    if ( !ResolveProjectRoot( projectName, consumerRootDir, params, projectRoot, isFromPackages ) )
        return false;
    projectRoot = CORE::RelativePath( projectRoot, true );

    CORE::CString projectXml = CORE::CombinePath( projectRoot, "Project.xml" );
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec = GetXmlDStoreCodec();
    CORE::CDataNode document;
    if ( codec.IsNULL() || !codec->BuildDataTree( &document, projectXml ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "LoadDependencyProject: Unable to read " + projectXml + " of project " + projectName +
            ". Generate it with the xml generator in that project" );
        return false;
    }
    const CORE::CDataNode* projectNode = document.Search( "Project", '\\', true );
    if ( GUCEF_NULL == projectNode )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "LoadDependencyProject: " + projectXml + " has no Project node" );
        return false;
    }
    CORE::CString nameInFile = projectNode->GetAttributeValueOrChildValueByName( "Name" ).AsString();
    if ( nameInFile != projectName )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "LoadDependencyProject: " + projectXml + " is of project \"" + nameInFile +
            "\", not of project " + projectName );
        return false;
    }

    TDependencyProject dependencyProject;
    dependencyProject.name = projectName;
    dependencyProject.rootDir = projectRoot;
    dependencyProject.rootVariable = rootVariable;
    dependencyProject.inputFingerprint = projectNode->GetAttributeValueOrChildValueByName( "InputFingerprint" ).AsString();
    dependencyProject.isFromPackages = isFromPackages;
    CProjectInfo::DeserializeProjectDependencies( *projectNode, dependencyProject.projectDependencies );

    // The projects it depends on come first, found from its own root
    loadStack.push_back( projectName );
    TStringVector::const_iterator d = dependencyProject.projectDependencies.begin();
    while ( d != dependencyProject.projectDependencies.end() )
    {
        if ( !LoadDependencyProject( projectInfo, (*d), projectRoot, params, loadStack ) )
            return false;
        ++d;
    }
    loadStack.pop_back();

    // Paths in generated files and in the Project.xml files of projects that depend on this one use the variable
    CORE::SetEnv( rootVariable, projectRoot );
    projectInfo.AddDependencyProject( dependencyProject );

    CORE::CDataNodeSerializableSettings settings;
    settings.SetUserData( &projectInfo );
    TStringToModuleInfoEntryPtrMap entries;
    if ( !CProjectInfo::DeserializeModuleEntries( *projectNode, settings, entries ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "LoadDependencyProject: Unable to read the modules in " + projectXml );
        return false;
    }

    bool success = true;
    TStringToModuleInfoEntryPtrMap::iterator e = entries.begin();
    while ( e != entries.end() )
    {
        CModuleInfoEntryPtr entry = (*e).second;
        ++e;
        if ( entry.IsNULL() )
            continue;

        CORE::CString moduleDir = CORE::CombinePath( projectRoot, entry->GetProjectRelativePathToModuleRootDir() );
        if ( !isFromPackages && !CORE::DirExists( moduleDir ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "LoadDependencyProject: Module " + entry->GetConsensusName() + " of project " + projectName +
                " is in " + projectXml + " but its dir " + moduleDir + " does not exist. Regenerate the build files of project " + projectName );
            success = false;
            continue;
        }
        entry->SetAbsolutePathToModuleRootDir( moduleDir );
        entry->SetOwningProject( projectName );
        if ( isFromPackages )
            entry->SetProvidedByPackage( true );
        projectInfo.RewriteModulePaths( *entry.GetPointerAlways(), false );

        TStringToModuleInfoEntryPtrMap::iterator existing = projectInfo.modules.find( entry->GetConsensusName() );
        if ( existing != projectInfo.modules.end() && !(*existing).second.IsNULL() )
        {
            const CModuleInfoEntryPtr& other = (*existing).second;
            CORE::CString otherProject = other->IsFromDependencyProject() ? other->GetOwningProject() : projectInfo.GetProjectName();
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "LoadDependencyProject: Module " + entry->GetConsensusName() + " is in project " + projectName +
                " at " + moduleDir + " and in project " + otherProject + " at " + other->GetAbsolutePathToModuleRootDir() + ": module names must be unique" );
            success = false;
            continue;
        }
        projectInfo.modules[ entry->GetConsensusName() ] = entry;
    }

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LoadDependencyProject: Loaded " + CORE::ToString( entries.size() ) + " modules of project " + projectName +
        " from " + projectXml );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
LoadDependencyProjects( CProjectInfo& projectInfo     ,
                        const CORE::CValueList& params )
{GUCEF_TRACE;

    const TStringVector projectDependencies = projectInfo.GetProjectDependencies();
    if ( projectDependencies.empty() )
        return true;

    CORE::CString consumerRootDir = params.GetValueAlways( "outputDir" ).AsString( CORE::CString::Empty, true );
    if ( consumerRootDir.IsNULLOrEmpty() && !projectInfo.rootDirs.empty() )
        consumerRootDir = projectInfo.rootDirs.front();
    consumerRootDir = CORE::RelativePath( consumerRootDir, true );

    TStringVector loadStack;
    TStringVector::const_iterator i = projectDependencies.begin();
    while ( i != projectDependencies.end() )
    {
        if ( !LoadDependencyProject( projectInfo, (*i), consumerRootDir, params, loadStack ) )
            return false;
        ++i;
    }
    return projectInfo.CheckDependencyProjectVisibility();
}

/*-------------------------------------------------------------------------*/

// Version of the input fingerprint format. Change it whenever the gathering logic or the way project information is
// stored changes in a way which makes project information stored by a previous version unfit for reuse
static const char* g_inputFingerprintFormat = "ProjectGenInputFingerprint/3";

/*-------------------------------------------------------------------------*/

void
GetProjectDefinitionFileNames( TStringSet& lcFileNames )
{GUCEF_TRACE;

    // Files whose content is read while gathering project information, in lower case
    lcFileNames.insert( "moduleinfo.xml" );
    lcFileNames.insert( "cmakelistssuffix.txt" );
    lcFileNames.insert( "projectgeninstructions.xml" );
    lcFileNames.insert( "cmakegeninstructions.xml" );
    lcFileNames.insert( "projectgenexcludelist.txt" );
    lcFileNames.insert( "cmakegenexcludelist.txt" );

    const CORE::CString::StringSet& licenseFiles = GetKnownLicenseFiles();
    lcFileNames.insert( licenseFiles.begin(), licenseFiles.end() );
    const CORE::CString::StringSet& semverFiles = GetKnownSemVerFiles();
    lcFileNames.insert( semverFiles.begin(), semverFiles.end() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetFileContentHashForInputFingerprint( const CORE::CString& filePath )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content;
    if ( !content.LoadContentFromFile( filePath ) )
        return "unreadable";

    // CR LF is hashed as LF so a checkout with converted line endings gives the same hash
    CORE::CSha256 sha256;
    UInt32 dataSize = content.GetDataSize();
    if ( dataSize > 0 )
    {
        const char* data = static_cast< const char* >( content.GetConstBufferPtr() );
        UInt32 segmentStart = 0;
        for ( UInt32 i=0; i+1<dataSize; ++i )
        {
            if ( data[ i ] == '\r' && data[ i+1 ] == '\n' )
            {
                sha256.Update( data + segmentStart, i - segmentStart );
                segmentStart = i + 1;
            }
        }
        sha256.Update( data + segmentStart, dataSize - segmentStart );
    }

    UInt8 digest[ CORE::CSha256::DigestSize ];
    sha256.Final( digest );
    return CORE::Base16Encode( digest, CORE::CSha256::DigestSize );
}

/*-------------------------------------------------------------------------*/

void
DescribeDirForInputFingerprint( const CProjectInfo& projectInfo                       ,
                                const CORE::CString& absDir                           ,
                                const CORE::CString& relDir                           ,
                                const TStringSet& lcDefinitionFileNames               ,
                                TStringSet& lines                                     ,
                                TDirProcessingInstructionsMap& processingInstructions )
{GUCEF_TRACE;

    // Fetched packages are described by their marker, which records exactly what was unpacked
    CORE::CString packageMarkerPath = CORE::CombinePath( absDir, CPackageManager::FeedMarkerFileName );
    if ( CORE::FileExists( packageMarkerPath ) )
    {
        lines.insert( "P " + relDir + ' ' + GetFileContentHashForInputFingerprint( packageMarkerPath ) );
        return;
    }

    // Dirs are not described on their own: modules are identified by their definition files and platform dirs by the
    // paths of the files in them. This keeps output dirs created by generators from altering the fingerprint
    TStringSet subDirs;
    CORE::CFileSystemIterator fsIterator;
    if ( fsIterator.FindFirst( absDir ) )
    {
        do
        {
            CORE::CString name = fsIterator.GetResourceName();
            if ( ( name != "." ) && ( name != ".." ) )
            {
                if ( fsIterator.IsADirectory() )
                {
                    if ( !IsStringInList( projectInfo.globalDirExcludeList, false, name ) )
                        subDirs.insert( name );
                }
                else
                {
                    CORE::CString relPath = relDir + '/' + name;
                    if ( lcDefinitionFileNames.find( name.Lowercase() ) != lcDefinitionFileNames.end() )
                    {
                        // the content of definition files is read during gathering
                        lines.insert( "H " + relPath + ' ' + GetFileContentHashForInputFingerprint( CORE::CombinePath( absDir, name ) ) );
                    }
                    else
                    {
                        // for source and header files only their presence matters during gathering
                        CORE::CString extension = CORE::ExtractFileExtention( name );
                        if ( IsStringInList( GetSourceFileExtensions(), false, extension ) ||
                             IsStringInList( GetHeaderFileExtensions(), false, extension )  )
                        {
                            lines.insert( "F " + relPath );
                        }
                    }
                }
            }
        }
        while ( fsIterator.FindNext() );
    }

    // Dirs excluded by processing instructions are never gathered from
    ExcludeOrIncludeDirEntriesAsSpecifiedForDir( projectInfo, absDir, subDirs, processingInstructions );

    TStringSet::iterator i = subDirs.begin();
    while ( i != subDirs.end() )
    {
        DescribeDirForInputFingerprint( projectInfo                       ,
                                        CORE::CombinePath( absDir, (*i) ) ,
                                        relDir + '/' + (*i)               ,
                                        lcDefinitionFileNames             ,
                                        lines                             ,
                                        processingInstructions            );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString CDirCrawlingProjectInfoGatherer::GatherThreadPoolName = "ProjectGen.GatherModuleDirs";

/*-------------------------------------------------------------------------*/

namespace {

/** The pool GatherModuleDirs() queues its tasks to: the one asked for, else its own pool, made with a worker per logical CPU */
CORE::ThreadPoolPtr
GetGatherThreadPool( const CORE::CString& threadPoolToUse )
{GUCEF_TRACE;

    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
    if ( !threadPoolToUse.IsNULLOrEmpty() )
        return taskManager.GetOrCreateThreadPool( threadPoolToUse );

    // Sized when made: a pool of others is not resized from here
    CORE::ThreadPoolPtr threadPool = taskManager.GetOrCreateThreadPool( CDirCrawlingProjectInfoGatherer::GatherThreadPoolName, false );
    if ( threadPool.IsNULL() )
    {
        threadPool = taskManager.GetOrCreateThreadPool( CDirCrawlingProjectInfoGatherer::GatherThreadPoolName, true );
        if ( !threadPool.IsNULL() )
            threadPool->SetNrOfWorkerThreadsToLogicalCPUs( 1 );
    }
    return threadPool;
}

}

/*-------------------------------------------------------------------------*/

CDirCrawlingProjectInfoGatherer::CDirCrawlingProjectInfoGatherer( void )
    : CIProjectInfoGatherer()
    , m_threadPool()
    , m_dependencyProjectError( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDirCrawlingProjectInfoGatherer::~CDirCrawlingProjectInfoGatherer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDirCrawlingProjectInfoGatherer::GatherInfo( const TStringVector& rootDirs        ,
                                             CProjectInfoPtr projectInfo          ,
                                             const CORE::CValueList& params       ,
                                             const CORE::CString& threadPoolToUse )
{GUCEF_TRACE;

    try
    {
        m_threadPool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( threadPoolToUse );
        m_threadPool->SetNrOfWorkerThreadsToLogicalCPUs( 1 );
        //m_threadPool->SetDesiredMinNrOfWorkerThreads( 1 );

        CORE::CDateTime start = CORE::CDateTime::NowUTCDateTime();

        // Gather all processing instructions
        TDirProcessingInstructionsMap newProcessingInstructions;
        TStringVector::const_iterator i = rootDirs.begin();
        while ( i != rootDirs.end() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Recursively loading all processing instructions for root directory \"" + (*i) + "\"" );
            LoadAllProcessingInstructions( *projectInfo.GetPointerAlways(), CORE::RelativePath( (*i) ), newProcessingInstructions );
            ++i;
        }
        MergeDirProcessingInstructionsMap( projectInfo->dirProcessingInstructions, newProcessingInstructions, true );
        newProcessingInstructions.clear();

        CORE::CDateTime end = CORE::CDateTime::NowUTCDateTime();

        // Gather all module information
        CORE::CStringSet allModuleDirs;
        CORE::CStringSet packageFeedDirs;
        i = rootDirs.begin();
        while ( i != rootDirs.end() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Identifying all modules for root directory \"" + (*i) + "\"" );

            CORE::CString resolvedPath = CORE::RelativePath( (*i), true );
            projectInfo->rootDirs.push_back( resolvedPath );

            LocateModuleDirsRecursively( *projectInfo.GetPointerAlways(), resolvedPath, allModuleDirs, packageFeedDirs, newProcessingInstructions );

            ++i;
        }
        MergeDirProcessingInstructionsMap( projectInfo->dirProcessingInstructions, newProcessingInstructions, true );

        CORE::CDateTime end2 = CORE::CDateTime::NowUTCDateTime();

        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Gathering processing instructions took " + CORE::ToString( start.GetTimeDifferenceInMillisecondsTowards( end ) ) + "ms" );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Gathering module information took " + CORE::ToString( end.GetTimeDifferenceInMillisecondsTowards( end2 ) ) + "ms" );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Total file discovery took " + CORE::ToString( start.GetTimeDifferenceInMillisecondsTowards( end2 ) ) + "ms" );

        ProcessModuleInformation( m_threadPool, projectInfo, allModuleDirs );

        if ( !LoadDependencyProjects( projectInfo, params ) )
            return false;

        if ( !AddPackagedModules( projectInfo, packageFeedDirs, params ) )
            return false;

        start = CORE::CDateTime::NowUTCDateTime();
        bool bulkProcessSuccess = projectInfo->BulkPostProcessAllModuleInfo();
        end = CORE::CDateTime::NowUTCDateTime();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Bulk post processing of module information took " + CORE::ToString( start.GetTimeDifferenceInMillisecondsTowards( end ) ) + "ms" );
        return bulkProcessSuccess;
    }
    catch ( const timeout_exception& e )
    {    
        GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_NORMAL, "Timeout exception occurred while gathering project info: " + CORE::CString( e.what() ) );
    }
    catch ( const std::exception& e )
    {    
        GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_NORMAL, "Unknown exception occurred while gathering project info: " + CORE::CString( e.what() ) );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDirCrawlingProjectInfoGatherer::ComputeInputFingerprint( const TStringVector& rootDirs   ,
                                                          const CProjectInfo& projectInfo ,
                                                          CORE::CString& fingerprint      )
{GUCEF_TRACE;

    CORE::CDateTime start = CORE::CDateTime::NowUTCDateTime();

    TStringSet lines;
    lines.insert( CORE::CString( "V " ) + g_inputFingerprintFormat );
    projectInfo.GetInputSettingsDescription( lines );

    TStringSet lcDefinitionFileNames;
    GetProjectDefinitionFileNames( lcDefinitionFileNames );

    TDirProcessingInstructionsMap processingInstructions;
    for ( size_t i=0; i<rootDirs.size(); ++i )
    {
        CORE::CString rootDir = CORE::RelativePath( rootDirs[ i ], true );
        if ( !CORE::DirExists( rootDir ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ComputeInputFingerprint: Root dir does not exist: " + rootDir );
            return false;
        }

        // Paths are described relative to the root dir, identified by its index, to keep the fingerprint machine independent
        DescribeDirForInputFingerprint( projectInfo, rootDir, CORE::ToString( i ), lcDefinitionFileNames, lines, processingInstructions );
    }

    CORE::CSha256 sha256;
    TStringSet::iterator n = lines.begin();
    while ( n != lines.end() )
    {
        sha256.Update( (*n).C_String(), (*n).ByteSize() );
        sha256.Update( "\n", 1 );
        ++n;
    }
    UInt8 digest[ CORE::CSha256::DigestSize ];
    sha256.Final( digest );
    fingerprint = CORE::Base16Encode( digest, CORE::CSha256::DigestSize );

    CORE::CDateTime end = CORE::CDateTime::NowUTCDateTime();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ComputeInputFingerprint: Fingerprint " + fingerprint + " over " + CORE::ToString( lines.size() ) +
        " entries took " + CORE::ToString( start.GetTimeDifferenceInMillisecondsTowards( end ) ) + "ms" );
    return true;
}

bool
CDirCrawlingProjectInfoGatherer::LocateModuleDirs( CProjectInfoPtr projectInfo       ,
                                                   const TStringVector& rootDirs     ,
                                                   CORE::CStringSet& moduleDirs      ,
                                                   CORE::CStringSet& packageFeedDirs ,
                                                   bool loadProcessingInstructions   )
{GUCEF_TRACE;

    try
    {
        if ( loadProcessingInstructions )
        {
            TDirProcessingInstructionsMap loadedProcessingInstructions;
            for ( size_t i=0; i<rootDirs.size(); ++i )
                LoadAllProcessingInstructions( *projectInfo.GetPointerAlways(), CORE::RelativePath( rootDirs[ i ] ), loadedProcessingInstructions );
            MergeDirProcessingInstructionsMap( projectInfo->dirProcessingInstructions, loadedProcessingInstructions, true );
        }

        TDirProcessingInstructionsMap newProcessingInstructions;
        for ( size_t i=0; i<rootDirs.size(); ++i )
        {
            CORE::CString resolvedPath = CORE::RelativePath( rootDirs[ i ], true );
            LocateModuleDirsRecursively( *projectInfo.GetPointerAlways(), resolvedPath, moduleDirs, packageFeedDirs, newProcessingInstructions );
        }
        MergeDirProcessingInstructionsMap( projectInfo->dirProcessingInstructions, newProcessingInstructions, true );
        return true;
    }
    catch ( const std::exception& e )
    {
        GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_NORMAL, "Exception occurred while locating module dirs: " + CORE::CString( e.what() ) );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDirCrawlingProjectInfoGatherer::GatherModuleDirs( CProjectInfoPtr projectInfo               ,
                                                   const CORE::CStringSet& moduleDirs        ,
                                                   TModuleDirEntriesMap& entriesPerModuleDir ,
                                                   const CORE::CString& threadPoolToUse      )
{GUCEF_TRACE;

    try
    {
        GUCEF::vector< CORE::CString > dirs;
        GUCEF::vector< TStringToModuleInfoEntryPtrMapPtr > entries;
        GUCEF::vector< TDirProcessingInstructionsMapPtr > instructions;

        CORE::CStringSet::const_iterator d = moduleDirs.begin();
        while ( d != moduleDirs.end() )
        {
            dirs.push_back( (*d) );
            entries.push_back( TStringToModuleInfoEntryPtrMapPtr( GUCEF_NEW TStringToModuleInfoEntryPtrMap() ) );
            instructions.push_back( TDirProcessingInstructionsMapPtr( GUCEF_NEW TDirProcessingInstructionsMap() ) );
            ++d;
        }

        if ( dirs.size() <= 2 )
        {
            // not worth the thread pool
            for ( size_t i=0; i<dirs.size(); ++i )
                ProcessProjectDir( projectInfo, dirs[ i ], entries[ i ], instructions[ i ] );
        }
        else
        {
            CORE::ThreadPoolPtr threadPool = GetGatherThreadPool( threadPoolToUse );
            if ( threadPool.IsNULL() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GatherModuleDirs: The thread pool \"" + threadPoolToUse + "\" is not available" );
                return false;
            }

            if ( threadPool->IsCallingThreadOfThisPool() )
            {
                // The tasks would wait for a worker of the pool the caller occupies
                for ( size_t i=0; i<dirs.size(); ++i )
                    ProcessProjectDir( projectInfo, dirs[ i ], entries[ i ], instructions[ i ] );
            }
            else
            {
                // Only the tasks of this call are waited for: the pool may run other work, which can take any time
                CORE::CFutureResultGroup tasks;
                bool queued = true;
                CORE::CASync asyncTasks( threadPool );
                for ( size_t i=0; i<dirs.size(); ++i )
                {
                    CORE::CFutureResult future = asyncTasks.QueueCallback( &ProcessProjectDir, projectInfo, dirs[ i ], entries[ i ], instructions[ i ] );
                    asyncTasks.ClearChain();
                    if ( future.HasNoFuture() )
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Encountered an error queueing processing task for module dir: " + dirs[ i ] );
                        queued = false;
                        break;
                    }
                    tasks.Add( future );
                }
                if ( !queued )
                    tasks.RequestCancellation();

                // The tasks write to the entries of this call: they are waited for also when the result is not used
                while ( !tasks.AwaitAll( 5000 ) )
                {
                    if ( CORE::IsProcessExiting() )
                        return false;
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Waiting for " + CORE::ToString( tasks.GetPendingCount() ) + " processing tasks to finish for module dirs" );
                }
                if ( !queued )
                    return false;
                if ( !tasks.IsAllReady() || tasks.GetCancelledCount() > 0 )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GatherModuleDirs: " + CORE::ToString( tasks.GetCancelledCount() ) + " of the processing tasks for module dirs did not run to the end" );
                    return false;
                }
            }
        }

        MT::CObjectScopeLock projectInfoWriterLock( projectInfo.GetPointerAlways() );
        for ( size_t i=0; i<dirs.size(); ++i )
        {
            MergeDirProcessingInstructionsMap( projectInfo->dirProcessingInstructions, *instructions[ i ].GetPointer(), true );
            entriesPerModuleDir[ dirs[ i ] ] = *entries[ i ].GetPointer();
        }
        return true;
    }
    catch ( const std::exception& e )
    {
        GUCEF_EXCEPTION_LOG( CORE::LOGLEVEL_NORMAL, "Exception occurred while gathering module dirs: " + CORE::CString( e.what() ) );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDirCrawlingProjectInfoGatherer::LoadDependencyProjects( CProjectInfoPtr projectInfo    ,
                                                         const CORE::CValueList& params )
{GUCEF_TRACE;

    if ( projectInfo.IsNULL() )
        return false;
    bool success = PROJECTGEN::LoadDependencyProjects( *projectInfo.GetPointerAlways(), params );
    m_dependencyProjectError = m_dependencyProjectError || !success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CDirCrawlingProjectInfoGatherer::HasDependencyProjectError( void ) const
{GUCEF_TRACE;

    return m_dependencyProjectError;
}

/*-------------------------------------------------------------------------*/

bool
CDirCrawlingProjectInfoGatherer::AddPackagedModules( CProjectInfoPtr projectInfo             ,
                                                     const CORE::CStringSet& packageFeedDirs ,
                                                     const CORE::CValueList& params          )
{GUCEF_TRACE;

    return PROJECTGEN::AddPackagedModules( projectInfo, packageFeedDirs, params );
}

/*-------------------------------------------------------------------------*/

bool
CDirCrawlingProjectInfoGatherer::ComputeModuleFingerprint( const CProjectInfo& projectInfo ,
                                                           const CORE::CString& moduleDir  ,
                                                           CORE::CString& fingerprint      )
{GUCEF_TRACE;

    if ( !CORE::DirExists( moduleDir ) )
        return false;

    TStringSet lines;
    lines.insert( CORE::CString( "V " ) + g_inputFingerprintFormat );

    TStringSet lcDefinitionFileNames;
    GetProjectDefinitionFileNames( lcDefinitionFileNames );

    TDirProcessingInstructionsMap processingInstructions;
    DescribeDirForInputFingerprint( projectInfo, moduleDir, "M", lcDefinitionFileNames, lines, processingInstructions );

    CORE::CSha256 sha256;
    TStringSet::iterator n = lines.begin();
    while ( n != lines.end() )
    {
        sha256.Update( (*n).C_String(), (*n).ByteSize() );
        sha256.Update( "\n", 1 );
        ++n;
    }
    UInt8 digest[ CORE::CSha256::DigestSize ];
    sha256.Final( digest );
    fingerprint = CORE::Base16Encode( digest, CORE::CSha256::DigestSize );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
