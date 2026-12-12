/*
 *  ProjectGenRpmPackages: ProjectGen plugin which provides packages from Rpm package feeds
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#include "ProjectGenRpmPackages_RepoMetadata.h"
#include "ProjectGenRpmPackages_CRpmPackageProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace RPMPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
FeedAttributeOr( const CPackageFeed& feed, const CORE::CString& name, const CORE::CString& defaultValue )
{GUCEF_TRACE;

    CORE::CString value = feed.GetAttribute( name );
    return value.IsNULLOrEmpty() ? defaultValue : value;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
JoinUrl( const CORE::CString& base, const CORE::CString& path )
{GUCEF_TRACE;

    if ( CIPackageProvider::IsAbsoluteLocation( path ) )
        return path;
    return base.EndsWith( "/" ) ? base + path : base + "/" + path;
}

/*-------------------------------------------------------------------------*/

static std::vector< CORE::CString >
ListSubDirs( const CORE::CString& dir )
{GUCEF_TRACE;

    std::vector< CORE::CString > result;
    CORE::SDI_Data* data = CORE::DI_First_Dir_Entry( dir.C_String() );
    if ( GUCEF_NULL != data )
    {
        do
        {
            if ( 0 == CORE::DI_Is_It_A_File( data ) )
            {
                CORE::CString name = CORE::DI_Name( data );
                if ( name != "." && name != ".." )
                    result.push_back( CORE::CombinePath( dir, name ) );
            }
        }
        while ( 0 != CORE::DI_Next_Dir_Entry( data ) );
        CORE::DI_Cleanup( data );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** The program that decompresses a metadata file by its file name extension, empty when it is not compressed */
static CORE::CString
DecompressorOf( const CORE::CString& fileName )
{GUCEF_TRACE;

    if ( fileName.EndsWith( ".gz" ) )
        return "gzip";
    if ( fileName.EndsWith( ".xz" ) )
        return "xz";
    if ( fileName.EndsWith( ".zst" ) )
        return "zstd";
    if ( fileName.EndsWith( ".bz2" ) )
        return "bzip2";
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRpmPackageProvider::CRpmPackageProvider( void )
    : CIPackageProvider()
    , m_feedType( "rpm" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRpmPackageProvider::~CRpmPackageProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRpmPackageProvider::GetFeedType( void ) const
{GUCEF_TRACE;

    return m_feedType;
}

/*-------------------------------------------------------------------------*/

bool
CRpmPackageProvider::Resolve( const CPackageFeed& feed          ,
                              const CORE::CString& snapshotId   ,
                              const CORE::CString& workDir      ,
                              CPackageSnapshot& snapshot        )
{GUCEF_TRACE;

    if ( !feed.GetAttribute( "SetUrl" ).IsNULLOrEmpty() )
        return ResolveFromSetManifest( feed, snapshotId, workDir, snapshot );

    if ( !snapshotId.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: Feed \"" + feed.name + "\" has no SetUrl, the metadata of a repository has no package sets to pick from" );
        return false;
    }
    return ResolveFromRepoMetadata( feed, workDir, snapshot );
}

/*-------------------------------------------------------------------------*/

bool
CRpmPackageProvider::ResolveFromSetManifest( const CPackageFeed& feed        ,
                                             const CORE::CString& snapshotId ,
                                             const CORE::CString& workDir    ,
                                             CPackageSnapshot& snapshot      )
{GUCEF_TRACE;

    CORE::CString id = snapshotId.IsNULLOrEmpty() ? "latest-" + FeedAttributeOr( feed, "Distribution", "rpm" ) : snapshotId;
    CORE::CString url = feed.GetAttribute( "SetUrl" ).ReplaceSubstr( "{set}", id );
    return ReadPackageSet( feed, url, workDir, snapshot );
}

/*-------------------------------------------------------------------------*/

bool
CRpmPackageProvider::ResolveFromRepoMetadata( const CPackageFeed& feed     ,
                                              const CORE::CString& workDir ,
                                              CPackageSnapshot& snapshot   )
{GUCEF_TRACE;

    CORE::CString baseUrl = feed.GetAttribute( "Url" );
    CORE::CString repomdPath = CORE::CombinePath( workDir, "repomd.xml" );
    if ( !FetchUrl( feed, JoinUrl( baseUrl, "repodata/repomd.xml" ), repomdPath ) )
        return false;

    RPMPACKAGES::SRepoDataFile primary;
    if ( !RPMPACKAGES::ReadRepomd( repomdPath, "primary", primary ) )
        return false;

    CORE::CString compressedName = CORE::ExtractFilename( primary.location );
    CORE::CString compressedPath = CORE::CombinePath( workDir, compressedName );
    if ( !FetchUrl( feed, JoinUrl( baseUrl, primary.location ), compressedPath ) )
        return false;

    // the checksums of the packages come from the primary metadata: it has to be the one repomd.xml names
    const CORE::CString checksum = primary.checksum.Lowercase();
    if ( checksum.StartsWith( "sha256:" ) )
    {
        if ( checksum.SubstrFromRange( 7, checksum.Length() ) != Sha256OfFile( compressedPath ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: The checksum of " + primary.location + " does not match the one in repomd.xml" );
            return false;
        }
    }
    else
    if ( FeedAttributeOr( feed, "AllowUnverifiedMetadata", "false" ).Lowercase() == "true" )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RpmPackageProvider: repomd.xml has no sha256 checksum for " + primary.location +
            ", it is not verified (feed attribute AllowUnverifiedMetadata)" );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: repomd.xml has no sha256 checksum for " + primary.location +
            ", without it the checksums of the packages cannot be trusted (feed attribute AllowUnverifiedMetadata=\"true\" takes it anyway)" );
        return false;
    }

    CORE::CString primaryPath = compressedPath;
    CORE::CString decompressor = DecompressorOf( compressedName );
    if ( !decompressor.IsNULLOrEmpty() )
    {
        std::vector< CORE::CString > args;
        args.push_back( "-d" );
        args.push_back( "-f" );
        args.push_back( compressedPath );
        if ( !RunProgram( decompressor, args ) )
            return false;
        primaryPath = compressedPath.SubstrFromRange( 0, compressedPath.Length() - CORE::ExtractFileExtention( compressedName ).Length() - 1 );
    }

    std::vector< CPackageRecord > packages;
    if ( !RPMPACKAGES::ReadPrimary( primaryPath, FeedAttributeOr( feed, "Architecture", "x86_64" ), packages ) )
        return false;

    snapshot.packages = RPMPACKAGES::SelectNewest( packages );
    if ( snapshot.packages.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: The repository at " + baseUrl + " lists no packages" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRpmPackageProvider::Fetch( const CPackageFeed& feed          ,
                            const CPackageRecord& package     ,
                            const CORE::CString& destFilePath )
{GUCEF_TRACE;

    return FetchUrl( feed, JoinUrl( feed.GetAttribute( "Url" ), package.location ), destFilePath );
}

/*-------------------------------------------------------------------------*/

bool
CRpmPackageProvider::Unpack( const CPackageFeed& feed      ,
                             const CPackageRecord& package ,
                             const CORE::CString& filePath ,
                             const CORE::CString& destDir  )
{GUCEF_TRACE;

    if ( !CORE::CreateDirs( destDir ) )
        return false;

    // The payload of an rpm is a cpio archive. It is written to a file and checked before anything is unpacked: the
    // members stay in the dir, and links point into it (CheckCpioArchive()), so that nothing is written through a link
    const CORE::CString payloadPath = filePath + ".cpio";
    CORE::DeleteFile( payloadPath );
    std::vector< CORE::CString > args;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS )

    // The tar of Windows and macOS is bsdtar (libarchive), which reads an rpm file and writes its payload as cpio
    args.push_back( "-cf" ); args.push_back( payloadPath );
    args.push_back( "--format" ); args.push_back( "newc" );
    args.push_back( "@" + filePath );
    bool success = RunProgram( "tar", args );

    #else

    // Paths reach the shell as arguments, never as part of the script
    args.push_back( "-c" );
    args.push_back( "rpm2cpio \"$1\" > \"$2\"" );
    args.push_back( "unpack" );
    args.push_back( filePath );
    args.push_back( payloadPath );
    bool success = RunProgram( "sh", args );

    #endif

    CORE::CString problem;
    if ( success && !CheckCpioArchive( payloadPath, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "RpmPackageProvider: Refusing " + package.name + " " + package.version + ": " + problem );
        success = false;
    }
    if ( success )
    {
        args.clear();
        #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS )
        args.push_back( "-xf" ); args.push_back( payloadPath ); args.push_back( "-C" ); args.push_back( destDir );
        success = RunProgram( "tar", args );
        #else
        args.push_back( "-idm" ); args.push_back( "--quiet" ); args.push_back( "--no-absolute-filenames" ); args.push_back( "--no-preserve-owner" );
        args.push_back( "-D" ); args.push_back( destDir ); args.push_back( "-F" ); args.push_back( payloadPath );
        success = RunProgram( "cpio", args );
        #endif
    }
    CORE::DeleteFile( payloadPath );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CRpmPackageProvider::Describe( const CPackageFeed& feed      ,
                               const CORE::CString& destDir  ,
                               CPackageContent& content      )
{GUCEF_TRACE;

    // packages which install below /opt/<name>
    std::vector< CORE::CString > roots = ListSubDirs( CORE::CombinePath( destDir, "opt" ) );
    std::vector< CORE::CString >::const_iterator r = roots.begin();
    while ( r != roots.end() )
    {
        content.cmakePrefixDirs.insert( *r );

        CORE::CString libDir = CORE::CombinePath( *r, "lib" );
        if ( CORE::DirExists( libDir ) )
            content.runtimeLibraryDirs.insert( libDir );
        CORE::CString pluginDir = CORE::CombinePath( *r, "plugins" );
        if ( CORE::DirExists( pluginDir ) )
            content.runtimeLibraryDirs.insert( pluginDir );

        std::vector< CORE::CString > shareDirs = ListSubDirs( CORE::CombinePath( *r, "share" ) );
        std::vector< CORE::CString >::const_iterator s = shareDirs.begin();
        while ( s != shareDirs.end() )
        {
            if ( CORE::DirExists( CORE::CombinePath( CORE::CombinePath( *s, "projects" ), "CMake" ) ) )
                content.buildFilesDir = (*s);

            std::vector< CORE::CString > moduleDirs = ListSubDirs( CORE::CombinePath( *s, "modules" ) );
            std::vector< CORE::CString >::const_iterator m = moduleDirs.begin();
            while ( m != moduleDirs.end() )
            {
                CORE::CString definitionFile = CORE::CombinePath( *m, "ModuleInfo.xml" );
                if ( CORE::FileExists( definitionFile ) )
                    content.moduleDefinitionFiles.insert( definitionFile );
                ++m;
            }
            ++s;
        }
        ++r;
    }

    // packages which install below /usr, and separate debug symbols
    CORE::CString usrDir = CORE::CombinePath( destDir, "usr" );
    const char* libDirNames[] = { "lib", "lib64" };
    for ( int i = 0; i < 2; ++i )
    {
        CORE::CString usrLibDir = CORE::CombinePath( usrDir, libDirNames[ i ] );
        if ( CORE::DirExists( CORE::CombinePath( usrLibDir, "cmake" ) ) )
            content.cmakePrefixDirs.insert( usrDir );
        CORE::CString debugDir = CORE::CombinePath( usrLibDir, "debug" );
        if ( CORE::DirExists( debugDir ) )
            content.debugSymbolDirs.insert( debugDir );
    }

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace RPMPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
