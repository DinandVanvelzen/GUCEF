/*
 *  ProjectGen: Library to generate module/project files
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_PROJECTGEN_CXMLPROJECTGENERATOR_H
#include "gucefProjectGen_CXmlProjectGenerator.h"
#define GUCEF_PROJECTGEN_CXMLPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CXMLPROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H
#include "gucefProjectGen_CCMakeProjectGenerator.h"
#define GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CANDROIDMAKEFILEGENERATOR_H
#include "gucefProjectGen_CAndroidMakefileGenerator.h"
#define GUCEF_PROJECTGEN_CANDROIDMAKEFILEGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CANDROIDMAKEFILEGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CANDROIDGRADLEPROJECTGENERATOR_H
#include "gucefProjectGen_CAndroidGradleProjectGenerator.h"
#define GUCEF_PROJECTGEN_CANDROIDGRADLEPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CANDROIDGRADLEPROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CPREMAKE4PROJECTGENERATOR_H
#include "gucefProjectGen_CPremake4ProjectGenerator.h"
#define GUCEF_PROJECTGEN_CPREMAKE4PROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CPREMAKE4PROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CPREMAKE5PROJECTGENERATOR_H
#include "gucefProjectGen_CPremake5ProjectGenerator.h"
#define GUCEF_PROJECTGEN_CPREMAKE5PROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CPREMAKE5PROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H
#include "gucefProjectGen_CConanRecipeGenerator.h"
#define GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CCIHELPERGENERATOR_H
#include "gucefProjectGen_CCIHelperGenerator.h"
#define GUCEF_PROJECTGEN_CCIHELPERGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CCIHELPERGENERATOR_H ? */

#include "gucefProjectGen_CScratchGeneration.h"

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

namespace {

CORE::CString
NormalizePath( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString result = path.ReplaceChar( '\\', '/' );
    while ( result.Length() > 1 && result[ result.Length()-1 ] == '/' )
        result = result.CutChars( 1, false );
    return result;
}

/*-------------------------------------------------------------------------*/

bool
IsPathAtOrBelow( const CORE::CString& path, const CORE::CString& dir )
{GUCEF_TRACE;

    if ( path == dir )
        return true;
    return path.Length() > dir.Length() && 0 == path.HasSubstr( dir + "/", true );
}

/*-------------------------------------------------------------------------*/

/** The files the generators write in a module dir: they are made in the scratch dir, not copied */
bool
IsGeneratedModuleFileName( const CORE::CString& lcName )
{GUCEF_TRACE;

    return lcName == "cmakelists.txt" || lcName == "premake4.lua" || lcName == "premake5.lua";
}

/*-------------------------------------------------------------------------*/

bool
IsKeyOfTemplateLocation( const CORE::CString& key )
{GUCEF_TRACE;

    return 0 <= key.Lowercase().HasSubstr( "template", true );
}

/*-------------------------------------------------------------------------*/

class CPathMapping
{
    public:

