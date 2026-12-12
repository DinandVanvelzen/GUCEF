/*
 *  ProjectGenMavenPackages: ProjectGen plugin which provides packages from Maven repositories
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

#include <algorithm>

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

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

#ifndef GUCEF_PROJECTGEN_CZIPARCHIVE_H
#include "gucefProjectGen_CZipArchive.h"
#define GUCEF_PROJECTGEN_CZIPARCHIVE_H
#endif /* GUCEF_PROJECTGEN_CZIPARCHIVE_H ? */

#include "ProjectGenMavenPackages_CMavenPackageProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace MAVENPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* PrefabDirName = "prefab";
const char* AbiLibDirPrefix = "android.";

/*-------------------------------------------------------------------------*/

std::vector< CORE::CString >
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
    std::sort( result.begin(), result.end() );
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
JoinUrl( const CORE::CString& base, const CORE::CString& location )
{GUCEF_TRACE;

    if ( CIPackageProvider::IsAbsoluteLocation( location ) )
        return location;
    CORE::CString joined = base;
    if ( !joined.IsNULLOrEmpty() && joined[ joined.Length()-1 ] != '/' )
        joined += '/';
    return joined + location;
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetOption( const CPackageFeed::SRequirement& definition, const CORE::CString& name, const CORE::CString& defaultValue )
{GUCEF_TRACE;

    CORE::CStringMap::const_iterator i = definition.options.find( name );
    if ( i == definition.options.end() || (*i).second.IsNULLOrEmpty() )
        return defaultValue;
    return (*i).second;
}

/*-------------------------------------------------------------------------*/

/** The part of a file name before its extension, without the "lib" prefix */
CORE::CString
GetLibraryLinkName( const CORE::CString& fileName )
{GUCEF_TRACE;

    CORE::CString name = fileName;
    Int32 dot = name.HasChar( '.', false );
    if ( dot > 0 )
        name = name.SubstrFromRange( 0, (UInt32) dot );
    if ( name.Length() > 3 && 0 == name.HasSubstr( "lib", true ) )
        name = name.SubstrFromRange( 3, name.Length() );
    return name;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMavenPackageProvider::CMavenPackageProvider( void )
    : CIPackageProvider()
    , m_feedType( "maven" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMavenPackageProvider::~CMavenPackageProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMavenPackageProvider::GetFeedType( void ) const
{GUCEF_TRACE;

    return m_feedType;
}

/*-------------------------------------------------------------------------*/

bool
CMavenPackageProvider::ServesPackageDefinitions( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMavenPackageProvider::IsPlainPart( const CORE::CString& part )
{GUCEF_TRACE;

    if ( part.IsNULLOrEmpty() || part[ 0 ] == '.' )
        return false;
    for ( UInt32 i=0; i<part.Length(); ++i )
    {
        const char c = part[ i ];
        const bool plain = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) ||
                           c == '.' || c == '-' || c == '_' || c == '+';
        if ( !plain )
            return false;
    }
    // no part of a path that leaves its dir
    return 0 > part.HasSubstr( "..", true );
}

/*-------------------------------------------------------------------------*/

bool
CMavenPackageProvider::SplitPackageName( const CORE::CString& packageName ,
                                         CORE::CString& group             ,
                                         CORE::CString& artifact          )
{GUCEF_TRACE;

    Int32 colon = packageName.HasChar( ':' );
    if ( colon <= 0 || (UInt32) colon+1 >= packageName.Length() )
        return false;
    group = packageName.SubstrFromRange( 0, (UInt32) colon );
    artifact = packageName.SubstrFromRange( (UInt32) colon+1, packageName.Length() );
    return IsPlainPart( group ) && IsPlainPart( artifact );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMavenPackageProvider::GetArtifactLocation( const CORE::CString& group     ,
                                            const CORE::CString& artifact  ,
                                            const CORE::CString& version   ,
                                            const CORE::CString& packaging )
{GUCEF_TRACE;

    return group.ReplaceChar( '.', '/' ) + '/' + artifact + '/' + version + '/' + artifact + '-' + version + '.' + packaging;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMavenPackageProvider::ParseChecksumFile( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CString trimmed = text.Trim( true ).Trim( false );
    UInt32 end = 0;
    while ( end < trimmed.Length() && trimmed[ end ] != ' ' && trimmed[ end ] != '\t' && trimmed[ end ] != '\r' && trimmed[ end ] != '\n' )
        ++end;
    CORE::CString word = trimmed.SubstrFromRange( 0, end ).Lowercase();
    if ( word.Length() != 64 )
        return CORE::CString::Empty;
    for ( UInt32 i=0; i<word.Length(); ++i )
    {
        const char c = word[ i ];
        if ( !( ( c >= '0' && c <= '9' ) || ( c >= 'a' && c <= 'f' ) ) )
            return CORE::CString::Empty;
    }
    return word;
}

/*-------------------------------------------------------------------------*/

std::vector< CORE::CString >
CMavenPackageProvider::GetAbis( const CPackageFeed& feed )
{GUCEF_TRACE;

    CORE::CString abis = feed.GetAttribute( "Abis" );
    if ( abis.IsNULLOrEmpty() )
        abis = "arm64-v8a,x86_64";
    abis = abis.ReplaceChar( ';', ',' );

    std::vector< CORE::CString > result;
    CORE::CString::StringVector parts = abis.ParseElements( ',', false );
    for ( size_t i=0; i<parts.size(); ++i )
    {
        CORE::CString abi = parts[ i ].Trim( true ).Trim( false );
        if ( IsPlainPart( abi ) )
            result.push_back( abi );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CMavenPackageProvider::Resolve( const CPackageFeed& feed          ,
                                const CORE::CString& snapshotId   ,
                                const CORE::CString& workDir      ,
                                CPackageSnapshot& snapshot        )
{GUCEF_TRACE;

    CORE::CString baseUrl = feed.GetAttribute( "Url" );
    if ( baseUrl.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "MavenPackageProvider: Feed " + feed.name + " has no Url" );
        return false;
    }

    CPackageFeed::TRequirementVector::const_iterator r = feed.requirements.begin();
    while ( r != feed.requirements.end() )
    {
        const CPackageFeed::SRequirement& requirement = (*r);
        ++r;

        CORE::CString group;
        CORE::CString artifact;
        if ( requirement.definitionModule.IsNULLOrEmpty() || !SplitPackageName( requirement.packageName, group, artifact ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "MavenPackageProvider: Feed " + feed.name + " serves the packages that a BinaryPackage definition names as <group>:<artifact>, "
                "\"" + requirement.packageName + "\" is not" );
            return false;
        }
        if ( !IsPlainPart( requirement.version ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "MavenPackageProvider: " + requirement.packageName + " needs an exact version, \"" + requirement.version + "\" is not one" );
            return false;
        }
        CORE::CString packaging = GetOption( requirement, "Packaging", "aar" );
        if ( !IsPlainPart( packaging ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "MavenPackageProvider: \"" + packaging + "\" cannot be the packaging of " + requirement.packageName );
            return false;
        }

        CPackageRecord record;
        record.name = requirement.packageName;
        record.version = requirement.version;
        record.location = GetArtifactLocation( group, artifact, requirement.version, packaging );
        record.modules.insert( requirement.definitionModule );

        CORE::CString checksumFile = CORE::CombinePath( workDir, "maven-artifact.sha256" );
        CORE::CString text;
        CORE::CString digest;
        if ( FetchUrl( feed, JoinUrl( baseUrl, record.location + ".sha256" ), checksumFile ) && CORE::LoadTextFileAsString( checksumFile, text, false, GUCEF_NULL ) )
            digest = ParseChecksumFile( text );
        CORE::DeleteFile( checksumFile );
        if ( digest.IsNULLOrEmpty() )
        {
            // not every repository publishes a SHA-256: the checksum is then the one of the file as it is now
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "MavenPackageProvider: " + feed.name + " does not publish a SHA-256 for " + record.location +
                ", the checksum in the lock is the one of the file as downloaded now" );
            CORE::CString artifactFile = CORE::CombinePath( workDir, "maven-artifact.download" );
            if ( !FetchUrl( feed, JoinUrl( baseUrl, record.location ), artifactFile ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "MavenPackageProvider: Unable to get " + record.location + " from " + baseUrl );
                return false;
            }
            digest = Sha256OfFile( artifactFile );
            CORE::DeleteFile( artifactFile );
            if ( digest.IsNULLOrEmpty() )
                return false;
        }
        record.checksum = "sha256:" + digest;
        snapshot.packages.push_back( record );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMavenPackageProvider::Fetch( const CPackageFeed& feed          ,
                              const CPackageRecord& package     ,
                              const CORE::CString& destFilePath )
{GUCEF_TRACE;

    return FetchUrl( feed, JoinUrl( feed.GetAttribute( "Url" ), package.location ), destFilePath );
}

/*-------------------------------------------------------------------------*/

bool
CMavenPackageProvider::Unpack( const CPackageFeed& feed      ,
                               const CPackageRecord& package ,
                               const CORE::CString& filePath ,
                               const CORE::CString& destDir  )
{GUCEF_TRACE;

    if ( !CZipArchive::Extract( filePath, destDir, PrefabDirName ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "MavenPackageProvider: " + package.name + " " + package.version + " has no prefab package to unpack. Only packages with native libraries are served" );
        return false;
    }

    // the ABIs of the build are all that is kept
    std::vector< CORE::CString > abis = GetAbis( feed );
    CORE::CString modulesDir = CORE::CombinePath( CORE::CombinePath( destDir, PrefabDirName ), "modules" );
    std::vector< CORE::CString > modules = ListEntries( modulesDir, true );
    size_t kept = 0;
    for ( size_t m=0; m<modules.size(); ++m )
    {
        CORE::CString libsDir = CORE::CombinePath( CORE::CombinePath( modulesDir, modules[ m ] ), "libs" );
        std::vector< CORE::CString > abiDirs = ListEntries( libsDir, true );
        for ( size_t a=0; a<abiDirs.size(); ++a )
        {
            CORE::CString abi = abiDirs[ a ];
            if ( 0 == abi.HasSubstr( AbiLibDirPrefix, true ) )
                abi = abi.SubstrFromRange( (UInt32) CORE::CString( AbiLibDirPrefix ).Length(), abi.Length() );
            if ( std::find( abis.begin(), abis.end(), abi ) == abis.end() )
                CORE::DeleteDir( CORE::CombinePath( libsDir, abiDirs[ a ] ), true );
            else
                ++kept;
        }
    }
    if ( 0 == kept )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "MavenPackageProvider: " + package.name + " " + package.version + " has no libraries for the ABIs of feed " + feed.name );
        CORE::DeleteDir( destDir, true );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMavenPackageProvider::DescribePackage( const CPackageFeed& feed                       ,
                                        const CPackageRecord& package                  ,
                                        const CPackageFeed::SRequirement& definition   ,
                                        const CORE::CString& packageDir                )
{GUCEF_TRACE;

    CORE::CString modulesDir = CORE::CombinePath( CORE::CombinePath( packageDir, PrefabDirName ), "modules" );
    std::vector< CORE::CString > available = ListEntries( modulesDir, true );

    std::vector< CORE::CString > wanted;
    CORE::CString prefab = GetOption( definition, "Prefab", CORE::CString::Empty );
    if ( prefab.IsNULLOrEmpty() )
    {
        wanted = available;
    }
    else
    {
        CORE::CString::StringVector names = prefab.ParseElements( ';', false );
        for ( size_t n=0; n<names.size(); ++n )
        {
            CORE::CString name = names[ n ].Trim( true ).Trim( false );
            if ( std::find( available.begin(), available.end(), name ) == available.end() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "MavenPackageProvider: " + package.name + " " + package.version + " has no prefab module \"" + name + "\"" );
                return false;
            }
            wanted.push_back( name );
        }
    }
    if ( wanted.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "MavenPackageProvider: " + package.name + " " + package.version + " has no prefab modules" );
        return false;
    }

    std::vector< CORE::CString > abis = GetAbis( feed );
    CORE::CString includes;
    CORE::CString libPaths;
    CORE::CString dependencies;
    CORE::CStringSet linked;
    for ( size_t m=0; m<wanted.size(); ++m )
    {
        CORE::CString moduleRel = CORE::CString( PrefabDirName ) + "/modules/" + wanted[ m ];
        if ( CORE::DirExists( CORE::CombinePath( packageDir, moduleRel + "/include" ) ) )
            includes += "            <Include Path=\"" + moduleRel + "/include\" />\n";

        // the libraries of the first ABI that is there name what is linked: every ABI has the same ones
        for ( size_t a=0; a<abis.size(); ++a )
        {
            CORE::CString abiRel = moduleRel + "/libs/" + AbiLibDirPrefix + abis[ a ];
            CORE::CString abiDir = CORE::CombinePath( packageDir, abiRel );
            if ( !CORE::DirExists( abiDir ) )
                continue;
            CORE::CString pathWithToken = moduleRel + "/libs/" + AbiLibDirPrefix + "#$#TARGETABI#$#";
            libPaths += ( libPaths.IsNULLOrEmpty() ? "" : ";" ) + pathWithToken;

            std::vector< CORE::CString > files = ListEntries( abiDir, false );
            for ( size_t f=0; f<files.size(); ++f )
            {
                const CORE::CString& file = files[ f ];
                const bool isStatic = file.EndsWith( ".a" );
                const bool isShared = file.EndsWith( ".so" );
                if ( !isStatic && !isShared )
                    continue;
                CORE::CString linkName = GetLibraryLinkName( file );
                if ( linked.insert( linkName ).second )
                    dependencies += "            <Dependency Name=\"" + linkName + "\" Type=\"" + ( isStatic ? "StaticLibrary" : "SharedLibrary" ) + "\" />\n";
            }
            break;
        }
    }
    if ( libPaths.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "MavenPackageProvider: " + package.name + " " + package.version + " has no libraries for the ABIs of feed " + feed.name );
        return false;
    }

    CORE::CString xml = "<ModuleInfoEntry>\n"
                        "    <Module Name=\"" + definition.definitionModule + "\" Type=\"BinaryPackage\" Platform=\"android\">\n";
    if ( !includes.IsNULLOrEmpty() )
        xml += "        <Includes Source=\"Self\">\n" + includes + "        </Includes>\n";
    xml += "        <Linker LibPaths=\"" + libPaths + "\">\n" + dependencies + "        </Linker>\n"
           "        <Android>\n"
           "            <MavenDependency Coordinate=\"" + package.name + ":" + package.version + "\" />\n"
           "        </Android>\n"
           "    </Module>\n"
           "</ModuleInfoEntry>\n";
    return CORE::WriteStringAsTextFile( CORE::CombinePath( packageDir, "ModuleInfo.xml" ), xml, true, "\n" );
}

/*-------------------------------------------------------------------------*/

bool
CMavenPackageProvider::Describe( const CPackageFeed& feed      ,
                                 const CORE::CString& destDir  ,
                                 CPackageContent& content      )
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAVENPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
