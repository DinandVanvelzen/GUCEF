/*
 *  ProjectGenNuGetPackages: ProjectGen plugin which provides packages from NuGet v3 package feeds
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

#include <set>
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

#ifndef GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H
#include "gucefProjectGen_CConanRecipeGenerator.h"
#define GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H ? */

#include "ProjectGenNuGetPackages_CNuGetUtils.h"
#include "ProjectGenNuGetPackages_CNuGetPackageProvider.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {
namespace NUGETPACKAGES {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const CORE::CString g_prefixDirName = "nuget";
static const CORE::CString g_packagesDirName = "nuget-packages";

/*-------------------------------------------------------------------------*/

static CORE::CString
JoinUrl( const CORE::CString& base, const CORE::CString& path )
{GUCEF_TRACE;

    if ( CIPackageProvider::IsAbsoluteLocation( path ) )
        return path;
    return base.EndsWith( "/" ) ? base + path : base + "/" + path;
}

/*-------------------------------------------------------------------------*/

static std::string
ToStdString( const CORE::CString& text )
{GUCEF_TRACE;

    return text.IsNULLOrEmpty() ? std::string() : std::string( text.C_String() );
}

/*-------------------------------------------------------------------------*/

static std::string
LowerCase( const std::string& text )
{GUCEF_TRACE;

    return ToStdString( CORE::CString( text ).Lowercase() );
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
 *  Copies a dir tree into another one, merging with what is there. Symbolic links stay links. Entries of the top level
 *  with a name in 'skip' are left out, and so are dirs named like a runtime identifier when skipRuntimeIds is set.
 */
static bool
MergeTree( const CORE::CString& sourceDir, const CORE::CString& destDir, const std::set< CORE::CString >& skip, bool skipRuntimeIds )
{GUCEF_TRACE;

    if ( !CORE::DirExists( sourceDir ) )
        return true;
    if ( !CORE::CreateDirs( destDir ) )
        return false;

    bool success = true;
    std::vector< CORE::CString > entries = ListEntries( sourceDir, false );
    std::vector< CORE::CString > dirs = ListEntries( sourceDir, true );
    entries.insert( entries.end(), dirs.begin(), dirs.end() );
    std::set< CORE::CString > noSkip;
    std::vector< CORE::CString >::const_iterator i = entries.begin();
    while ( i != entries.end() )
    {
        CORE::CString source = CORE::CombinePath( sourceDir, (*i) );
        CORE::CString dest = CORE::CombinePath( destDir, (*i) );
        ++i;
        const CORE::CString& name = CORE::ExtractFilename( source );
        if ( skip.find( name ) != skip.end() )
            continue;

        CORE::CString target;
        if ( CORE::IsSymbolicLink( source ) && CORE::ReadLink( source, target ) )
        {
            CORE::DeleteFile( dest );
            success = CORE::CreateSymbolicLink( dest, target, false ) && success;
        }
        else
        if ( CORE::DirExists( source ) )
        {
            if ( skipRuntimeIds && CNuGetUtils::LooksLikeRuntimeId( name ) )
                continue;
            success = MergeTree( source, dest, noSkip, false ) && success;
        }
        else
            success = CORE::CopyFile( source, dest, true ) && success;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

static bool
MergeTree( const CORE::CString& sourceDir, const CORE::CString& destDir )
{GUCEF_TRACE;

    return MergeTree( sourceDir, destDir, std::set< CORE::CString >(), false );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
GetRuntimeId( const CPackageFeed& feed )
{GUCEF_TRACE;

    CORE::CString runtimeId = feed.GetAttribute( "RuntimeId" );
    return runtimeId.IsNULLOrEmpty() ? CNuGetUtils::GetDefaultRuntimeId() : runtimeId;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SRegistrationEntry::SRegistrationEntry( void )
    : id()
    , version()
    , hash()
    , hashAlgorithm()
    , dependencies()
    , listed( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CNuGetPackageProvider::CNuGetPackageProvider( void )
    : CIPackageProvider()
    , m_feedType( "nuget" )
    , m_baseAddresses()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CNuGetPackageProvider::~CNuGetPackageProvider()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CNuGetPackageProvider::GetFeedType( void ) const
{GUCEF_TRACE;

    return m_feedType;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CNuGetPackageProvider::GetPrefixDirName( void )
{GUCEF_TRACE;

    return g_prefixDirName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CNuGetPackageProvider::GetPackagesDirName( void )
{GUCEF_TRACE;

    return g_packagesDirName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CNuGetPackageProvider::GetPackageLocation( const std::string& id, const std::string& version )
{GUCEF_TRACE;

    const std::string lowerId = LowerCase( id );
    const std::string lowerVersion = LowerCase( CNuGetUtils::NormalizeVersion( version ) );
    return CORE::CString( lowerId + "/" + lowerVersion + "/" + lowerId + "." + lowerVersion + ".nupkg" );
}

/*-------------------------------------------------------------------------*/

bool
CNuGetPackageProvider::FindResource( const CJsonValue& serviceIndex          ,
                                     const std::vector< std::string >& types ,
                                     std::string& url                        )
{GUCEF_TRACE;

    const CJsonValue::TArray& resources = serviceIndex.Get( "resources" ).Items();
    for ( size_t t=0; t<types.size(); ++t )
    {
        CJsonValue::TArray::const_iterator r = resources.begin();
        while ( r != resources.end() )
        {
            const CJsonValue& type = (*r).Get( "@type" );
            bool matches = type.AsString() == types[ t ];
            // a resource can have several types
            CJsonValue::TArray::const_iterator o = type.Items().begin();
            while ( !matches && o != type.Items().end() )
            {
                matches = (*o).AsString() == types[ t ];
                ++o;
            }
            if ( matches && !(*r).Get( "@id" ).AsString().empty() )
            {
                url = (*r).Get( "@id" ).AsString();
                return true;
            }
            ++r;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CNuGetPackageProvider::CollectRegistrationEntries( const CJsonValue& node               ,
                                                   TRegistrationEntryVector& entries    ,
                                                   std::vector< std::string >& pageUrls )
{GUCEF_TRACE;

    const CJsonValue::TArray& items = node.Get( "items" ).Items();
    CJsonValue::TArray::const_iterator i = items.begin();
    while ( i != items.end() )
    {
        const CJsonValue& item = (*i);
        const CJsonValue& catalogEntry = item.Get( "catalogEntry" );
        if ( CJsonValue::TYPE_OBJECT == catalogEntry.GetType() )
        {
            SRegistrationEntry entry;
            entry.id = catalogEntry.Get( "id" ).AsString();
            entry.version = catalogEntry.Get( "version" ).AsString();
            entry.hash = catalogEntry.Get( "packageHash" ).AsString();
            entry.hashAlgorithm = catalogEntry.Get( "packageHashAlgorithm" ).AsString();
            const CJsonValue& listed = catalogEntry.Get( "listed" );
            entry.listed = listed.IsNull() || listed.AsBool();

            const CJsonValue::TArray& groups = catalogEntry.Get( "dependencyGroups" ).Items();
            CJsonValue::TArray::const_iterator g = groups.begin();
            while ( g != groups.end() )
            {
                const CJsonValue::TArray& dependencies = (*g).Get( "dependencies" ).Items();
                CJsonValue::TArray::const_iterator d = dependencies.begin();
                while ( d != dependencies.end() )
                {
                    const std::string& dependencyId = (*d).Get( "id" ).AsString();
                    if ( !dependencyId.empty() && std::find( entry.dependencies.begin(), entry.dependencies.end(), dependencyId ) == entry.dependencies.end() )
                        entry.dependencies.push_back( dependencyId );
                    ++d;
                }
                ++g;
            }
            if ( !entry.id.empty() && !entry.version.empty() )
                entries.push_back( entry );
        }
        else
        if ( item.Get( "items" ).GetType() == CJsonValue::TYPE_ARRAY )
            CollectRegistrationEntries( item, entries, pageUrls );
        else
        if ( !item.Get( "@id" ).AsString().empty() )
            pageUrls.push_back( item.Get( "@id" ).AsString() );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CNuGetPackageProvider::SelectNewest( const TRegistrationEntryVector& entries ,
                                     bool includePrerelease                  ,
                                     SRegistrationEntry& selected            )
{GUCEF_TRACE;

    bool found = false;
    TRegistrationEntryVector::const_iterator i = entries.begin();
    while ( i != entries.end() )
    {
        if ( (*i).listed && ( includePrerelease || !CNuGetUtils::IsPrerelease( (*i).version ) ) )
        {
            if ( !found || CNuGetUtils::CompareVersions( (*i).version, selected.version ) > 0 )
            {
                selected = (*i);
                found = true;
            }
        }
        ++i;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CNuGetPackageProvider::FetchJson( const CPackageFeed& feed        ,
                                  const CORE::CString& url        ,
                                  const CORE::CString& filePath   ,
                                  CJsonValue& json                )
{GUCEF_TRACE;

    CORE::CString text;
    if ( !FetchUrl( feed, url, filePath ) || !CORE::LoadTextFileAsString( filePath, text, false, GUCEF_NULL ) )
        return false;
    CORE::DeleteFile( filePath );
    if ( !CJsonValue::Parse( ToStdString( text ), json ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: What " + url + " returns is not JSON (a feed that only serves gzip compressed resources is not supported)" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CNuGetPackageProvider::ReadRegistration( const CPackageFeed& feed             ,
                                         const CORE::CString& registrationUrl ,
                                         const CORE::CString& workDir         ,
                                         TRegistrationEntryVector& entries    )
{GUCEF_TRACE;

    CJsonValue root;
    if ( !FetchJson( feed, registrationUrl, CORE::CombinePath( workDir, "nuget-registration.json" ), root ) )
        return false;

    std::vector< std::string > pageUrls;
    CollectRegistrationEntries( root, entries, pageUrls );
    for ( size_t p=0; p<pageUrls.size() && p<1000; ++p )
    {
        CJsonValue page;
        if ( !FetchJson( feed, CORE::CString( pageUrls[ p ] ), CORE::CombinePath( workDir, "nuget-registration-page.json" ), page ) )
            return false;
        std::vector< std::string > nested;
        CollectRegistrationEntries( page, entries, nested );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CNuGetPackageProvider::Resolve( const CPackageFeed& feed          ,
                                const CORE::CString& snapshotId   ,
                                const CORE::CString& workDir      ,
                                CPackageSnapshot& snapshot        )
{GUCEF_TRACE;

    if ( !feed.GetAttribute( "SetUrl" ).IsNULLOrEmpty() )
        return ResolveFromSetManifest( feed, snapshotId, workDir, snapshot );

    if ( !snapshotId.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: Feed \"" + feed.name + "\" has no SetUrl, a NuGet feed has no package sets to pick from" );
        return false;
    }
    return ResolveFromRegistrations( feed, workDir, snapshot );
}

/*-------------------------------------------------------------------------*/

bool
CNuGetPackageProvider::ResolveFromSetManifest( const CPackageFeed& feed        ,
                                               const CORE::CString& snapshotId ,
                                               const CORE::CString& workDir    ,
                                               CPackageSnapshot& snapshot      )
{GUCEF_TRACE;

    CORE::CString id = snapshotId.IsNULLOrEmpty() ? CORE::CString( "latest-nuget" ) : snapshotId;
    CORE::CString url = feed.GetAttribute( "SetUrl" ).ReplaceSubstr( "{set}", id );
    return ReadPackageSet( feed, url, workDir, snapshot );
}

/*-------------------------------------------------------------------------*/

bool
CNuGetPackageProvider::ResolveFromRegistrations( const CPackageFeed& feed     ,
                                                 const CORE::CString& workDir ,
                                                 CPackageSnapshot& snapshot   )
{GUCEF_TRACE;

    CORE::CString url = feed.GetAttribute( "Url" );
    if ( url.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: Feed \"" + feed.name + "\" has no Url, the URL of the NuGet service index" );
        return false;
    }
    if ( feed.requirements.empty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: Feed \"" + feed.name + "\" without SetUrl needs <Require> entries, a NuGet feed has no list of its packages" );
        return false;
    }

    CJsonValue serviceIndex;
    if ( !FetchJson( feed, url, CORE::CombinePath( workDir, "nuget-index.json" ), serviceIndex ) )
        return false;

    std::vector< std::string > types;
    types.push_back( "RegistrationsBaseUrl/3.6.0" );
    types.push_back( "RegistrationsBaseUrl/Versioned" );
    types.push_back( "RegistrationsBaseUrl" );
    std::string registrationBase;
    if ( !FindResource( serviceIndex, types, registrationBase ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: The service index " + url + " has no RegistrationsBaseUrl resource" );
        return false;
    }
    std::string flatContainer;
    types.clear();
    types.push_back( "PackageBaseAddress/3.0.0" );
    if ( !FindResource( serviceIndex, types, flatContainer ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: The service index " + url + " has no PackageBaseAddress/3.0.0 resource" );
        return false;
    }

    const bool includePrerelease = feed.GetAttribute( "Prerelease" ).Lowercase() == "true";

    // the work: ids in lower case, the modules they are asked for, and whether the feed must have them
    typedef std::map< std::string, SRegistrationEntry > TEntryMap;
    TEntryMap resolved;
    std::map< std::string, CORE::CStringSet > modulesOf;
    std::set< std::string > attempted;
    std::vector< std::string > pending;

    CPackageFeed::TRequirementVector::const_iterator r = feed.requirements.begin();
    while ( r != feed.requirements.end() )
    {
        std::vector< std::string > ids;
        const bool byModule = (*r).packageName.IsNULLOrEmpty();
        if ( byModule )
        {
            CORE::CString name = CConanRecipeGenerator::GetPackageName( (*r).moduleName );
            ids.push_back( LowerCase( ToStdString( name ) ) );
            ids.push_back( LowerCase( ToStdString( name ) ) + ".dev" );
        }
        else
            ids.push_back( LowerCase( ToStdString( (*r).packageName ) ) );

        size_t found = 0;
        for ( size_t i=0; i<ids.size(); ++i )
        {
            if ( byModule )
                modulesOf[ ids[ i ] ].insert( (*r).moduleName );
            if ( !attempted.insert( ids[ i ] ).second )
            {
                found += resolved.find( ids[ i ] ) != resolved.end() ? 1 : 0;
                continue;
            }
            TRegistrationEntryVector entries;
            SRegistrationEntry selected;
            if ( ReadRegistration( feed, JoinUrl( CORE::CString( registrationBase ), CORE::CString( ids[ i ] + "/index.json" ) ), workDir, entries ) &&
                 SelectNewest( entries, includePrerelease, selected ) )
            {
                resolved[ ids[ i ] ] = selected;
                ++found;
                for ( size_t d=0; d<selected.dependencies.size(); ++d )
                    pending.push_back( LowerCase( selected.dependencies[ d ] ) );
            }
        }
        if ( 0 == found )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: Feed \"" + feed.name + "\" has no " +
                ( byModule ? "package of module \"" + (*r).moduleName : "package \"" + (*r).packageName ) + "\"" +
                ( includePrerelease ? "" : " (set Prerelease=\"true\" when only versions with a pre-release label exist)" ) );
            return false;
        }
        ++r;
    }

    // what the packages depend on. A dependency the feed does not have is left out: it comes from somewhere else
    while ( !pending.empty() )
    {
        const std::string id = pending.back();
        pending.pop_back();
        if ( !attempted.insert( id ).second )
            continue;
        TRegistrationEntryVector entries;
        SRegistrationEntry selected;
        if ( ReadRegistration( feed, JoinUrl( CORE::CString( registrationBase ), CORE::CString( id + "/index.json" ) ), workDir, entries ) &&
             SelectNewest( entries, includePrerelease, selected ) )
        {
            resolved[ id ] = selected;
            for ( size_t d=0; d<selected.dependencies.size(); ++d )
                pending.push_back( LowerCase( selected.dependencies[ d ] ) );
        }
        else
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "NuGetPackageProvider: Feed \"" + feed.name + "\" does not have \"" + CORE::CString( id ) + "\", which a package depends on. It is left out" );
    }

    TEntryMap::const_iterator e = resolved.begin();
    while ( e != resolved.end() )
    {
        const SRegistrationEntry& entry = (*e).second;
        CPackageRecord package;
        package.name = entry.id;
        package.version = entry.version;
        package.location = GetPackageLocation( entry.id, entry.version );
        std::map< std::string, CORE::CStringSet >::const_iterator m = modulesOf.find( (*e).first );
        if ( m != modulesOf.end() )
            package.modules = (*m).second;
        for ( size_t d=0; d<entry.dependencies.size(); ++d )
        {
            // a name the way the feed spells it
            TEntryMap::const_iterator dependency = resolved.find( LowerCase( entry.dependencies[ d ] ) );
            if ( dependency != resolved.end() )
                package.dependencies.insert( CORE::CString( (*dependency).second.id ) );
        }

        if ( CORE::CString( entry.hashAlgorithm ).Lowercase() == "sha512" && !entry.hash.empty() )
        {
            package.checksum = "sha512:" + CNuGetUtils::Base64ToHex( entry.hash );
            if ( package.checksum == "sha512:" )
                package.checksum.Clear();
        }
        if ( package.checksum.IsNULLOrEmpty() )
        {
            // the feed does not say what the file should be: the lock records what it is now
            CORE::CString filePath = CORE::CombinePath( workDir, "nuget-package.nupkg" );
            if ( !FetchUrl( feed, JoinUrl( CORE::CString( flatContainer ), package.location ), filePath ) )
                return false;
            CORE::CString sha = Sha256OfFile( filePath );
            CORE::DeleteFile( filePath );
            if ( sha.IsNULLOrEmpty() )
                return false;
            package.checksum = "sha256:" + sha;
        }
        snapshot.packages.push_back( package );
        ++e;
    }
    return !snapshot.packages.empty();
}

/*-------------------------------------------------------------------------*/

bool
CNuGetPackageProvider::GetPackageBaseAddress( const CPackageFeed& feed      ,
                                              const CORE::CString& workFile ,
                                              CORE::CString& baseAddress    )
{GUCEF_TRACE;

    CORE::CString url = feed.GetAttribute( "Url" );
    std::map< CORE::CString, CORE::CString >::const_iterator known = m_baseAddresses.find( url );
    if ( known != m_baseAddresses.end() )
    {
        baseAddress = (*known).second;
        return true;
    }

    CJsonValue serviceIndex;
    std::vector< std::string > types;
    types.push_back( "PackageBaseAddress/3.0.0" );
    std::string address;
    if ( !FetchJson( feed, url, workFile, serviceIndex ) || !FindResource( serviceIndex, types, address ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: Unable to find the PackageBaseAddress in the service index " + url );
        return false;
    }
    baseAddress = address;
    m_baseAddresses[ url ] = baseAddress;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CNuGetPackageProvider::Fetch( const CPackageFeed& feed          ,
                              const CPackageRecord& package     ,
                              const CORE::CString& destFilePath )
{GUCEF_TRACE;

    CORE::CString baseAddress;
    if ( !GetPackageBaseAddress( feed, destFilePath + ".index", baseAddress ) )
        return false;
    return FetchUrl( feed, JoinUrl( baseAddress, package.location ), destFilePath );
}

/*-------------------------------------------------------------------------*/

bool
CNuGetPackageProvider::Verify( const CPackageFeed& feed      ,
                               const CPackageRecord& package ,
                               const CORE::CString& filePath )
{GUCEF_TRACE;

    static const CORE::CString prefix = "sha512:";
    if ( !package.checksum.StartsWith( prefix ) )
        return CIPackageProvider::Verify( feed, package, filePath );

    CORE::CString expected = package.checksum.SubstrFromRange( prefix.Length(), package.checksum.Length() ).Lowercase();
    CORE::CString actual = CNuGetUtils::Sha512OfFile( filePath );
    if ( actual.IsNULLOrEmpty() || actual != expected )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: Checksum mismatch for package \"" + package.name + "\" version " +
            package.version + ": expected " + expected + " but the file has " + actual );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CNuGetPackageProvider::Unpack( const CPackageFeed& feed      ,
                               const CPackageRecord& package ,
                               const CORE::CString& filePath ,
                               const CORE::CString& destDir  )
{GUCEF_TRACE;

    if ( !CNuGetUtils::IsPlainName( package.name ) || !CNuGetUtils::IsPlainName( package.version ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: \"" + package.name + "\" version \"" + package.version + "\" cannot be a dir name" );
        return false;
    }

    // nothing is unpacked before the archive is known to stay inside its dir: unzip and tar are not trusted with that
    TZipEntryVector entries;
    CORE::CString problem;
    if ( !CNuGetUtils::ReadZipEntries( filePath, entries ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: " + filePath + " is not a package archive" );
        return false;
    }
    if ( !CNuGetUtils::ValidateZipEntries( entries, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: Refusing " + package.name + " " + package.version + ": " + problem );
        return false;
    }

    CORE::CString packageDir = CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( destDir, g_packagesDirName ), package.name.Lowercase() ), package.version );
    CORE::DeleteDir( packageDir, true );
    if ( !CORE::CreateDirs( packageDir ) )
        return false;

    std::vector< CORE::CString > args;
    bool success = false;
    #if GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN
    // the tar of Windows is bsdtar, which reads zip files
    args.push_back( "-xf" ); args.push_back( filePath ); args.push_back( "-C" ); args.push_back( packageDir );
    success = RunProgram( "tar", args );
    #else
    args.push_back( "-q" ); args.push_back( "-o" ); args.push_back( filePath ); args.push_back( "-d" ); args.push_back( packageDir );
    success = RunProgram( "unzip", args );
    if ( !success )
    {
        args.clear();
        args.push_back( "-xf" ); args.push_back( filePath ); args.push_back( "-C" ); args.push_back( packageDir );
        success = RunProgram( "bsdtar", args );
    }
    #endif

    if ( success && !CNuGetUtils::ValidateLinks( packageDir, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: Refusing " + package.name + " " + package.version + ": " + problem );
        success = false;
    }
    if ( !success )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "NuGetPackageProvider: Unable to unpack " + package.name + " " + package.version );
        CORE::DeleteDir( packageDir, true );
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CNuGetPackageProvider::Describe( const CPackageFeed& feed      ,
                                 const CORE::CString& destDir  ,
                                 CPackageContent& content      )
{GUCEF_TRACE;

    CORE::CString packagesDir = CORE::CombinePath( destDir, g_packagesDirName );
    CORE::CString prefix = CORE::CombinePath( destDir, g_prefixDirName );
    if ( !CORE::DirExists( packagesDir ) )
        return true;

    CORE::CString runtimeId = GetRuntimeId( feed );
    CORE::DeleteDir( prefix, true );
    if ( !CORE::CreateDirs( prefix ) )
        return false;

    CORE::CString includeDir = CORE::CombinePath( prefix, "include" );
    CORE::CString libDir = CORE::CombinePath( prefix, "lib" );
    CORE::CString pluginDir = CORE::CombinePath( prefix, "plugins" );
    CORE::CString shareDir = CORE::CombinePath( prefix, "share" );
    CORE::CString debugDir = CORE::CombinePath( prefix, "debug" );
    std::set< CORE::CString > skipPlugins;
    skipPlugins.insert( "plugins" );

    bool success = true;
    std::vector< CORE::CString > ids = ListEntries( packagesDir, true );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        std::vector< CORE::CString > versions = ListEntries( CORE::CombinePath( packagesDir, ids[ i ] ), true );
        for ( size_t v=0; v<versions.size(); ++v )
        {
            CORE::CString root = CORE::CombinePath( CORE::CombinePath( packagesDir, ids[ i ] ), versions[ v ] );
            CORE::CString nativeBuild = CORE::CombinePath( CORE::CombinePath( root, "build" ), "native" );
            CORE::CString nativeLib = CORE::CombinePath( CORE::CombinePath( root, "lib" ), "native" );
            CORE::CString nativeRuntime = CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( root, "runtimes" ), runtimeId ), "native" );

            success = MergeTree( CORE::CombinePath( root, "include" ), includeDir ) && success;
            success = MergeTree( CORE::CombinePath( nativeBuild, "include" ), includeDir ) && success;

            // the files of the runtime identifier of the feed, or those that do not name one
            CORE::CString nativeLibRid = CORE::CombinePath( nativeLib, runtimeId );
            success = MergeTree( nativeLibRid, libDir ) && success;
            success = MergeTree( nativeLib, libDir, std::set< CORE::CString >(), true ) && success;
            CORE::CString nativeBuildLib = CORE::CombinePath( nativeBuild, "lib" );
            success = MergeTree( CORE::CombinePath( nativeBuildLib, runtimeId ), libDir ) && success;
            success = MergeTree( nativeBuildLib, libDir, std::set< CORE::CString >(), true ) && success;

            success = MergeTree( nativeRuntime, libDir, skipPlugins, false ) && success;
            success = MergeTree( CORE::CombinePath( nativeRuntime, "plugins" ), pluginDir ) && success;

            success = MergeTree( CORE::CombinePath( root, "share" ), shareDir ) && success;
            success = MergeTree( CORE::CombinePath( nativeBuild, "share" ), shareDir ) && success;
            success = MergeTree( CORE::CombinePath( CORE::CombinePath( root, "debug" ), runtimeId ), debugDir ) && success;
        }
    }

    if ( CORE::DirExists( includeDir ) || CORE::DirExists( libDir ) )
        content.cmakePrefixDirs.insert( prefix );
    if ( CORE::DirExists( libDir ) )
        content.runtimeLibraryDirs.insert( libDir );
    if ( CORE::DirExists( pluginDir ) )
        content.runtimeLibraryDirs.insert( pluginDir );
    if ( CORE::DirExists( debugDir ) )
        content.debugSymbolDirs.insert( debugDir );

    CORE::CString gucefShareDir = CORE::CombinePath( shareDir, "gucef" );
    if ( CORE::DirExists( CORE::CombinePath( CORE::CombinePath( gucefShareDir, "projects" ), "CMake" ) ) )
        content.buildFilesDir = gucefShareDir;
    CORE::CString modulesDir = CORE::CombinePath( gucefShareDir, "modules" );
    std::vector< CORE::CString > moduleDirs = ListEntries( modulesDir, true );
    std::vector< CORE::CString >::const_iterator m = moduleDirs.begin();
    while ( m != moduleDirs.end() )
    {
        CORE::CString definitionFile = CORE::CombinePath( CORE::CombinePath( modulesDir, (*m) ), "ModuleInfo.xml" );
        if ( CORE::FileExists( definitionFile ) )
            content.moduleDefinitionFiles.insert( definitionFile );
        ++m;
    }
    return success;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace NUGETPACKAGES */
}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
