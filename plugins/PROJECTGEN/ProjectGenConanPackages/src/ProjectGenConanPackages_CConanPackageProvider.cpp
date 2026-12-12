/*
 *  ProjectGenConanPackages: ProjectGen plugin which provides packages from Conan package feeds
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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_DVMD5UTILS_H
#include "dvmd5utils.h"
#define GUCEF_CORE_DVMD5UTILS_H
#endif /* GUCEF_CORE_DVMD5UTILS_H ? */

#include "ProjectGenConanPackages_CConanPackageProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace CONANPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const CORE::CString g_prefixDirName = "conan";

/*-------------------------------------------------------------------------*/

static CORE::CString
FeedAttributeOr( const CPackageFeed& feed, const CORE::CString& name, const CORE::CString& defaultValue )
{GUCEF_TRACE;

    CORE::CString value = feed.GetAttribute( name );
    return value.IsNULLOrEmpty() ? defaultValue : value;
}

/*-------------------------------------------------------------------------*/

static std::vector< CORE::CString >
ListEntries( const CORE::CString& dir, bool dirs )
{GUCEF_TRACE;

    std::vector< CORE::CString > result;
    CORE::SDI_Data* data = CORE::DI_First_Dir_Entry( dir.C_String() );
    if ( GUCEF_NULL != data )
    {
        do
        {
            CORE::CString name = CORE::DI_Name( data );
            if ( name != "." && name != ".." && ( ( 0 == CORE::DI_Is_It_A_File( data ) ) == dirs ) )
                result.push_back( name );
        }
        while ( 0 != CORE::DI_Next_Dir_Entry( data ) );
        CORE::DI_Cleanup( data );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/**
 *  Copies a dir tree into another one, merging with what is there. Symbolic links stay links.
 */
static bool
CopyTree( const CORE::CString& sourceDir, const CORE::CString& destDir )
{GUCEF_TRACE;

    if ( !CORE::CreateDirs( destDir ) )
        return false;

    bool success = true;
    std::vector< CORE::CString > entries = ListEntries( sourceDir, false );
    std::vector< CORE::CString > dirs = ListEntries( sourceDir, true );
    entries.insert( entries.end(), dirs.begin(), dirs.end() );
    std::vector< CORE::CString >::const_iterator i = entries.begin();
    while ( i != entries.end() )
    {
        CORE::CString source = CORE::CombinePath( sourceDir, (*i) );
        CORE::CString dest = CORE::CombinePath( destDir, (*i) );
        CORE::CString target;
        if ( CORE::IsSymbolicLink( source ) && CORE::ReadLink( source, target ) )
        {
            CORE::DeleteFile( dest );
            success = CORE::CreateSymbolicLink( dest, target, CORE::DirExists( source ) ) && success;
        }
        else
        if ( CORE::DirExists( source ) )
            success = CopyTree( source, dest ) && success;
        else
            success = CORE::CopyFile( source, dest, true ) && success;
        ++i;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

/**
 *  The environment a conan call runs in: its own Conan home, and the credentials of the remote. The variables are
 *  given to each conan process only, never set in this process: other threads and other programs do not see them.
 */
class CConanEnvironment
{
    public:

    CConanEnvironment( const CPackageFeed& feed, const CORE::CString& home )
        : m_remote( FeedAttributeOr( feed, "Remote", "gucef-feed" ) )
        , m_program( FeedAttributeOr( feed, "Conan", "conan" ) )
        , m_home( home )
        , m_environment()
        , m_ready( false )
    {GUCEF_TRACE;

        CORE::CString remoteVar = m_remote.Uppercase().ReplaceChar( '-', '_' ).ReplaceChar( '.', '_' );
        m_environment[ "CONAN_HOME" ] = home;
        CORE::CString user = feed.GetAttribute( "User" );
        CORE::CString tokenVar = feed.GetAttribute( "TokenEnvVar" );
        if ( !user.IsNULLOrEmpty() && !tokenVar.IsNULLOrEmpty() )
        {
            m_environment[ "CONAN_LOGIN_USERNAME_" + remoteVar ] = user;
            m_environment[ "CONAN_PASSWORD_" + remoteVar ] = CORE::GetEnv( tokenVar );
        }
        // a conan run asks nothing
        m_environment[ "CONAN_NON_INTERACTIVE" ] = "1";

        if ( CORE::CreateDirs( home ) )
        {
            // a home that has been used before has had the default remote removed already
            std::vector< CORE::CString > args;
            if ( !CORE::FileExists( CORE::CombinePath( home, "remotes.json" ) ) )
            {
                args.push_back( "remote" ); args.push_back( "remove" ); args.push_back( "conancenter" );
                Run( args );
                args.clear();
            }
            args.push_back( "remote" ); args.push_back( "add" ); args.push_back( "--force" ); args.push_back( m_remote ); args.push_back( feed.GetAttribute( "Url" ) );
            m_ready = Run( args );
        }
    }

    bool IsReady( void ) const { return m_ready; }

    const CORE::CString& GetRemote( void ) const { return m_remote; }

    const CORE::CString& GetHome( void ) const { return m_home; }

    bool Run( const std::vector< CORE::CString >& args ) const
    {GUCEF_TRACE;

        return CIPackageProvider::RunProgram( m_program, args, m_environment );
    }

    /**
     *  Restores an archive of "conan cache save" into the Conan home. conan extracts it without checking where the
     *  members go, so the member names are checked first
     */
    bool Restore( const CORE::CString& archivePath ) const
    {GUCEF_TRACE;

        std::vector< CORE::CString > args;
        args.push_back( "-tzf" ); args.push_back( archivePath );
        CORE::CStringMap environment;
        environment[ "LC_ALL" ] = "C";
        std::string listing;
        if ( !CIPackageProvider::RunProgramForOutput( "tar", args, environment, listing ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ConanPackageProvider: Unable to list " + archivePath + ", it is not a Conan cache archive" );
            return false;
        }
        std::vector< CORE::CString > names;
        size_t from = 0;
        while ( from < listing.size() )
        {
            size_t end = listing.find( '\n', from );
            if ( end == std::string::npos )
                end = listing.size();
            std::string name = listing.substr( from, end - from );
            if ( !name.empty() && '\r' == name[ name.size()-1 ] )
                name.erase( name.size()-1 );
            names.push_back( CORE::CString( name ) );
            from = end + 1;
        }
        CORE::CString problem;
        if ( !CIPackageProvider::ValidateArchiveMemberNames( names, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ConanPackageProvider: Refusing " + archivePath + ": " + problem );
            return false;
        }

        args.clear();
        args.push_back( "cache" ); args.push_back( "restore" ); args.push_back( archivePath );
        return Run( args );
    }

    private:

    CConanEnvironment( const CConanEnvironment& src );
    CConanEnvironment& operator=( const CConanEnvironment& src );

    CORE::CString m_remote;
    CORE::CString m_program;
    CORE::CString m_home;
    CORE::CStringMap m_environment;
    bool m_ready;
};

/*-------------------------------------------------------------------------*/

/**
 *  The dir of the package in a Conan home that holds only that one package: <home>/p/<folder>/p. Empty when the home
 *  holds no package or more than one
 */
static CORE::CString
FindPackageFolder( const CORE::CString& home )
{GUCEF_TRACE;

    CORE::CString found;
    CORE::CString packagesDir = CORE::CombinePath( home, "p" );
    std::vector< CORE::CString > folders = ListEntries( packagesDir, true );
    std::vector< CORE::CString >::const_iterator i = folders.begin();
    while ( i != folders.end() )
    {
        CORE::CString candidate = CORE::CombinePath( CORE::CombinePath( packagesDir, (*i) ), "p" );
        if ( CORE::FileExists( CORE::CombinePath( candidate, "conanmanifest.txt" ) ) )
        {
            if ( !found.IsNULLOrEmpty() )
                return CORE::CString::Empty;
            found = candidate;
        }
        ++i;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

/**
 *  The dir for temporary Conan homes of a feed, next to the downloads
 */
static CORE::CString
GetScratchHome( const CORE::CString& dir, const CPackageRecord& package )
{GUCEF_TRACE;

    return CORE::CombinePath( dir, ".conan-" + package.name );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CConanPackageProvider::CConanPackageProvider( void )
    : CIPackageProvider()
    , m_feedType( "conan" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CConanPackageProvider::~CConanPackageProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CConanPackageProvider::GetFeedType( void ) const
{GUCEF_TRACE;

    return m_feedType;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CConanPackageProvider::GetPrefixDirName( void )
{GUCEF_TRACE;

    return g_prefixDirName;
}

/*-------------------------------------------------------------------------*/

bool
CConanPackageProvider::Resolve( const CPackageFeed& feed          ,
                                const CORE::CString& snapshotId   ,
                                const CORE::CString& workDir      ,
                                CPackageSnapshot& snapshot        )
{GUCEF_TRACE;

    if ( feed.GetAttribute( "SetUrl" ).IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ConanPackageProvider: Feed \"" + feed.name + "\" has no SetUrl: a Conan remote has no list of packages that belong together" );
        return false;
    }
    CORE::CString id = snapshotId.IsNULLOrEmpty() ? "latest-conan" : snapshotId;
    return ReadPackageSet( feed, feed.GetAttribute( "SetUrl" ).ReplaceSubstr( "{set}", id ), workDir, snapshot );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CConanPackageProvider::GetPackageFileName( const CPackageRecord& package ) const
{GUCEF_TRACE;

    return package.name + "_" + package.version + ".conan.tgz";
}

/*-------------------------------------------------------------------------*/

bool
CConanPackageProvider::Fetch( const CPackageFeed& feed          ,
                              const CPackageRecord& package     ,
                              const CORE::CString& destFilePath )
{GUCEF_TRACE;

    // the Conan home of the downloads is shared by the packages of the feed, next to the files
    CORE::CString downloadDir = CORE::StripFilename( destFilePath );
    CConanEnvironment conan( feed, CORE::CombinePath( downloadDir, ".conan-downloads" ) );
    if ( !conan.IsReady() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ConanPackageProvider: Unable to run conan, is Conan 2 installed? (feed attribute Conan)" );
        return false;
    }
    std::vector< CORE::CString > args;
    args.push_back( "download" ); args.push_back( package.location ); args.push_back( "-r" ); args.push_back( conan.GetRemote() );
    if ( !conan.Run( args ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ConanPackageProvider: Unable to download " + package.location + " from " + feed.GetAttribute( "Url" ) );
        return false;
    }
    CORE::DeleteFile( destFilePath );
    args.clear();
    args.push_back( "cache" ); args.push_back( "save" ); args.push_back( package.location ); args.push_back( "--file" ); args.push_back( destFilePath );
    return conan.Run( args );
}

/*-------------------------------------------------------------------------*/

bool
CConanPackageProvider::Verify( const CPackageFeed& feed      ,
                               const CPackageRecord& package ,
                               const CORE::CString& filePath )
{GUCEF_TRACE;

    static const CORE::CString prefix = "conan-prev:";
    if ( !package.checksum.StartsWith( prefix ) )
        return CIPackageProvider::Verify( feed, package, filePath );

    // the set names the package revision twice, as checksum and as part of the reference
    CORE::CString revision = package.checksum.CutChars( prefix.Length(), true );
    if ( revision.IsNULLOrEmpty() || !package.location.EndsWith( "#" + revision ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ConanPackageProvider: The checksum of " + package.name + " does not belong to " + package.location );
        return false;
    }

    // The archive is made here, but can be one that was put in the downloads dir: what it holds has to be the package
    // revision the lock names. The archive has to hold exactly that package, its files have to be those of its
    // manifest (conan cache check-integrity), and the manifest has to be the one of the revision
    CORE::CString home = GetScratchHome( CORE::StripFilename( filePath ), package );
    CORE::DeleteDir( home, true );
    bool found = false;
    bool intact = false;
    CORE::CString manifestRevision;
    {
        CConanEnvironment conan( feed, home );
        if ( conan.Restore( filePath ) )
        {
            std::vector< CORE::CString > args;
            args.push_back( "cache" ); args.push_back( "path" ); args.push_back( package.location );
            found = conan.Run( args );
            if ( found )
            {
                args.clear();
                args.push_back( "cache" ); args.push_back( "check-integrity" ); args.push_back( package.location );
                intact = conan.Run( args );
                const CORE::CString packageFolder = FindPackageFolder( home );
                intact = intact && !packageFolder.IsNULLOrEmpty() &&
                         CConanPackageProvider::GetManifestRevision( CORE::CombinePath( packageFolder, "conanmanifest.txt" ), manifestRevision );
            }
        }
    }
    CORE::DeleteDir( home, true );
    if ( !found )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ConanPackageProvider: The archive " + filePath + " does not hold " + package.location );
        return false;
    }
    if ( !intact || manifestRevision != revision.Lowercase() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ConanPackageProvider: The content of " + filePath + " is not package revision " + revision +
            " of " + package.name + ( manifestRevision.IsNULLOrEmpty() ? CORE::CString::Empty : ", its manifest is that of revision " + manifestRevision ) );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CConanPackageProvider::GetManifestRevision( const CORE::CString& manifestPath, CORE::CString& revision )
{GUCEF_TRACE;

    revision.Clear();
    CORE::CString text;
    if ( !CORE::LoadTextFileAsString( manifestPath, text, false, GUCEF_NULL ) )
        return false;

    // Conan: the package revision is the md5 of the "<path>: <md5>" lines of the manifest, each ended by a line end,
    // without the first line, which is the time the manifest was made
    const std::string content = text.STL_String();
    std::string summary;
    size_t from = content.find( '\n' );
    if ( from == std::string::npos )
        return false;
    ++from;
    while ( from < content.size() )
    {
        size_t end = content.find( '\n', from );
        if ( end == std::string::npos )
            end = content.size();
        std::string line = content.substr( from, end - from );
        if ( !line.empty() && '\r' == line[ line.size()-1 ] )
            line.erase( line.size()-1 );
        if ( !line.empty() )
            summary += line + "\n";
        from = end + 1;
    }
    if ( summary.find( '\0' ) != std::string::npos )
        return false;

    CORE::UInt8 digest[ 16 ];
    CORE::md5fromstring( summary.c_str(), digest );
    revision = CORE::Base16Encode( digest, 16 ).Lowercase();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CConanPackageProvider::Unpack( const CPackageFeed& feed      ,
                               const CPackageRecord& package ,
                               const CORE::CString& filePath ,
                               const CORE::CString& destDir  )
{GUCEF_TRACE;

    CORE::CString home = GetScratchHome( destDir, package );
    CORE::DeleteDir( home, true );
    bool success = false;
    {
        CConanEnvironment conan( feed, home );
        success = conan.Restore( filePath );
    }
    if ( success )
    {
        CORE::CString packageFolder = FindPackageFolder( home );
        success = !packageFolder.IsNULLOrEmpty() && CopyTree( packageFolder, CORE::CombinePath( destDir, g_prefixDirName ) );
        if ( !success )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ConanPackageProvider: Unable to unpack " + package.location );
    }
    CORE::DeleteDir( home, true );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CConanPackageProvider::Describe( const CPackageFeed& feed      ,
                                 const CORE::CString& destDir  ,
                                 CPackageContent& content      )
{GUCEF_TRACE;

    // the packages are unpacked together: the layout is that of the install tree of a GUCEF module
    CORE::CString prefix = CORE::CombinePath( destDir, g_prefixDirName );
    if ( !CORE::DirExists( prefix ) )
        return true;

    content.cmakePrefixDirs.insert( prefix );
    CORE::CString libDir = CORE::CombinePath( prefix, "lib" );
    if ( CORE::DirExists( libDir ) )
        content.runtimeLibraryDirs.insert( libDir );
    CORE::CString pluginDir = CORE::CombinePath( prefix, "plugins" );
    if ( CORE::DirExists( pluginDir ) )
        content.runtimeLibraryDirs.insert( pluginDir );
    CORE::CString debugDir = CORE::CombinePath( prefix, "debug" );
    if ( CORE::DirExists( debugDir ) )
        content.debugSymbolDirs.insert( debugDir );

    CORE::CString shareDir = CORE::CombinePath( CORE::CombinePath( prefix, "share" ), "gucef" );
    if ( CORE::DirExists( CORE::CombinePath( CORE::CombinePath( shareDir, "projects" ), "CMake" ) ) )
        content.buildFilesDir = shareDir;
    CORE::CString modulesDir = CORE::CombinePath( shareDir, "modules" );
    std::vector< CORE::CString > moduleDirs = ListEntries( modulesDir, true );
    std::vector< CORE::CString >::const_iterator m = moduleDirs.begin();
    while ( m != moduleDirs.end() )
    {
        CORE::CString definitionFile = CORE::CombinePath( CORE::CombinePath( modulesDir, (*m) ), "ModuleInfo.xml" );
        if ( CORE::FileExists( definitionFile ) )
            content.moduleDefinitionFiles.insert( definitionFile );
        ++m;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CONANPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
