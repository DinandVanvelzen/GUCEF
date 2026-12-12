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

#ifndef GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#include "gucefProjectGen_CProjectGenGlobal.h"
#define GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#endif /* GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H ? */

#ifndef GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H
#include "gucefProjectGen_CPackageProviderManager.h"
#define GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H
#endif /* GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H ? */

#include "gucefProjectGen_CPackageManager.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CPackageManager::FeedsFileName = "PackageFeeds.xml";
const char* CPackageManager::LockFileName = "Packages.lock.xml";
const char* CPackageManager::CMakeFileName = "Packages.cmake";
const char* CPackageManager::FeedMarkerFileName = "ProjectGenPackageFeed.xml";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
XmlEscape( const CORE::CString& value )
{GUCEF_TRACE;

    return value.ReplaceSubstr( "&", "&amp;" ).ReplaceSubstr( "<", "&lt;" ).ReplaceSubstr( ">", "&gt;" ).ReplaceSubstr( "\"", "&quot;" );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
JoinSet( const CORE::CStringSet& values )
{GUCEF_TRACE;

    CORE::CString result;
    CORE::CStringSet::const_iterator i = values.begin();
    while ( i != values.end() )
    {
        if ( !result.IsNULLOrEmpty() )
            result += ";";
        result += (*i);
        ++i;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
AttributeOf( const CORE::CDataNode& node, const CORE::CString& name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name ).AsString();
}

/*-------------------------------------------------------------------------*/

static bool
LoadXmlFile( const CORE::CString& filePath, const CORE::CString& rootName, CORE::CDataNode& document, const CORE::CDataNode*& root )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec = GetXmlDStoreCodec();
    if ( codec.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: No XML codec is loaded" );
        return false;
    }
    if ( !CORE::FileExists( filePath ) || !codec->BuildDataTree( &document, filePath ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to load \"" + filePath + "\"" );
        return false;
    }
    root = document.GetName() == rootName ? &document : document.Find( rootName );
    if ( GUCEF_NULL == root )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: \"" + filePath + "\" has no " + rootName + " element" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Names which end up in paths may not lead anywhere else */
static bool
IsPlainName( const CORE::CString& name )
{GUCEF_TRACE;

    return !name.IsNULLOrEmpty() && name != "." && name != ".." && name.HasChar( '/' ) < 0 && name.HasChar( '\\' ) < 0;
}

/*-------------------------------------------------------------------------*/

/** Empty, or letters, digits and '_': a name that can follow PACKAGES_ROOT_ in a CMake variable name */
static bool
IsCMakeIdentifier( const CORE::CString& name )
{GUCEF_TRACE;

    const std::string text = name.STL_String();
    for ( size_t i=0; i<text.size(); ++i )
    {
        const char c = text[ i ];
        if ( !( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '_' == c ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** What the lock says about a feed, as one hash: changes whenever the packages to unpack change */
static CORE::CString
FingerprintOf( const CPackageSnapshot& locked )
{GUCEF_TRACE;

    CORE::CString result = locked.id;
    CPackageSnapshot::TPackageRecordVector::const_iterator i = locked.packages.begin();
    while ( i != locked.packages.end() )
    {
        result += "|" + (*i).name + "=" + (*i).version + "=" + (*i).checksum;
        ++i;
    }
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackageManager::CPackageManager( const CORE::CString& packagesDir )
    : m_packagesDir( packagesDir )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackageManager::~CPackageManager()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackageManager::GetPathInPackagesDir( const CORE::CString& name ) const
{GUCEF_TRACE;

    return CORE::CombinePath( m_packagesDir, name );
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::LoadFeeds( TPackageFeedVector& feeds ) const
{GUCEF_TRACE;

    CORE::CDataNode document;
    const CORE::CDataNode* root = GUCEF_NULL;
    if ( !LoadXmlFile( GetPathInPackagesDir( FeedsFileName ), "PackageFeeds", document, root ) )
        return false;

    CORE::CDataNode::const_iterator i = root->ConstBegin();
    while ( i != root->ConstEnd() )
    {
        const CORE::CDataNode* feedNode = (*i);
        if ( feedNode->GetName() == "Feed" )
        {
            CPackageFeed feed;
            feed.name = AttributeOf( *feedNode, "Name" );
            feed.type = AttributeOf( *feedNode, "Type" ).Lowercase();
            CORE::CDataNode::TAttributeMap::const_iterator a = feedNode->AttributeBegin();
            while ( a != feedNode->AttributeEnd() )
            {
                feed.attributes[ (*a).first ] = (*a).second.AsString();
                ++a;
            }

            CORE::CDataNode::const_iterator r = feedNode->ConstBegin();
            while ( r != feedNode->ConstEnd() )
            {
                if ( (*r)->GetName() == "Require" )
                {
                    CPackageFeed::SRequirement requirement;
                    requirement.packageName = AttributeOf( **r, "Package" );
                    requirement.moduleName = AttributeOf( **r, "Module" );
                    if ( !requirement.packageName.IsNULLOrEmpty() || !requirement.moduleName.IsNULLOrEmpty() )
                        feed.requirements.push_back( requirement );
                }
                ++r;
            }

            if ( !IsPlainName( feed.name ) || feed.type.IsNULLOrEmpty() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Every feed needs a Name, usable as a dir name, and a Type" );
                return false;
            }
            feeds.push_back( feed );
        }
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::LoadLock( TStringToPackageSnapshotMap& lock ) const
{GUCEF_TRACE;

    CORE::CDataNode document;
    const CORE::CDataNode* root = GUCEF_NULL;
    if ( !LoadXmlFile( GetPathInPackagesDir( LockFileName ), "PackageLock", document, root ) )
        return false;

    CORE::CDataNode::const_iterator i = root->ConstBegin();
    while ( i != root->ConstEnd() )
    {
        const CORE::CDataNode* feedNode = (*i);
        if ( feedNode->GetName() == "Feed" )
        {
            CPackageSnapshot& snapshot = lock[ AttributeOf( *feedNode, "Name" ) ];
            snapshot.id = AttributeOf( *feedNode, "Snapshot" );
            snapshot.sourceRevision = AttributeOf( *feedNode, "SourceRevision" );

            CORE::CDataNode::const_iterator p = feedNode->ConstBegin();
            while ( p != feedNode->ConstEnd() )
            {
                if ( (*p)->GetName() == "Package" )
                {
                    CPackageRecord package;
                    package.name = AttributeOf( **p, "Name" );
                    package.version = AttributeOf( **p, "Version" );
                    package.location = AttributeOf( **p, "Location" );
                    package.checksum = AttributeOf( **p, "Checksum" );
                    package.modules = AttributeOf( **p, "Modules" ).ParseUniqueElements( ';', false );
                    package.isBuildTool = AttributeOf( **p, "Tool" ) == "true";
                    if ( !IsPlainName( package.name ) || !IsPlainName( package.version ) )
                    {
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: The lock has a package without a usable name and version" );
                        return false;
                    }
                    snapshot.packages.push_back( package );
                }
                ++p;
            }
        }
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::SaveLock( const TStringToPackageSnapshotMap& lock, const TPackageFeedVector& feeds ) const
{GUCEF_TRACE;

    // Written as text with one element per line: the lock is reviewed in diffs and read by the bootstrap script
    CORE::CString content = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                            "<!-- Written by ProjectGenerator packages=update. Do not edit -->\n"
                            "<PackageLock>\n";

    TPackageFeedVector::const_iterator f = feeds.begin();
    while ( f != feeds.end() )
    {
        TStringToPackageSnapshotMap::const_iterator s = lock.find( (*f).name );
        if ( s != lock.end() )
        {
            const CPackageSnapshot& snapshot = (*s).second;
            content += "  <Feed Name=\"" + XmlEscape( (*f).name ) + "\" Type=\"" + XmlEscape( (*f).type ) +
                       "\" Snapshot=\"" + XmlEscape( snapshot.id ) + "\" SourceRevision=\"" + XmlEscape( snapshot.sourceRevision ) + "\">\n";

            CPackageSnapshot::TPackageRecordVector::const_iterator p = snapshot.packages.begin();
            while ( p != snapshot.packages.end() )
            {
                content += "    <Package Name=\"" + XmlEscape( (*p).name ) + "\" Version=\"" + XmlEscape( (*p).version ) +
                           "\" Location=\"" + XmlEscape( (*p).location ) + "\" Checksum=\"" + XmlEscape( (*p).checksum ) +
                           "\" Modules=\"" + XmlEscape( JoinSet( (*p).modules ) ) + "\"" + ( (*p).isBuildTool ? " Tool=\"true\"" : "" ) + " />\n";
                ++p;
            }
            content += "  </Feed>\n";
        }
        ++f;
    }
    content += "</PackageLock>\n";

    return CORE::WriteStringAsTextFile( GetPathInPackagesDir( LockFileName ), content, false, GUCEF_NULL, true );
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::SelectPackages( const CPackageFeed& feed          ,
                                 const CPackageSnapshot& available ,
                                 CPackageSnapshot& selected        )
{GUCEF_TRACE;

    selected.id = available.id;
    selected.sourceRevision = available.sourceRevision;
    selected.packages.clear();

    typedef std::map< CORE::CString, size_t > TStringToIndexMap;
    TStringToIndexMap byName;
    TStringToIndexMap byProvidedName;
    for ( size_t i=0; i<available.packages.size(); ++i )
    {
        const CPackageRecord& package = available.packages[ i ];
        byName[ package.name ] = i;
        CORE::CStringSet::const_iterator p = package.provides.begin();
        while ( p != package.provides.end() )
        {
            byProvidedName[ *p ] = i;
            ++p;
        }
    }

    // keyed by name so that the result has a stable order
    TStringToIndexMap wanted;
    std::vector< size_t > toVisit;

    bool complete = true;
    CPackageFeed::TRequirementVector::const_iterator r = feed.requirements.begin();
    while ( r != feed.requirements.end() )
    {
        bool found = false;
        for ( size_t i=0; i<available.packages.size(); ++i )
        {
            const CPackageRecord& package = available.packages[ i ];
            if ( ( !(*r).packageName.IsNULLOrEmpty() && package.name == (*r).packageName ) ||
                 ( !(*r).moduleName.IsNULLOrEmpty() && package.modules.end() != package.modules.find( (*r).moduleName ) ) )
            {
                toVisit.push_back( i );
                found = true;
            }
        }
        if ( !found )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Feed \"" + feed.name + "\" snapshot \"" + available.id + "\" does not have " +
                ( (*r).packageName.IsNULLOrEmpty() ? "module \"" + (*r).moduleName : "package \"" + (*r).packageName ) + "\"" );
            complete = false;
        }
        ++r;
    }

    for ( size_t i=0; i<available.packages.size(); ++i )
    {
        if ( feed.requirements.empty() || available.packages[ i ].isBuildTool )
            toVisit.push_back( i );
    }

    while ( !toVisit.empty() )
    {
        const size_t index = toVisit.back();
        toVisit.pop_back();

        const CPackageRecord& package = available.packages[ index ];
        if ( !wanted.insert( std::make_pair( package.name, index ) ).second )
            continue;

        CORE::CStringSet::const_iterator d = package.dependencies.begin();
        while ( d != package.dependencies.end() )
        {
            TStringToIndexMap::const_iterator m = byName.find( *d );
            if ( m != byName.end() )
                toVisit.push_back( (*m).second );
            else
            {
                m = byProvidedName.find( *d );
                if ( m != byProvidedName.end() )
                    toVisit.push_back( (*m).second );
            }
            ++d;
        }
    }

    TStringToIndexMap::const_iterator w = wanted.begin();
    while ( w != wanted.end() )
    {
        selected.packages.push_back( available.packages[ (*w).second ] );
        ++w;
    }
    return complete;
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::Update( const CORE::CString& feedName, const CORE::CString& snapshotId )
{GUCEF_TRACE;

    TPackageFeedVector feeds;
    if ( !LoadFeeds( feeds ) )
        return false;

    TStringToPackageSnapshotMap lock;
    if ( CORE::FileExists( GetPathInPackagesDir( LockFileName ) ) && !LoadLock( lock ) )
        return false;

    if ( !snapshotId.IsNULLOrEmpty() && feedName.IsNULLOrEmpty() && feeds.size() > 1 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: A snapshot belongs to one feed, name the feed as well" );
        return false;
    }

    bool matchedAFeed = false;
    TPackageFeedVector::const_iterator f = feeds.begin();
    while ( f != feeds.end() )
    {
        const CPackageFeed& feed = (*f);
        ++f;
        if ( !feedName.IsNULLOrEmpty() && feed.name != feedName )
            continue;
        matchedAFeed = true;

        CPackageProviderLease provider = CProjectGenGlobal::Instance()->GetPackageProviderManager().GetPackageProvider( feed.type );
        if ( GUCEF_NULL == provider )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: No package provider plugin is loaded for \"" + feed.type + "\" feeds" );
            return false;
        }

        CORE::CString workDir = CORE::CombinePath( GetPathInPackagesDir( feed.name ), "work" );
        CORE::CreateDirs( workDir );

        CPackageSnapshot available;
        const bool resolved = provider->Resolve( feed, snapshotId, workDir, available );
        CORE::DeleteDir( workDir, true );
        if ( !resolved )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to resolve the packages of feed \"" + feed.name + "\"" );
            return false;
        }

        CPackageSnapshot selected;
        if ( !SelectPackages( feed, available, selected ) )
            return false;

        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageManager: Feed \"" + feed.name + "\": locking " + CORE::ToString( (CORE::UInt32) selected.packages.size() ) +
            " packages of snapshot \"" + selected.id + "\"" );
        lock[ feed.name ] = selected;
    }

    if ( !matchedAFeed )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: There is no feed \"" + feedName + "\"" );
        return false;
    }

    if ( !SaveLock( lock, feeds ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to write the lock file" );
        return false;
    }
    return Fetch();
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::IsFeedFetched( const CPackageFeed& feed, const CPackageSnapshot& locked ) const
{GUCEF_TRACE;

    CORE::CString markerPath = CORE::CombinePath( GetPathInPackagesDir( feed.name ), FeedMarkerFileName );
    if ( !CORE::FileExists( markerPath ) )
        return false;

    CORE::CDataNode document;
    const CORE::CDataNode* root = GUCEF_NULL;
    if ( !LoadXmlFile( markerPath, "ProjectGenPackageFeed", document, root ) )
        return false;
    return AttributeOf( *root, "Fingerprint" ) == FingerprintOf( locked );
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::FetchFeed( const CPackageFeed& feed, const CPackageSnapshot& locked ) const
{GUCEF_TRACE;

    CPackageProviderLease provider = CProjectGenGlobal::Instance()->GetPackageProviderManager().GetPackageProvider( feed.type );
    if ( GUCEF_NULL == provider )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: No package provider plugin is loaded for \"" + feed.type + "\" feeds" );
        return false;
    }

    CORE::CString feedDir = GetPathInPackagesDir( feed.name );
    CORE::CString downloadsDir = CORE::CombinePath( feedDir, "downloads" );
    CORE::CString prefixDir = CORE::CombinePath( feedDir, "prefix" );
    CORE::CString modulesDir = CORE::CombinePath( feedDir, "modules" );
    CORE::CString markerPath = CORE::CombinePath( feedDir, FeedMarkerFileName );
    if ( !CORE::CreateDirs( downloadsDir ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to create " + downloadsDir );
        return false;
    }

    // get and check every package before anything that was unpacked is touched
    std::vector< CORE::CString > files;
    CPackageSnapshot::TPackageRecordVector::const_iterator p = locked.packages.begin();
    while ( p != locked.packages.end() )
    {
        CORE::CString filePath = CORE::CombinePath( downloadsDir, provider->GetPackageFileName( *p ) );
        if ( !CORE::FileExists( filePath ) || !provider->Verify( feed, *p, filePath ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageManager: Downloading " + (*p).name + " " + (*p).version );
            if ( !provider->Fetch( feed, *p, filePath ) )
                return false;
            if ( !provider->Verify( feed, *p, filePath ) )
            {
                CORE::DeleteFile( filePath );
                return false;
            }
        }
        files.push_back( filePath );
        ++p;
    }

    CORE::DeleteFile( markerPath );
    if ( ( CORE::DirExists( prefixDir ) && !CORE::DeleteDir( prefixDir, true ) ) ||
         ( CORE::DirExists( modulesDir ) && !CORE::DeleteDir( modulesDir, true ) ) ||
         !CORE::CreateDirs( prefixDir ) || !CORE::CreateDirs( modulesDir ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to clear " + feedDir );
        return false;
    }

    for ( size_t i=0; i<files.size(); ++i )
    {
        if ( !provider->Unpack( feed, locked.packages[ i ], files[ i ], prefixDir ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to unpack " + files[ i ] );
            return false;
        }
    }

    CPackageContent content;
    if ( !provider->Describe( feed, prefixDir, content ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to describe the content of feed \"" + feed.name + "\"" );
        return false;
    }

    CORE::CStringSet::const_iterator m = content.moduleDefinitionFiles.begin();
    while ( m != content.moduleDefinitionFiles.end() )
    {
        // a definition file is <module>/ModuleInfo.xml
        CORE::CString moduleName = CORE::LastSubDir( CORE::StripFilename( *m ) );
        CORE::CString moduleDir = CORE::CombinePath( modulesDir, moduleName );
        if ( !IsPlainName( moduleName ) || !CORE::CreateDirs( moduleDir ) ||
             !CORE::CopyFile( *m, CORE::CombinePath( moduleDir, "ModuleInfo.xml" ), true ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to take the module definition " + (*m) );
            return false;
        }
        ++m;
    }

    // paths in the marker are relative to the feed dir, so that the tree can be moved
    CORE::CString marker = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
                           "<ProjectGenPackageFeed Name=\"" + XmlEscape( feed.name ) + "\" Snapshot=\"" + XmlEscape( locked.id ) +
                           "\" SourceRevision=\"" + XmlEscape( locked.sourceRevision ) +
                           "\" SourceRootVariable=\"" + XmlEscape( feed.GetAttribute( "SourceRootVariable" ) ) +
                           "\" Fingerprint=\"" + XmlEscape( FingerprintOf( locked ) ) + "\">\n";

    struct SDirKind { const char* element; const CORE::CStringSet* dirs; };
    CORE::CStringSet buildFilesDirs;
    if ( !content.buildFilesDir.IsNULLOrEmpty() )
        buildFilesDirs.insert( content.buildFilesDir );
    const SDirKind dirKinds[ 4 ] = { { "CMakePrefixDir", &content.cmakePrefixDirs },
                                     { "RuntimeLibraryDir", &content.runtimeLibraryDirs },
                                     { "DebugSymbolDir", &content.debugSymbolDirs },
                                     { "BuildFilesDir", &buildFilesDirs } };
    for ( int k=0; k<4; ++k )
    {
        CORE::CStringSet::const_iterator d = dirKinds[ k ].dirs->begin();
        while ( d != dirKinds[ k ].dirs->end() )
        {
            CORE::CString relativePath = (*d).StartsWith( feedDir ) ? (*d).SubstrFromRange( feedDir.Length()+1, (*d).Length() ) : (*d);
            marker += CORE::CString( "  <" ) + dirKinds[ k ].element + " Path=\"" + XmlEscape( relativePath.ReplaceChar( '\\', '/' ) ) + "\" />\n";
            ++d;
        }
    }
    marker += "</ProjectGenPackageFeed>\n";

    return CORE::WriteStringAsTextFile( markerPath, marker );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackageManager::EscapeCMakeQuotedArgument( const CORE::CString& text )
{GUCEF_TRACE;

    const std::string in = text.STL_String();
    std::string out;
    out.reserve( in.size() );
    for ( size_t i=0; i<in.size(); ++i )
    {
        const char c = in[ i ];
        if ( '\\' == c || '"' == c || '$' == c || ';' == c )
        {
            out += '\\';
            out += c;
        }
        else
        if ( '\n' == c )
            out += "\\n";
        else
        if ( '\r' == c )
            out += "\\r";
        else
            out += c;
    }
    return CORE::CString( out );
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::WriteCMakeFile( const TPackageFeedVector& feeds ) const
{GUCEF_TRACE;

    CORE::CString lockHash = CIPackageProvider::Sha256OfFile( GetPathInPackagesDir( LockFileName ) );

    CORE::CString prefixDirs;
    CORE::CString libraryDirs;
    CORE::CString debugDirs;
    CORE::CString rootDirs;

    TPackageFeedVector::const_iterator f = feeds.begin();
    while ( f != feeds.end() )
    {
        CORE::CString markerPath = CORE::CombinePath( GetPathInPackagesDir( (*f).name ), FeedMarkerFileName );
        CORE::CDataNode document;
        const CORE::CDataNode* root = GUCEF_NULL;
        if ( !LoadXmlFile( markerPath, "ProjectGenPackageFeed", document, root ) )
            return false;

        CORE::CString sourceRootVariable = AttributeOf( *root, "SourceRootVariable" );
        if ( !IsCMakeIdentifier( sourceRootVariable ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: The SourceRootVariable of feed \"" + (*f).name +
                "\" is not a usable CMake variable name: letters, digits and '_' only" );
            return false;
        }
        CORE::CDataNode::const_iterator i = root->ConstBegin();
        while ( i != root->ConstEnd() )
        {
            // the dirs are named after what the packages hold
            CORE::CString path = "\"${CMAKE_CURRENT_LIST_DIR}/" + EscapeCMakeQuotedArgument( (*f).name + "/" + AttributeOf( **i, "Path" ) ) + "\"";
            if ( (*i)->GetName() == "CMakePrefixDir" )
                prefixDirs += "\n    " + path;
            else
            if ( (*i)->GetName() == "RuntimeLibraryDir" )
                libraryDirs += "\n    " + path;
            else
            if ( (*i)->GetName() == "DebugSymbolDir" )
                debugDirs += "\n    " + path;
            else
            if ( (*i)->GetName() == "BuildFilesDir" && !sourceRootVariable.IsNULLOrEmpty() )
                rootDirs += "set( PACKAGES_ROOT_" + sourceRootVariable + " " + path + " )\n";
            ++i;
        }
        ++f;
    }

    CORE::CString content = "# Written by ProjectGenerator packages=fetch. Do not edit\n"
                            "set( PACKAGES_LOCK_SHA256 \"" + lockHash + "\" )\n"
                            "set( PACKAGES_PREFIX_PATH" + prefixDirs + " )\n"
                            "set( PACKAGES_LIBRARY_DIRS" + libraryDirs + " )\n"
                            "set( PACKAGES_DEBUG_DIRS" + debugDirs + " )\n" +
                            rootDirs;

    return CORE::WriteStringAsTextFile( GetPathInPackagesDir( CMakeFileName ), content, false, GUCEF_NULL, true );
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::Fetch( void )
{GUCEF_TRACE;

    TPackageFeedVector feeds;
    TStringToPackageSnapshotMap lock;
    if ( !LoadFeeds( feeds ) )
        return false;
    if ( !CORE::FileExists( GetPathInPackagesDir( LockFileName ) ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: There is no " + CORE::CString( LockFileName ) + " yet, run packages=update first" );
        return false;
    }
    if ( !LoadLock( lock ) )
        return false;

    TPackageFeedVector::const_iterator f = feeds.begin();
    while ( f != feeds.end() )
    {
        TStringToPackageSnapshotMap::const_iterator s = lock.find( (*f).name );
        if ( s == lock.end() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Feed \"" + (*f).name + "\" is not in the lock, run packages=update" );
            return false;
        }
        if ( IsFeedFetched( *f, (*s).second ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageManager: Feed \"" + (*f).name + "\" is up to date" );
        }
        else
        {
            if ( !FetchFeed( *f, (*s).second ) )
                return false;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageManager: Feed \"" + (*f).name + "\": fetched snapshot \"" + (*s).second.id + "\"" );
        }
        ++f;
    }
    return WriteCMakeFile( feeds );
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::Status( void )
{GUCEF_TRACE;

    TPackageFeedVector feeds;
    TStringToPackageSnapshotMap lock;
    if ( !LoadFeeds( feeds ) )
        return false;
    if ( CORE::FileExists( GetPathInPackagesDir( LockFileName ) ) && !LoadLock( lock ) )
        return false;

    bool allFetched = true;
    TPackageFeedVector::const_iterator f = feeds.begin();
    while ( f != feeds.end() )
    {
        TStringToPackageSnapshotMap::const_iterator s = lock.find( (*f).name );
        if ( s == lock.end() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Feed \"" + (*f).name + "\": not locked" );
            allFetched = false;
        }
        else
        {
            const bool fetched = IsFeedFetched( *f, (*s).second );
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Feed \"" + (*f).name + "\": locked to snapshot \"" + (*s).second.id + "\" with " +
                CORE::ToString( (CORE::UInt32) (*s).second.packages.size() ) + " packages, " + ( fetched ? "fetched" : "not fetched" ) );
            allFetched = allFetched && fetched;
        }
        ++f;
    }
    return allFetched;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
