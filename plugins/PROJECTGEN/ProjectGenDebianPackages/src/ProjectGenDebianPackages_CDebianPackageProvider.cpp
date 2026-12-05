/*
 *  ProjectGenDebianPackages: ProjectGen plugin which provides packages from Debian package feeds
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

#include "ProjectGenDebianPackages_CDebianPackageProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace DEBIANPACKAGES {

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

    if ( path.HasSubstr( "://" ) >= 0 || path.StartsWith( "/" ) )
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

/** The package names of a Depends or Provides field: "a (= 1), b | c" gives a, b and c */
static CORE::CStringSet
ParsePackageNames( const CORE::CString& field )
{GUCEF_TRACE;

    CORE::CStringSet names;
    CORE::CString::StringVector entries = field.ReplaceChar( '|', ',' ).ParseElements( ',', false );
    CORE::CString::StringVector::iterator i = entries.begin();
    while ( i != entries.end() )
    {
        CORE::CString name = (*i).Trim( true ).Trim( false );
        CORE::Int32 end = name.HasChar( ' ' );
        if ( end > 0 )
            name = name.SubstrFromRange( 0, (CORE::UInt32) end );
        end = name.HasChar( '(' );
        if ( end > 0 )
            name = name.SubstrFromRange( 0, (CORE::UInt32) end );
        end = name.HasChar( ':' );
        if ( end > 0 )
            name = name.SubstrFromRange( 0, (CORE::UInt32) end );
        if ( !name.IsNULLOrEmpty() )
            names.insert( name );
        ++i;
    }
    return names;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDebianPackageProvider::CDebianPackageProvider( void )
    : CIPackageProvider()
    , m_feedType( "debian" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDebianPackageProvider::~CDebianPackageProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDebianPackageProvider::GetFeedType( void ) const
{GUCEF_TRACE;

    return m_feedType;
}

/*-------------------------------------------------------------------------*/

bool
CDebianPackageProvider::Resolve( const CPackageFeed& feed          ,
                                 const CORE::CString& snapshotId   ,
                                 const CORE::CString& workDir      ,
                                 CPackageSnapshot& snapshot        )
{GUCEF_TRACE;

    if ( !feed.GetAttribute( "SetUrl" ).IsNULLOrEmpty() )
        return ResolveFromSetManifest( feed, snapshotId, workDir, snapshot );

    if ( !snapshotId.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DebianPackageProvider: Feed \"" + feed.name + "\" has no SetUrl, an apt index has no package sets to pick from" );
        return false;
    }
    return ResolveFromAptIndex( feed, workDir, snapshot );
}

/*-------------------------------------------------------------------------*/

bool
CDebianPackageProvider::ResolveFromSetManifest( const CPackageFeed& feed        ,
                                                const CORE::CString& snapshotId ,
                                                const CORE::CString& workDir    ,
                                                CPackageSnapshot& snapshot      )
{GUCEF_TRACE;

    CORE::CString id = snapshotId.IsNULLOrEmpty() ? "latest-" + feed.GetAttribute( "Distribution" ) : snapshotId;
    CORE::CString url = feed.GetAttribute( "SetUrl" ).ReplaceSubstr( "{set}", id );
    CORE::CString manifestPath = CORE::CombinePath( workDir, "set.xml" );
    if ( !FetchUrl( feed, url, manifestPath ) )
        return false;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec = GetXmlDStoreCodec();
    CORE::CDataNode document;
    if ( codec.IsNULL() || !codec->BuildDataTree( &document, manifestPath ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DebianPackageProvider: Unable to read the package set from " + url );
        return false;
    }
    const CORE::CDataNode* root = document.GetName() == "PackageSet" ? &document : document.Find( "PackageSet" );
    if ( GUCEF_NULL == root )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DebianPackageProvider: What " + url + " returns is not a package set" );
        return false;
    }

    snapshot.id = root->GetAttributeValueOrChildValueByName( "Snapshot" ).AsString();
    snapshot.sourceRevision = root->GetAttributeValueOrChildValueByName( "SourceRevision" ).AsString();

    CORE::CDataNode::const_iterator i = root->ConstBegin();
    while ( i != root->ConstEnd() )
    {
        const CORE::CDataNode* node = (*i);
        if ( node->GetName() == "Package" )
        {
            CPackageRecord package;
            package.name = node->GetAttributeValueOrChildValueByName( "Name" ).AsString();
            package.version = node->GetAttributeValueOrChildValueByName( "Version" ).AsString();
            package.location = node->GetAttributeValueOrChildValueByName( "Location" ).AsString();
            package.checksum = node->GetAttributeValueOrChildValueByName( "Checksum" ).AsString();
            package.modules = node->GetAttributeValueOrChildValueByName( "Modules" ).AsString().ParseUniqueElements( ';', false );
            package.dependencies = node->GetAttributeValueOrChildValueByName( "Depends" ).AsString().ParseUniqueElements( ';', false );
            package.provides = node->GetAttributeValueOrChildValueByName( "Provides" ).AsString().ParseUniqueElements( ';', false );
            package.isBuildTool = node->GetAttributeValueOrChildValueByName( "Tool" ).AsString() == "true";
            snapshot.packages.push_back( package );
        }
        ++i;
    }

    if ( snapshot.id.IsNULLOrEmpty() || snapshot.packages.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DebianPackageProvider: The package set at " + url + " is empty or has no id" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDebianPackageProvider::ResolveFromAptIndex( const CPackageFeed& feed     ,
                                             const CORE::CString& workDir ,
                                             CPackageSnapshot& snapshot   )
{GUCEF_TRACE;

    CORE::CString url = JoinUrl( feed.GetAttribute( "Url" ), "dists/" + feed.GetAttribute( "Distribution" ) + "/" +
        FeedAttributeOr( feed, "Component", "main" ) + "/binary-" + FeedAttributeOr( feed, "Architecture", "amd64" ) + "/Packages" );
    CORE::CString indexPath = CORE::CombinePath( workDir, "Packages" );
    CORE::CString index;
    if ( !FetchUrl( feed, url, indexPath ) || !CORE::LoadTextFileAsString( indexPath, index, true, "\n" ) )
        return false;

    typedef std::map< CORE::CString, CPackageRecord > TStringToPackageMap;
    TStringToPackageMap newest;

    CPackageRecord package;
    CORE::CString::StringVector lines = index.ParseElements( '\n', true );
    lines.push_back( CORE::CString() );
    CORE::CString::StringVector::iterator i = lines.begin();
    while ( i != lines.end() )
    {
        const CORE::CString& line = (*i);
        ++i;

        if ( line.Trim( true ).IsNULLOrEmpty() )
        {
            if ( !package.name.IsNULLOrEmpty() && !package.version.IsNULLOrEmpty() )
            {
                TStringToPackageMap::iterator existing = newest.find( package.name );
                bool isNewer = existing == newest.end();
                if ( !isNewer )
                {
                    // dpkg decides the order of versions
                    CORE::CProcess process;
                    CORE::CProcess::TStringVector args;
                    args.push_back( "--compare-versions" );
                    args.push_back( package.version );
                    args.push_back( "gt" );
                    args.push_back( (*existing).second.version );
                    CORE::Int32 exitCode = -1;
                    if ( !process.Launch( "dpkg", args ) || !process.WaitForExit( 60000, exitCode ) )
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DebianPackageProvider: Unable to run dpkg to compare package versions" );
                        return false;
                    }
                    isNewer = 0 == exitCode;
                }
                if ( isNewer )
                    newest[ package.name ] = package;
            }
            package = CPackageRecord();
            continue;
        }

        CORE::Int32 colon = line.HasChar( ':' );
        if ( colon <= 0 || ' ' == line.C_String()[ 0 ] )
            continue;
        CORE::CString key = line.SubstrFromRange( 0, (CORE::UInt32) colon );
        CORE::CString value = line.SubstrFromRange( (CORE::UInt32) colon+1, line.Length() ).Trim( true ).Trim( false );

        if ( key == "Package" )
            package.name = value;
        else
        if ( key == "Version" )
            package.version = value;
        else
        if ( key == "Filename" )
            package.location = value;
        else
        if ( key == "SHA256" )
            package.checksum = "sha256:" + value;
        else
        if ( key == "Depends" || key == "Pre-Depends" )
        {
            CORE::CStringSet names = ParsePackageNames( value );
            package.dependencies.insert( names.begin(), names.end() );
        }
        else
        if ( key == "Provides" )
            package.provides = ParsePackageNames( value );
        else
        if ( key == "Gucef-Modules" )
            package.modules = ParsePackageNames( value );
    }

    TStringToPackageMap::const_iterator p = newest.begin();
    while ( p != newest.end() )
    {
        snapshot.packages.push_back( (*p).second );
        ++p;
    }
    if ( snapshot.packages.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "DebianPackageProvider: The index at " + url + " lists no packages" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDebianPackageProvider::Fetch( const CPackageFeed& feed          ,
                               const CPackageRecord& package     ,
                               const CORE::CString& destFilePath )
{GUCEF_TRACE;

    return FetchUrl( feed, JoinUrl( feed.GetAttribute( "Url" ), package.location ), destFilePath );
}

/*-------------------------------------------------------------------------*/

bool
CDebianPackageProvider::Unpack( const CPackageFeed& feed      ,
                                const CPackageRecord& package ,
                                const CORE::CString& filePath ,
                                const CORE::CString& destDir  )
{GUCEF_TRACE;

    std::vector< CORE::CString > args;
    args.push_back( "-x" );
    args.push_back( filePath );
    args.push_back( destDir );
    return RunProgram( "dpkg-deb", args );
}

/*-------------------------------------------------------------------------*/

bool
CDebianPackageProvider::Describe( const CPackageFeed& feed      ,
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
    CORE::CString usrLibDir = CORE::CombinePath( CORE::CombinePath( destDir, "usr" ), "lib" );
    if ( CORE::DirExists( CORE::CombinePath( usrLibDir, "cmake" ) ) )
        content.cmakePrefixDirs.insert( CORE::CombinePath( destDir, "usr" ) );
    CORE::CString debugDir = CORE::CombinePath( usrLibDir, "debug" );
    if ( CORE::DirExists( debugDir ) )
        content.debugSymbolDirs.insert( debugDir );

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEBIANPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
