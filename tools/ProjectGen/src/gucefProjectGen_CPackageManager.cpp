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

#include "gucef_platform.h"

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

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

#ifndef GUCEF_PROJECTGEN_CPACKAGEREFERENCE_H
#include "gucefProjectGen_CPackageReference.h"
#define GUCEF_PROJECTGEN_CPACKAGEREFERENCE_H
#endif /* GUCEF_PROJECTGEN_CPACKAGEREFERENCE_H ? */

#ifndef GUCEF_PROJECTGEN_DATATYPES_H
#include "gucefProjectGen_DataTypes.h"
#define GUCEF_PROJECTGEN_DATATYPES_H
#endif /* GUCEF_PROJECTGEN_DATATYPES_H ? */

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
const char* CPackageManager::DefinitionsFileName = "ModuleInfo.xml";
const char* CPackageManager::LockName = "gucef-packages";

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
FingerprintOf( const CPackageManager& manager, const CPackageFeed& feed, const CPackageSnapshot& locked )
{GUCEF_TRACE;

    CORE::CString result = locked.id;
    CPackageSnapshot::TPackageRecordVector::const_iterator i = locked.packages.begin();
    while ( i != locked.packages.end() )
    {
        result += "|" + (*i).name + "=" + (*i).version + "=" + (*i).checksum;
        ++i;
    }

    // what a definition asks of its package decides what is unpacked: a feed without definitions has no such part
    CPackageFeed::TRequirementVector::const_iterator r = feed.requirements.begin();
    while ( r != feed.requirements.end() )
    {
        if ( !(*r).definitionModule.IsNULLOrEmpty() )
        {
            result += "|definition:" + (*r).definitionModule + "=" + (*r).packageName + "@" + (*r).version + "@" + JoinSet( (*r).platforms );

            // whether the package is fetched at all depends on the platforms that are targets
            if ( !manager.IsRequiredOnTarget( (*r).platforms ) )
                result += "@not-fetched";
            CORE::CStringMap::const_iterator o = (*r).options.begin();
            while ( o != (*r).options.end() )
            {
                result += ";" + (*o).first + "=" + (*o).second;
                ++o;
            }
        }
        ++r;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** The requirement of the feed that is the BinaryPackage definition of the package, if there is one */
static const CPackageFeed::SRequirement*
FindDefinitionOfPackage( const CPackageFeed& feed, const CPackageRecord& package )
{GUCEF_TRACE;

    CPackageFeed::TRequirementVector::const_iterator r = feed.requirements.begin();
    while ( r != feed.requirements.end() )
    {
        if ( !(*r).definitionModule.IsNULLOrEmpty() && (*r).packageName == package.name )
            return &(*r);
        ++r;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

struct SFoundDefinition
{
    CORE::CString alias;
    CPackageReference reference;
    CORE::CStringSet platforms;             /**< empty for all */
};

/*-------------------------------------------------------------------------*/

/** The platforms a Platform attribute names, aliases such as mswin resolved. Empty for all platforms */
static CORE::CStringSet
ResolvePlatforms( const CORE::CString& platformAttribute )
{GUCEF_TRACE;

    CORE::CStringSet platforms;
    if ( platformAttribute.IsNULLOrEmpty() )
        return platforms;
    platforms = ResolveMultiPlatformName( platformAttribute );
    if ( platforms.end() != platforms.find( KnownPlatforms::AllPlatforms ) )
        platforms.clear();
    return platforms;
}

/*-------------------------------------------------------------------------*/

static void
CollectDefinitions( const CORE::CDataNode& node, std::vector< SFoundDefinition >& found, CORE::CString& problem )
{GUCEF_TRACE;

    if ( node.GetName() == "ModuleInfoEntry" )
    {
        // the entry with the name of the module is the template, the entries with only a platform add to it
        CORE::CString alias;
        CORE::CDataNode::const_iterator i = node.ConstBegin();
        while ( i != node.ConstEnd() && alias.IsNULLOrEmpty() )
        {
            if ( (*i)->GetName() == "Module" )
                alias = AttributeOf( **i, "Name" );
            ++i;
        }

        i = node.ConstBegin();
        while ( i != node.ConstEnd() )
        {
            if ( (*i)->GetName() == "Module" && GUCEF_NULL != (*i)->Find( "Package" ) )
            {
                CPackageReference reference;
                CORE::CDataNodeSerializableSettings settings;
                reference.Deserialize( **i, settings );
                if ( alias.IsNULLOrEmpty() || !reference.IsSet() )
                    problem = "a Package element needs a module with a Name, and a Feed and an ExternalPackageName";
                {
                    SFoundDefinition definition;
                    definition.alias = alias;
                    definition.reference = reference;
                    definition.platforms = ResolvePlatforms( AttributeOf( **i, "Platform" ) );
                    found.push_back( definition );
                }
            }
            ++i;
        }
        return;
    }

    CORE::CDataNode::const_iterator c = node.ConstBegin();
    while ( c != node.ConstEnd() )
    {
        CollectDefinitions( **c, found, problem );
        ++c;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackageManager::CPackageManager( const CORE::CString& packagesDir )
    : m_packagesDir( packagesDir )
    , m_targetPlatforms( GetHostPlatforms() )
    , m_lockWaitSeconds( 600 )
    , m_lock( GUCEF_NULL )
    , m_lockDepth( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackageManager::~CPackageManager()
{GUCEF_TRACE;

    delete m_lock;
    m_lock = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CPackageManager::SetLockWaitSeconds( CORE::UInt32 seconds )
{GUCEF_TRACE;

    m_lockWaitSeconds = seconds;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackageManager::GetLockFolder( void ) const
{GUCEF_TRACE;

    return CORE::CombinePath( m_packagesDir, ".lock" );
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::AcquireLock( void ) const
{GUCEF_TRACE;

    if ( m_lockDepth > 0 )
    {
        ++m_lockDepth;
        return true;
    }

    // no folder to lock in (a read only tree): nothing to keep apart from other processes that could not write either
    CORE::CString folder = GetLockFolder();
    if ( !CORE::CreateDirs( folder ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageManager: Unable to make " + folder + ", the packages dir is not locked" );
        ++m_lockDepth;
        return true;
    }

    if ( GUCEF_NULL == m_lock )
        m_lock = new CORE::CSingleInstance( LockName, folder );

    const CORE::UInt64 start = MT::PrecisionTickCount();
    bool announced = false;
    while ( !m_lock->TryBecomePrimary() )
    {
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) >= (CORE::Float64) m_lockWaitSeconds * 1000.0 )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Another process works in " + m_packagesDir + " and did not finish in " +
                CORE::ToString( m_lockWaitSeconds ) + " seconds" );
            return false;
        }
        if ( !announced )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageManager: Waiting for another process that works in " + m_packagesDir );
            announced = true;
        }
        MT::ThreadDelay( 200 );
    }
    m_lockDepth = 1;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackageManager::ReleaseLock( void ) const
{GUCEF_TRACE;

    if ( m_lockDepth > 0 && 0 == --m_lockDepth && GUCEF_NULL != m_lock )
        m_lock->Release();
}

/*-------------------------------------------------------------------------*/

CPackageManager::CLockScope::CLockScope( const CPackageManager& manager )
    : m_manager( manager )
    , m_held( manager.AcquireLock() )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackageManager::CLockScope::~CLockScope()
{GUCEF_TRACE;

    if ( m_held )
        m_manager.ReleaseLock();
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::CLockScope::IsHeld( void ) const
{GUCEF_TRACE;

    return m_held;
}

/*-------------------------------------------------------------------------*/

CORE::CStringSet
CPackageManager::GetHostPlatforms( void )
{GUCEF_TRACE;

    CORE::CStringSet platforms;
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    platforms.insert( KnownPlatforms::Win32 );
    platforms.insert( KnownPlatforms::Win64 );
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    platforms.insert( KnownPlatforms::Linux32 );
    platforms.insert( KnownPlatforms::Linux64 );
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )
    platforms.insert( KnownPlatforms::Android32 );
    platforms.insert( KnownPlatforms::Android64 );
    #elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_APPLE_MACOS )
    platforms.insert( "osx" );
    #endif
    return platforms;
}

/*-------------------------------------------------------------------------*/

void
CPackageManager::SetTargetPlatforms( const CORE::CString& platforms )
{GUCEF_TRACE;

    if ( platforms.IsNULLOrEmpty() )
    {
        m_targetPlatforms = GetHostPlatforms();
        return;
    }
    m_targetPlatforms = ResolveMultiPlatformName( platforms );
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::IsRequiredOnTarget( const CORE::CStringSet& platforms ) const
{GUCEF_TRACE;

    if ( platforms.empty() || m_targetPlatforms.end() != m_targetPlatforms.find( KnownPlatforms::AllPlatforms ) )
        return true;
    CORE::CStringSet::const_iterator p = platforms.begin();
    while ( p != platforms.end() )
    {
        if ( m_targetPlatforms.end() != m_targetPlatforms.find( (*p) ) )
            return true;
        ++p;
    }
    return false;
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

    // the packages that BinaryPackage definitions name are requirements of their feeds
    TDefinitionVector definitions;
    if ( !LoadDefinitions( definitions ) )
        return false;
    TDefinitionVector::const_iterator d = definitions.begin();
    while ( d != definitions.end() )
    {
        TPackageFeedVector::iterator f = feeds.begin();
        while ( f != feeds.end() && (*f).name != (*d).feedName )
            ++f;
        if ( f == feeds.end() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: The definition of " + (*d).requirement.definitionModule + " names feed \"" +
                (*d).feedName + "\", which is not in " + FeedsFileName );
            return false;
        }
        (*f).requirements.push_back( (*d).requirement );
        ++d;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::LoadDefinitions( TDefinitionVector& definitions ) const
{GUCEF_TRACE;

    CORE::CString filePath = GetPathInPackagesDir( DefinitionsFileName );
    if ( !CORE::FileExists( filePath ) )
        return true;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec = GetXmlDStoreCodec();
    CORE::CDataNode document;
    if ( codec.IsNULL() || !codec->BuildDataTree( &document, filePath ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to load \"" + filePath + "\"" );
        return false;
    }

    std::vector< SFoundDefinition > found;
    CORE::CString problem;
    CollectDefinitions( document, found, problem );
    if ( !problem.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: " + filePath + ": " + problem );
        return false;
    }

    for ( size_t i=0; i<found.size(); ++i )
    {
        const CORE::CString& alias = found[ i ].alias;
        const CPackageReference& reference = found[ i ].reference;
        if ( !IsPlainName( alias ) || !IsPlainName( reference.feedName ) || reference.version.IsNULLOrEmpty() ||
             !IsPlainName( GetPackageDirName( reference.externalPackageName ) ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: The definition of " + alias + " in " + filePath +
                " needs a module name, a feed, a package name and the exact version of the package, all usable as a name in a path" );
            return false;
        }

        // the same package on several platforms is one requirement
        bool known = false;
        for ( size_t k=0; k<definitions.size() && !known; ++k )
        {
            const CPackageFeed::SRequirement& other = definitions[ k ].requirement;
            if ( definitions[ k ].feedName == reference.feedName && other.packageName == reference.externalPackageName )
            {
                if ( other.version != reference.version || other.definitionModule != alias )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Package " + reference.externalPackageName + " of feed " + reference.feedName +
                        " is named by definitions with different versions or aliases in " + filePath );
                    return false;
                }
                // the same package on several platforms is one requirement for all of them: no platform names means all
                if ( other.platforms.empty() || found[ i ].platforms.empty() )
                    definitions[ k ].requirement.platforms.clear();
                else
                    definitions[ k ].requirement.platforms.insert( found[ i ].platforms.begin(), found[ i ].platforms.end() );
                known = true;
            }
        }
        if ( !known )
        {
            SDefinition definition;
            definition.feedName = reference.feedName;
            definition.requirement.packageName = reference.externalPackageName;
            definition.requirement.version = reference.version;
            definition.requirement.definitionModule = alias;
            definition.requirement.options = reference.options;
            definition.requirement.platforms = found[ i ].platforms;
            definitions.push_back( definition );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackageManager::GetPackageDirName( const CORE::CString& externalPackageName )
{GUCEF_TRACE;

    return externalPackageName.ReplaceChar( ':', '_' ).ReplaceChar( '/', '_' ).ReplaceChar( '\\', '_' );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackageManager::GetPackageDir( const CORE::CString& feedName, const CORE::CString& externalPackageName ) const
{GUCEF_TRACE;

    return CORE::CombinePath( GetPathInPackagesDir( feedName ), GetPackageDirName( externalPackageName ) );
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
                    package.description = AttributeOf( **p, "Description" );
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
                           "\" Modules=\"" + XmlEscape( JoinSet( (*p).modules ) ) + "\"" + ( (*p).isBuildTool ? " Tool=\"true\"" : "" ) +
                           ( (*p).description.IsNULLOrEmpty() ? CORE::CString::Empty : " Description=\"" + XmlEscape( (*p).description ) + "\"" ) + " />\n";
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
            if ( ( !(*r).packageName.IsNULLOrEmpty() && package.name == (*r).packageName &&
                   ( (*r).version.IsNULLOrEmpty() || package.version == (*r).version ) ) ||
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

    CLockScope dirLock( *this );
    if ( !dirLock.IsHeld() )
        return false;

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

        // what is locked again as it was keeps what is known about it
        const CPackageSnapshot previous = lock[ feed.name ];
        for ( size_t s=0; s<selected.packages.size(); ++s )
        {
            for ( size_t o=0; o<previous.packages.size(); ++o )
            {
                if ( previous.packages[ o ].name == selected.packages[ s ].name && previous.packages[ o ].version == selected.packages[ s ].version &&
                     previous.packages[ o ].checksum == selected.packages[ s ].checksum )
                {
                    selected.packages[ s ].description = previous.packages[ o ].description;
                }
            }
        }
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
    if ( !Fetch() )
        return false;

    const CORE::CStringSet allAliases;
    bool changed = false;
    if ( !CompleteDescriptions( feeds, allAliases, lock, changed ) )
        return false;
    if ( changed && !SaveLock( lock, feeds ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to write the lock file" );
        return false;
    }
    return WriteStoredDescriptions( feeds, allAliases, lock, true );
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
    return AttributeOf( *root, "Fingerprint" ) == FingerprintOf( *this, feed, locked );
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
        // a package that a definition names for other platforms than the targets is not fetched
        const CPackageFeed::SRequirement* packageDefinition = FindDefinitionOfPackage( feed, *p );
        if ( GUCEF_NULL != packageDefinition && !IsRequiredOnTarget( packageDefinition->platforms ) )
        {
            files.push_back( CORE::CString::Empty );
            ++p;
            continue;
        }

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
        const CPackageFeed::SRequirement* definition = FindDefinitionOfPackage( feed, locked.packages[ i ] );
        if ( files[ i ].IsNULLOrEmpty() )
        {
            // not for the targets
            continue;
        }
        if ( GUCEF_NULL != definition )
        {
            // a package that a definition names has a dir of its own, with the description the provider wrote for it
            if ( !provider->ServesPackageDefinitions() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: The provider of feed \"" + feed.name + "\" does not serve BinaryPackage definitions, " +
                    "which is what names " + locked.packages[ i ].name );
                return false;
            }
            CORE::CString packageDirName = GetPackageDirName( locked.packages[ i ].name );
            if ( packageDirName == "downloads" || packageDirName == "prefix" || packageDirName == "modules" || packageDirName == "work" )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: The package " + locked.packages[ i ].name + " has a name that is used for a dir of the feed" );
                return false;
            }
            CORE::CString packageDir = CORE::CombinePath( feedDir, packageDirName );
            if ( ( CORE::DirExists( packageDir ) && !CORE::DeleteDir( packageDir, true ) ) || !CORE::CreateDirs( packageDir ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to clear " + packageDir );
                return false;
            }
            if ( !provider->Unpack( feed, locked.packages[ i ], files[ i ], packageDir ) ||
                 !provider->DescribePackage( feed, locked.packages[ i ], *definition, packageDir ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to unpack " + files[ i ] );
                return false;
            }
        }
        else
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
                           "\" Fingerprint=\"" + XmlEscape( FingerprintOf( *this, feed, locked ) ) + "\">\n";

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

    CLockScope dirLock( *this );
    if ( !dirLock.IsHeld() )
        return false;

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

    const CORE::CStringSet allAliases;
    if ( !WriteStoredDescriptions( feeds, allAliases, lock, false ) )
        return false;
    return WriteCMakeFile( feeds );
}

/*-------------------------------------------------------------------------*/

/** The text on one line, for an attribute in the lock */
static CORE::CString
ToSingleLine( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CString result = text.ReplaceChar( '\r', ' ' ).ReplaceChar( '\n', ' ' ).ReplaceChar( '\t', ' ' );
    while ( 0 <= result.HasSubstr( "  ", true ) )
        result = result.ReplaceSubstr( "  ", " " );
    return result.Trim( true ).Trim( false );
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::CompleteDescriptions( const TPackageFeedVector& feeds, const CORE::CStringSet& moduleAliases, TStringToPackageSnapshotMap& lock, bool& changed ) const
{GUCEF_TRACE;

    for ( size_t f=0; f<feeds.size(); ++f )
    {
        const CPackageFeed& feed = feeds[ f ];
        TStringToPackageSnapshotMap::iterator s = lock.find( feed.name );
        if ( s == lock.end() )
            continue;

        for ( size_t p=0; p<(*s).second.packages.size(); ++p )
        {
            CPackageRecord& package = (*s).second.packages[ p ];
            const CPackageFeed::SRequirement* definition = FindDefinitionOfPackage( feed, package );
            if ( GUCEF_NULL == definition || !package.description.IsNULLOrEmpty() )
                continue;
            if ( !moduleAliases.empty() && moduleAliases.end() == moduleAliases.find( definition->definitionModule ) )
                continue;

            CORE::CString packageDir = GetPackageDir( feed.name, package.name );
            CORE::CString descriptionFile = CORE::CombinePath( packageDir, DefinitionsFileName );
            CORE::CString text;
            if ( IsRequiredOnTarget( definition->platforms ) && CORE::FileExists( descriptionFile ) )
            {
                CORE::LoadTextFileAsString( descriptionFile, text, true, "\n" );
            }
            else
            {
                // not for the targets, or not fetched: unpacked in a dir of its own just to see what the provider makes of it
                CPackageProviderLease provider = CProjectGenGlobal::Instance()->GetPackageProviderManager().GetPackageProvider( feed.type );
                if ( GUCEF_NULL == provider || !provider->ServesPackageDefinitions() )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: No package provider that serves BinaryPackage definitions is loaded for \"" + feed.type + "\" feeds" );
                    return false;
                }
                CORE::CString downloadsDir = CORE::CombinePath( GetPathInPackagesDir( feed.name ), "downloads" );
                CORE::CString workDir = CORE::CombinePath( CORE::CombinePath( GetPathInPackagesDir( feed.name ), "work" ), GetPackageDirName( package.name ) );
                if ( !CORE::CreateDirs( downloadsDir ) )
                    return false;
                CORE::CString filePath = CORE::CombinePath( downloadsDir, provider->GetPackageFileName( package ) );
                const bool wasThere = CORE::FileExists( filePath ) && provider->Verify( feed, package, filePath );
                if ( !wasThere )
                {
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageManager: Downloading " + package.name + " " + package.version + " to record what it is" );
                    if ( !provider->Fetch( feed, package, filePath ) || !provider->Verify( feed, package, filePath ) )
                    {
                        CORE::DeleteFile( filePath );
                        return false;
                    }
                }
                CORE::DeleteDir( workDir, true );
                bool described = CORE::CreateDirs( workDir ) && provider->Unpack( feed, package, filePath, workDir ) &&
                                 provider->DescribePackage( feed, package, *definition, workDir );
                if ( described )
                    CORE::LoadTextFileAsString( CORE::CombinePath( workDir, DefinitionsFileName ), text, true, "\n" );
                CORE::DeleteDir( CORE::CombinePath( GetPathInPackagesDir( feed.name ), "work" ), true );
                if ( !wasThere )
                    CORE::DeleteFile( filePath );
                if ( !described )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to unpack and describe " + package.name );
                    return false;
                }
            }

            package.description = ToSingleLine( text );
            if ( package.description.IsNULLOrEmpty() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: The provider wrote no description of " + package.name );
                return false;
            }
            changed = true;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::WriteStoredDescriptions( const TPackageFeedVector& feeds, const CORE::CStringSet& moduleAliases, const TStringToPackageSnapshotMap& lock, bool mustBeComplete ) const
{GUCEF_TRACE;

    for ( size_t f=0; f<feeds.size(); ++f )
    {
        const CPackageFeed& feed = feeds[ f ];
        TStringToPackageSnapshotMap::const_iterator s = lock.find( feed.name );
        if ( s == lock.end() )
            continue;

        for ( size_t p=0; p<(*s).second.packages.size(); ++p )
        {
            const CPackageRecord& package = (*s).second.packages[ p ];
            const CPackageFeed::SRequirement* definition = FindDefinitionOfPackage( feed, package );
            if ( GUCEF_NULL == definition || IsRequiredOnTarget( definition->platforms ) )
                continue;
            if ( !moduleAliases.empty() && moduleAliases.end() == moduleAliases.find( definition->definitionModule ) )
                continue;

            if ( package.description.IsNULLOrEmpty() )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageManager: " + package.name + " is not fetched for the target platforms and the lock has no description of it, run packages=update" );
                if ( mustBeComplete )
                    return false;
                continue;
            }

            CORE::CString packageDir = GetPackageDir( feed.name, package.name );
            if ( !CORE::CreateDirs( packageDir ) ||
                 !CORE::WriteStringAsTextFile( CORE::CombinePath( packageDir, DefinitionsFileName ), package.description + "\n", true, "\n" ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to write the description of " + package.name + " in " + packageDir );
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackageManager::EnsureDefinitions( const CORE::CStringSet& moduleAliases, bool mayLock )
{GUCEF_TRACE;

    CLockScope dirLock( *this );
    if ( !dirLock.IsHeld() )
        return false;

    TDefinitionVector definitions;
    if ( !LoadDefinitions( definitions ) )
        return false;

    TDefinitionVector needed;
    TDefinitionVector::const_iterator d = definitions.begin();
    while ( d != definitions.end() )
    {
        if ( moduleAliases.end() != moduleAliases.find( (*d).requirement.definitionModule ) )
            needed.push_back( *d );
        ++d;
    }
    if ( needed.empty() )
        return true;

    TPackageFeedVector feeds;
    if ( !LoadFeeds( feeds ) )
        return false;
    TStringToPackageSnapshotMap lock;
    if ( CORE::FileExists( GetPathInPackagesDir( LockFileName ) ) && !LoadLock( lock ) )
        return false;

    // what is not locked, or locked at another version, per feed
    typedef std::map< CORE::CString, CPackageFeed::TRequirementVector > TStringToRequirementsMap;
    TStringToRequirementsMap missing;
    CORE::CStringSet neededFeedNames;
    for ( size_t i=0; i<needed.size(); ++i )
    {
        neededFeedNames.insert( needed[ i ].feedName );
        bool locked = false;
        TStringToPackageSnapshotMap::const_iterator s = lock.find( needed[ i ].feedName );
        if ( s != lock.end() )
        {
            CPackageSnapshot::TPackageRecordVector::const_iterator p = (*s).second.packages.begin();
            while ( p != (*s).second.packages.end() )
            {
                locked = locked || ( (*p).name == needed[ i ].requirement.packageName && (*p).version == needed[ i ].requirement.version );
                ++p;
            }
        }
        if ( !locked )
            missing[ needed[ i ].feedName ].push_back( needed[ i ].requirement );
    }

    if ( !missing.empty() )
    {
        if ( !mayLock )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: " + needed[ 0 ].requirement.packageName + " " + needed[ 0 ].requirement.version +
                " (or another package a definition names) is not in " + LockFileName + ", run packages=update" );
            return false;
        }

        TStringToRequirementsMap::const_iterator m = missing.begin();
        while ( m != missing.end() )
        {
            TPackageFeedVector::const_iterator f = feeds.begin();
            while ( f != feeds.end() && (*f).name != (*m).first )
                ++f;
            if ( f == feeds.end() )
                return false;

            CPackageProviderLease provider = CProjectGenGlobal::Instance()->GetPackageProviderManager().GetPackageProvider( (*f).type );
            if ( GUCEF_NULL == provider )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: No package provider plugin is loaded for \"" + (*f).type + "\" feeds" );
                return false;
            }
            if ( !provider->ServesPackageDefinitions() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: The provider of feed \"" + (*f).name + "\" does not serve BinaryPackage definitions" );
                return false;
            }

            // only what the definitions need is resolved: the rest of the lock stays as it is
            CPackageFeed resolveFeed = (*f);
            resolveFeed.requirements = (*m).second;

            CORE::CString workDir = CORE::CombinePath( GetPathInPackagesDir( (*f).name ), "work" );
            CORE::CreateDirs( workDir );
            CPackageSnapshot available;
            const bool resolved = provider->Resolve( resolveFeed, CORE::CString::Empty, workDir, available );
            CORE::DeleteDir( workDir, true );
            if ( !resolved )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to resolve the packages of the definitions of feed \"" + (*f).name + "\"" );
                return false;
            }
            CPackageSnapshot selected;
            if ( !SelectPackages( resolveFeed, available, selected ) )
                return false;

            CPackageSnapshot& snapshot = lock[ (*f).name ];
            if ( snapshot.id.IsNULLOrEmpty() )
                snapshot.id = selected.id;
            for ( size_t s=0; s<selected.packages.size(); ++s )
            {
                bool replaced = false;
                for ( size_t p=0; p<snapshot.packages.size() && !replaced; ++p )
                {
                    if ( snapshot.packages[ p ].name == selected.packages[ s ].name )
                    {
                        snapshot.packages[ p ] = selected.packages[ s ];
                        replaced = true;
                    }
                }
                if ( !replaced )
                    snapshot.packages.push_back( selected.packages[ s ] );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageManager: Feed \"" + (*f).name + "\": locked " + selected.packages[ s ].name + " " + selected.packages[ s ].version );
            }
            ++m;
        }
        if ( !SaveLock( lock, feeds ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to write the lock file" );
            return false;
        }
    }

    TPackageFeedVector::const_iterator f = feeds.begin();
    while ( f != feeds.end() )
    {
        if ( neededFeedNames.end() != neededFeedNames.find( (*f).name ) )
        {
            const CPackageSnapshot& locked = lock[ (*f).name ];
            if ( !IsFeedFetched( *f, locked ) )
            {
                if ( !FetchFeed( *f, locked ) )
                    return false;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PackageManager: Feed \"" + (*f).name + "\": fetched what the definitions need" );
            }
        }
        ++f;
    }

    // what the build files of the other platforms need to know about a package that is not fetched for the targets
    if ( mayLock )
    {
        bool changed = false;
        if ( !CompleteDescriptions( feeds, moduleAliases, lock, changed ) )
            return false;
        if ( changed && !SaveLock( lock, feeds ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackageManager: Unable to write the lock file" );
            return false;
        }
    }
    return WriteStoredDescriptions( feeds, moduleAliases, lock, true );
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