    CORE::CString treePrefix;
    CORE::CString scratchPrefix;
};
typedef GUCEF::vector< CPathMapping > TPathMappings;

/** The path of the scratch dir that is the place of the path in the tree; the path itself when it is not in the tree dirs */
CORE::CString
MapToScratch( const TPathMappings& mappings, const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString normalized = NormalizePath( path );
    for ( size_t i=0; i<mappings.size(); ++i )
        if ( IsPathAtOrBelow( normalized, mappings[ i ].treePrefix ) )
            return mappings[ i ].scratchPrefix + normalized.CutChars( mappings[ i ].treePrefix.Length(), true );
    return path;
}

/*-------------------------------------------------------------------------*/

CORE::CString
MapToTree( const TPathMappings& mappings, const CORE::CString& scratchPath )
{GUCEF_TRACE;

    CORE::CString normalized = NormalizePath( scratchPath );
    for ( size_t i=0; i<mappings.size(); ++i )
        if ( IsPathAtOrBelow( normalized, mappings[ i ].scratchPrefix ) )
            return mappings[ i ].treePrefix + normalized.CutChars( mappings[ i ].scratchPrefix.Length(), true );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
ListDirEntries( const CORE::CString& dir, CORE::CString::StringVector& subDirs, CORE::CString::StringVector& files )
{GUCEF_TRACE;

    CORE::CFileSystemIterator fsIterator;
    if ( fsIterator.FindFirst( dir ) )
    {
        do
        {
            CORE::CString name = fsIterator.GetResourceName();
            if ( name == "." || name == ".." )
                continue;
            if ( fsIterator.IsSymlink() )
                continue;
            if ( fsIterator.IsADirectory() )
                subDirs.push_back( name );
            else
                files.push_back( name );
        }
        while ( fsIterator.FindNext() );
    }
}

/*-------------------------------------------------------------------------*/

void
CollectFilesRecursively( const CORE::CString& dir, CORE::CString::StringVector& allFiles )
{GUCEF_TRACE;

    CORE::CString::StringVector subDirs;
    CORE::CString::StringVector files;
    ListDirEntries( dir, subDirs, files );
    for ( size_t i=0; i<files.size(); ++i )
        allFiles.push_back( CORE::CombinePath( dir, files[ i ] ) );
    for ( size_t i=0; i<subDirs.size(); ++i )
        CollectFilesRecursively( CORE::CombinePath( dir, subDirs[ i ] ), allFiles );
}

/*-------------------------------------------------------------------------*/

/** The file Generate() puts in a scratch dir it made: only a dir with it is emptied as a scratch dir */
const char* ScratchMarkerFileName = ".projectgen-scratch";
const char* ScratchMarkerContent = "A scratch dir of ProjectGen: its content is deleted on the next generation\n";

/*-------------------------------------------------------------------------*/

/** Whether the dir has no entries at all, links included */
bool
IsDirEmpty( const CORE::CString& dir )
{GUCEF_TRACE;

    CORE::CFileSystemIterator fsIterator;
    if ( fsIterator.FindFirst( dir ) )
    {
        do
        {
            CORE::CString name = fsIterator.GetResourceName();
            if ( name != "." && name != ".." )
                return false;
        }
        while ( fsIterator.FindNext() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
ShortenLine( const CORE::CString& line )
{GUCEF_TRACE;

    if ( line.Length() > 200 )
        return line.SubstrToIndex( 200, true ) + "...";
    return line;
}

/*-------------------------------------------------------------------------*/

/** Compares the content of 2 files; false when they are different or cannot be read */
bool
CompareFiles( const CORE::CString& treePath, const CORE::CString& scratchPath, CGeneratedFileDifference& difference )
{GUCEF_TRACE;

    CORE::CDynamicBuffer treeContent;
    CORE::CDynamicBuffer scratchContent;
    if ( !treeContent.LoadContentFromFile( treePath ) )
        return false;
    if ( !scratchContent.LoadContentFromFile( scratchPath ) )
        return false;

    const UInt32 treeSize = treeContent.GetDataSize();
    const UInt32 scratchSize = scratchContent.GetDataSize();
    if ( treeSize == scratchSize && ( 0 == treeSize || 0 == memcmp( treeContent.GetConstBufferPtr(), scratchContent.GetConstBufferPtr(), treeSize ) ) )
        return true;

    // find the first differing line for the report
    const char* a = treeSize > 0 ? static_cast< const char* >( treeContent.GetConstBufferPtr() ) : "";
    const char* b = scratchSize > 0 ? static_cast< const char* >( scratchContent.GetConstBufferPtr() ) : "";
    UInt32 line = 1;
    UInt32 lineStartA = 0;
    UInt32 lineStartB = 0;
    UInt32 i = 0;
    const UInt32 common = treeSize < scratchSize ? treeSize : scratchSize;
    while ( i < common && a[ i ] == b[ i ] )
    {
        if ( a[ i ] == '\n' )
        {
            ++line;
            lineStartA = lineStartB = i + 1;
        }
        ++i;
    }
    UInt32 endA = lineStartA;
    while ( endA < treeSize && a[ endA ] != '\n' && a[ endA ] != '\r' )
        ++endA;
    UInt32 endB = lineStartB;
    while ( endB < scratchSize && b[ endB ] != '\n' && b[ endB ] != '\r' )
        ++endB;
    difference.firstDifferingLine = line;
    difference.treeLine = ShortenLine( CORE::CString( a + lineStartA, endA - lineStartA ) );
    difference.generatedLine = ShortenLine( CORE::CString( b + lineStartB, endB - lineStartB ) );
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGeneratedFileDifference::CGeneratedFileDifference( void )
    : kind( KIND_MISSING )
    , treePath()
    , scratchPath()
    , moduleDir()
    , firstDifferingLine( 0 )
    , treeLine()
    , generatedLine()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CScratchGenerationResult::CScratchGenerationResult( void )
    : generated( false )
    , scratchDir()
    , generatorsRun()
    , generatorsSkipped()
    , filesCompared( 0 )
    , differences()
    , revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CScratchGeneration::CScratchGeneration( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CScratchGeneration::~CScratchGeneration()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CScratchGeneration::IsGeneratorSupported( const CORE::CString& generatorName )
{GUCEF_TRACE;

    const CORE::CString name = generatorName.Lowercase();
    return name == "xml" || name == "cmake" || name == "androidmake" || name == "androidgradle" || name == "premake4" || name == "premake5" ||
           name == "conan" || name == "cihelper";
}

/*-------------------------------------------------------------------------*/

bool
CScratchGeneration::Generate( const CIncrementalProjectInfo& info            ,
                              const CORE::CValueList& params                 ,
                              const CORE::CString::StringVector& generators  ,
                              const CORE::CString& scratchDirParam           ,
                              CScratchGenerationResult& result               ,
                              CORE::CString& problem                         ) const
{GUCEF_TRACE;

    result = CScratchGenerationResult();

    const TStringVector roots = info.GetResolvedRootDirs();
    if ( roots.empty() )
    {
        problem = "there are no root dirs";
        return false;
    }
    if ( scratchDirParam.IsNULLOrEmpty() )
    {
        problem = "no scratch dir";
        return false;
    }
    const CORE::CString scratchDir = NormalizePath( CORE::RelativePath( scratchDirParam, true ) );
    if ( scratchDir.Length() < 2 )
    {
        problem = "the scratch dir \"" + scratchDir + "\" is not a usable dir";
        return false;
    }
    for ( size_t i=0; i<roots.size(); ++i )
    {
        if ( IsPathAtOrBelow( scratchDir, NormalizePath( roots[ i ] ) ) || IsPathAtOrBelow( NormalizePath( roots[ i ] ), scratchDir ) )
        {
            problem = "the scratch dir \"" + scratchDir + "\" is, is in or holds the root dir \"" + roots[ i ] + "\"";
            return false;
        }
    }

    // outputDir may be outside of the root dirs, but not where the scratch dir is
    CORE::CString outputDir = NormalizePath( CORE::RelativePath( params.GetValueAlways( "outputDir" ).AsString(), true ) );
    if ( !outputDir.IsNULLOrEmpty() && ( IsPathAtOrBelow( outputDir, scratchDir ) || IsPathAtOrBelow( scratchDir, outputDir ) ) )
    {
        problem = "the scratch dir \"" + scratchDir + "\" is, is in or holds the output dir \"" + outputDir + "\"";
        return false;
    }

    // The scratch dir is emptied: only when it is one this code made, or holds nothing
    const CORE::CString markerPath = scratchDir + "/" + ScratchMarkerFileName;
    if ( CORE::DirExists( scratchDir ) && !IsDirEmpty( scratchDir ) )
    {
        if ( !CORE::FileExists( markerPath ) || CORE::IsSymbolicLink( markerPath ) )
        {
            problem = "the scratch dir \"" + scratchDir + "\" holds files and is not a scratch dir of ProjectGen (it has no " +
                      ScratchMarkerFileName + "), it is not emptied";
            return false;
        }
        if ( !CORE::DeleteDir( scratchDir, true ) )
        {
            problem = "the scratch dir \"" + scratchDir + "\" cannot be emptied";
            return false;
        }
    }
    if ( !CORE::CreateDirs( scratchDir + "/x" ) && !CORE::DirExists( scratchDir ) )
    {
        problem = "the scratch dir \"" + scratchDir + "\" cannot be made";
        return false;
    }
    if ( !CORE::WriteStringAsTextFile( markerPath, ScratchMarkerContent ) )
    {
        problem = "the scratch dir \"" + scratchDir + "\" cannot be marked as one";
        return false;
    }

    TPathMappings mappings;
    TStringVector scratchRoots;
    for ( size_t i=0; i<roots.size(); ++i )
    {
        CPathMapping mapping;
        mapping.treePrefix = NormalizePath( roots[ i ] );
        mapping.scratchPrefix = scratchDir + "/root" + CORE::ToString( i );
        mappings.push_back( mapping );
        scratchRoots.push_back( mapping.scratchPrefix );
        CORE::CreateDirs( mapping.scratchPrefix + "/x" );
    }
    bool outputDirInRoots = outputDir.IsNULLOrEmpty();
    for ( size_t i=0; i<roots.size(); ++i )
        if ( IsPathAtOrBelow( outputDir, NormalizePath( roots[ i ] ) ) )
            outputDirInRoots = true;
    if ( !outputDirInRoots )
    {
        CPathMapping mapping;
        mapping.treePrefix = outputDir;
        mapping.scratchPrefix = scratchDir + "/output";
        mappings.push_back( mapping );
        CORE::CreateDirs( mapping.scratchPrefix + "/x" );
    }

    // The module dirs as the generators read them
    const CORE::CStringSet moduleDirs = info.GetModuleDirs();
    for ( CORE::CStringSet::const_iterator d = moduleDirs.begin(); d != moduleDirs.end(); ++d )
    {
        const CORE::CString scratchModuleDir = MapToScratch( mappings, (*d) );
        if ( scratchModuleDir == (*d) )
            continue;
        CORE::CreateDirs( scratchModuleDir + "/x" );

        CORE::CString::StringVector subDirs;
        CORE::CString::StringVector files;
        ListDirEntries( (*d), subDirs, files );
        for ( size_t f=0; f<files.size(); ++f )
        {
            if ( !IsGeneratedModuleFileName( files[ f ].Lowercase() ) )
                CORE::CopyFile( CORE::CombinePath( (*d), files[ f ] ), CORE::CombinePath( scratchModuleDir, files[ f ] ), true );
        }
    }

    // The params with the places in the tree pointed to the scratch dir
    CORE::CValueList scratchParams;
    scratchParams.SetAllowDuplicates( false );
    scratchParams.SetAllowMultipleValues( true );
    for ( CORE::CValueList::TValueMap::const_iterator p = params.GetDataBeginIterator(); p != params.GetDataEndIterator(); ++p )
    {
        const CORE::CString key = (*p).first.AsString();
        for ( size_t v=0; v<(*p).second.size(); ++v )
        {
            CORE::CString value = (*p).second[ v ].AsString();
            if ( !value.IsNULLOrEmpty() && !IsKeyOfTemplateLocation( key ) && key != "logfile" && 0 > value.HasSubstr( "ENVVAR:PM", true ) )
            {
                CORE::CString resolved = NormalizePath( CORE::RelativePath( value, true ) );
                if ( CORE::IsAbsolutePath( resolved ) )
                {
                    CORE::CString mapped = MapToScratch( mappings, resolved );
                    if ( mapped != resolved )
                        value = mapped;
                }
            }
            scratchParams.Set( key, value );
        }
    }
    if ( outputDir.IsNULLOrEmpty() )
        scratchParams.Set( "outputDir", scratchRoots[ 0 ] );

    CProjectInfoPtr projectInfo = info.BuildProjectInfo( &scratchRoots );
    if ( projectInfo.IsNULL() )
    {
        problem = "no project information";
        return false;
    }
    const CORE::CString scratchOutputDir = scratchParams.GetValueAlways( "outputDir" ).AsString();
    CORE::CreateDirs( scratchOutputDir + "/x" );

    result.revision = info.GetRevision();
    const bool addCompileTime = CORE::StringToBool( params.GetValueAlways( "addToolCompileTimeToOutput" ).AsString() );
    for ( size_t g=0; g<generators.size(); ++g )
    {
        const CORE::CString generatorName = generators[ g ].Lowercase();
        if ( !IsGeneratorSupported( generatorName ) )
        {
            result.generatorsSkipped.push_back( generatorName );
            continue;
        }
        result.generatorsRun.push_back( generatorName );
        const CProjectInfo& generateFrom = *projectInfo.GetPointerAlways();
        if ( generatorName == "xml" )
        {
            CXmlProjectGenerator generator;
            generator.GenerateProject( generateFrom, scratchOutputDir, addCompileTime, scratchParams );
        }
        else
        if ( generatorName == "cmake" )
        {
            CCMakeProjectGenerator generator;
            generator.GenerateProject( generateFrom, scratchOutputDir, addCompileTime, scratchParams );
        }
        else
        if ( generatorName == "androidmake" )
        {
            CAndroidMakefileGenerator generator;
            generator.GenerateProject( generateFrom, scratchOutputDir, addCompileTime, scratchParams );
        }
        else
        if ( generatorName == "androidgradle" )
        {
            CAndroidGradleProjectGenerator generator;
            generator.GenerateProject( generateFrom, scratchOutputDir, addCompileTime, scratchParams );
        }
        else
        if ( generatorName == "premake4" )
        {
            CPremake4ProjectGenerator generator;
            generator.GenerateProject( generateFrom, scratchOutputDir, addCompileTime, scratchParams );
        }
        else
        if ( generatorName == "premake5" )
        {
            CPremake5ProjectGenerator generator;
            generator.GenerateProject( generateFrom, scratchOutputDir, addCompileTime, scratchParams );
        }
        else
        if ( generatorName == "conan" )
        {
            CConanRecipeGenerator generator;
            generator.GenerateProject( generateFrom, scratchOutputDir, addCompileTime, scratchParams );
        }
        else
        if ( generatorName == "cihelper" )
        {
            CCIHelperGenerator generator;
            generator.GenerateProject( generateFrom, scratchOutputDir, addCompileTime, scratchParams );
        }
    }
    result.generated = true;
    result.scratchDir = scratchDir;

    // What the generators wrote against what is in the tree
    CORE::CString::StringVector scratchFiles;
    CollectFilesRecursively( scratchDir, scratchFiles );
    for ( size_t f=0; f<scratchFiles.size(); ++f )
    {
        const CORE::CString scratchPath = NormalizePath( scratchFiles[ f ] );
        const CORE::CString treePath = MapToTree( mappings, scratchPath );
        if ( treePath.IsNULLOrEmpty() )
            continue;

        ++result.filesCompared;
        CGeneratedFileDifference difference;
        difference.treePath = treePath;
        difference.scratchPath = scratchPath;
        const CORE::CString parentDir = NormalizePath( CORE::StripFilename( treePath ) );
        if ( moduleDirs.find( parentDir ) != moduleDirs.end() )
            difference.moduleDir = parentDir;

        if ( !CORE::FileExists( treePath ) )
        {
            difference.kind = CGeneratedFileDifference::KIND_MISSING;
            result.differences.push_back( difference );
        }
        else
        if ( !CompareFiles( treePath, scratchPath, difference ) )
        {
            difference.kind = CGeneratedFileDifference::KIND_DIFFERS;
            result.differences.push_back( difference );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CScratchGeneration::WriteDifferencesToTree( const CScratchGenerationResult& result    ,
                                            const CORE::CStringSet* onlyModuleDirs    ,
                                            CORE::CString::StringVector& writtenPaths ,
                                            CORE::CString& problem                    )
{GUCEF_TRACE;

    bool totalSuccess = true;
    for ( size_t i=0; i<result.differences.size(); ++i )
    {
        const CGeneratedFileDifference& difference = result.differences[ i ];
        if ( NULL != onlyModuleDirs && !difference.moduleDir.IsNULLOrEmpty() && onlyModuleDirs->find( difference.moduleDir ) == onlyModuleDirs->end() )
            continue;

        CORE::CDynamicBuffer content;
        if ( !content.LoadContentFromFile( difference.scratchPath ) )
        {
            problem = "cannot read the generated file " + difference.scratchPath;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CScratchGeneration: " + problem );
            totalSuccess = false;
            continue;
        }
        const bool dirsOk = CORE::CreatePathDirectories( difference.treePath );
        if ( !dirsOk || !CORE::WriteFileAtomically( difference.treePath, content, true ) )
        {
            problem = "cannot write " + difference.treePath + ( dirsOk ? " (writing failed, " + CORE::UInt32ToString( content.GetDataSize() ) + " bytes)" : CORE::CString( " (dirs)" ) );
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CScratchGeneration: " + problem );
            totalSuccess = false;
            continue;
        }
        writtenPaths.push_back( difference.treePath );
    }
    return totalSuccess;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
