/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CGLOBPATTERN_H
#include "gucefCORE_CGlobPattern.h"
#define GUCEF_CORE_CGLOBPATTERN_H
#endif /* GUCEF_CORE_CGLOBPATTERN_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#include "gucefPATCHER_CReleasePublisherSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CReleasePublisherSettings::DefaultComponentName = "base";
const CORE::CString CReleasePublisherSettings::DefaultCpuThreadPoolName = "patcher.cpu";
const CORE::CString CReleasePublisherSettings::DefaultJobThreadPoolName = "patcher.io";
const CORE::CString CReleasePublisherSettings::DefaultDocumentCodec = "json";
const UInt64 CReleasePublisherSettings::DefaultZlibBelowBytes = 8 * 1024 * 1024;
const UInt64 CReleasePublisherSettings::DefaultTreeSidecarFromBytes = 8 * 1024 * 1024;
const UInt32 CReleasePublisherSettings::DefaultReadChunkBytes = 1024 * 1024;
const UInt32 CReleasePublisherSettings::DefaultLeavesPerTask = 256;
const UInt64 CReleasePublisherSettings::NeverBytes = GUCEF_UINT64MAX;
const UInt32 CReleasePublisherSettings::DefaultMaxLinkDepth = 16;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Reads a number of 32 bits written as decimal text */
bool
ReadUInt32( const CORE::CDataNode& node, const CORE::CString& name, UInt32& value )
{GUCEF_TRACE;

    UInt64 wide = value;
    if ( !CReleaseDocumentRules::ReadUInt64( node, name, false, value, wide ) || wide > GUCEF_UINT32MAX )
        return false;
    value = (UInt32) wide;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads a text field when it is there */
void
ReadOptionalString( const CORE::CDataNode& node, const CORE::CString& name, CORE::CString& value )
{GUCEF_TRACE;

    if ( GUCEF_NULL != node.FindChild( name ) || GUCEF_NULL != node.GetAttribute( name ) )
        value = CReleaseDocumentRules::ReadString( node, name );
}

/*-------------------------------------------------------------------------*/

/** Reads a list of texts when it is there: an array, or one text with comma separated elements */
void
ReadOptionalStringList( const CORE::CDataNode& node, const CORE::CString& name, CORE::CString::StringVector& values )
{GUCEF_TRACE;

    CORE::CString::StringVector read;
    if ( node.GetStringListByName( name, read, ',' ) )
        values = read;
}

/*-------------------------------------------------------------------------*/

bool
AreValidGlobs( const CORE::CString::StringVector& patterns, CORE::CString& problem )
{GUCEF_TRACE;

    for ( size_t i=0; i<patterns.size(); ++i )
    {
        CORE::CGlobPattern glob;
        if ( patterns[ i ].IsNULLOrEmpty() || !glob.SetPattern( patterns[ i ] ) )
        {
            problem = "the rule \"" + patterns[ i ] + "\" is not a valid glob pattern";
            return false;
        }
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleasePublisherSettings::SComponentRule::SComponentRule( void )
    : name()
    , ownership( CReleaseComponent::OwnershipLauncher )
    , optional( false )
    , includes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePublisherSettings::SComponentRule::SComponentRule( const CORE::CString& componentName, const CORE::CString& componentOwnership, bool isOptional )
    : name( componentName )
    , ownership( componentOwnership )
    , optional( isOptional )
    , includes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePublisherSettings::CReleasePublisherSettings( void )
    : CORE::CIDataNodeSerializable()
    , sourcePath()
    , repositoryPath()
    , product()
    , channel()
    , sequence( 0 )
    , version()
    , createdUtc( 0 )
    , expiresUtc( 0 )
    , platforms()
    , minimumEngineVersion()
    , includes()
    , excludes()
    , caseSensitiveRules( false )
    , components()
    , symlinkPolicy( SYMLINKS_COPY )
    , packDelta()
    , maxLinkDepth( DefaultMaxLinkDepth )
    , zlibBelowBytes( DefaultZlibBelowBytes )
    , zlibDenyExtensions()
    , treeSidecarFromBytes( DefaultTreeSidecarFromBytes )
    , readChunkBytes( DefaultReadChunkBytes )
    , leavesPerTask( DefaultLeavesPerTask )
    , maxFilesInFlight( 0 )
    , cpuThreadPoolName( DefaultCpuThreadPoolName )
    , cpuThreads( 0 )
    , jobThreadPoolName( DefaultJobThreadPoolName )
    , documentCodec( DefaultDocumentCodec )
{GUCEF_TRACE;

    GetDefaultZlibDenyExtensions( zlibDenyExtensions );
}

/*-------------------------------------------------------------------------*/

CReleasePublisherSettings::CReleasePublisherSettings( const CReleasePublisherSettings& src )
    : CORE::CIDataNodeSerializable( src )
    , sourcePath( src.sourcePath )
    , repositoryPath( src.repositoryPath )
    , product( src.product )
    , channel( src.channel )
    , sequence( src.sequence )
    , version( src.version )
    , createdUtc( src.createdUtc )
    , expiresUtc( src.expiresUtc )
    , platforms( src.platforms )
    , minimumEngineVersion( src.minimumEngineVersion )
    , includes( src.includes )
    , excludes( src.excludes )
    , caseSensitiveRules( src.caseSensitiveRules )
    , components( src.components )
    , symlinkPolicy( src.symlinkPolicy )
    , packDelta( src.packDelta )
    , maxLinkDepth( src.maxLinkDepth )
    , zlibBelowBytes( src.zlibBelowBytes )
    , zlibDenyExtensions( src.zlibDenyExtensions )
    , treeSidecarFromBytes( src.treeSidecarFromBytes )
    , readChunkBytes( src.readChunkBytes )
    , leavesPerTask( src.leavesPerTask )
    , maxFilesInFlight( src.maxFilesInFlight )
    , cpuThreadPoolName( src.cpuThreadPoolName )
    , cpuThreads( src.cpuThreads )
    , jobThreadPoolName( src.jobThreadPoolName )
    , documentCodec( src.documentCodec )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePublisherSettings::~CReleasePublisherSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePublisherSettings&
CReleasePublisherSettings::operator=( const CReleasePublisherSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        sourcePath = src.sourcePath;
        repositoryPath = src.repositoryPath;
        product = src.product;
        channel = src.channel;
        sequence = src.sequence;
        version = src.version;
        createdUtc = src.createdUtc;
        expiresUtc = src.expiresUtc;
        platforms = src.platforms;
        minimumEngineVersion = src.minimumEngineVersion;
        includes = src.includes;
        excludes = src.excludes;
        caseSensitiveRules = src.caseSensitiveRules;
        components = src.components;
        symlinkPolicy = src.symlinkPolicy;
        packDelta = src.packDelta;
        maxLinkDepth = src.maxLinkDepth;
        zlibBelowBytes = src.zlibBelowBytes;
        zlibDenyExtensions = src.zlibDenyExtensions;
        treeSidecarFromBytes = src.treeSidecarFromBytes;
        readChunkBytes = src.readChunkBytes;
        leavesPerTask = src.leavesPerTask;
        maxFilesInFlight = src.maxFilesInFlight;
        cpuThreadPoolName = src.cpuThreadPoolName;
        cpuThreads = src.cpuThreads;
        jobThreadPoolName = src.jobThreadPoolName;
        documentCodec = src.documentCodec;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const char*
CReleasePublisherSettings::SymlinkPolicyToString( TSymlinkPolicy policy )
{GUCEF_TRACE;

    switch ( policy )
    {
        case SYMLINKS_COPY:     return "copy";
        case SYMLINKS_SKIP:     return "skip";
        case SYMLINKS_ERROR:    return "error";
        default:                return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublisherSettings::SymlinkPolicyFromString( const CORE::CString& text, TSymlinkPolicy& policy )
{GUCEF_TRACE;

    const CORE::CString lower = text.Lowercase();
    if ( "copy" == lower )
        policy = SYMLINKS_COPY;
    else
    if ( "skip" == lower )
        policy = SYMLINKS_SKIP;
    else
    if ( "error" == lower )
        policy = SYMLINKS_ERROR;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CReleasePublisherSettings::GetDefaultZlibDenyExtensions( CORE::CString::StringSet& extensions )
{GUCEF_TRACE;

    static const char* const compressed[] =
    {
        "zip", "gz", "tgz", "bz2", "tbz2", "xz", "txz", "7z", "rar", "zst", "lz4", "lzma", "cab", "jar", "apk", "msi",
        "png", "jpg", "jpeg", "gif", "webp", "avif", "heic", "ktx2", "basis", "woff", "woff2",
        "mp3", "ogg", "oga", "opus", "flac", "aac", "m4a", "wma",
        "mp4", "m4v", "mkv", "webm", "avi", "mov", "wmv", "bik", "bk2",
        "guppack", "guppackdelta", "gupvol"
    };
    extensions.clear();
    for ( size_t i=0; i<sizeof( compressed ) / sizeof( compressed[ 0 ] ); ++i )
        extensions.insert( compressed[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CReleasePublisherSettings::GetEffectiveComponents( TComponentRuleVector& rules ) const
{GUCEF_TRACE;

    rules = components;
    if ( rules.empty() )
        rules.push_back( SComponentRule( DefaultComponentName, CReleaseComponent::OwnershipLauncher, false ) );
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublisherSettings::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    if ( sourcePath.IsNULLOrEmpty() )
        problem = "no source path is given";
    else if ( repositoryPath.IsNULLOrEmpty() )
        problem = "no repository path is given";
    else if ( !CReleaseDocumentRules::IsIdentifier( product ) )
        problem = "the product \"" + product + "\" is not an identifier ([A-Za-z0-9._-], at most 128 characters)";
    else if ( CRepositoryLayout::IsReservedTopLevelName( product ) )
        problem = "the product \"" + product + "\" is the name of a directory of the repository itself";
    else if ( !CReleaseDocumentRules::IsIdentifier( channel ) )
        problem = "the channel \"" + channel + "\" is not an identifier ([A-Za-z0-9._-], at most 128 characters)";
    else if ( !CReleaseDocumentRules::IsDisplayText( version, CReleaseDocumentRules::MaxTextBytes, true ) )
        problem = "the version is not valid display text";
    else if ( !CReleaseDocumentRules::IsDisplayText( minimumEngineVersion, CReleaseDocumentRules::MaxTextBytes, true ) )
        problem = "the minimum engine version is not valid display text";
    else if ( 0 != expiresUtc && 0 != createdUtc && expiresUtc <= createdUtc )
        problem = "the expiry is not after the creation time";
    else if ( 0 == maxLinkDepth )
        problem = "the link depth must be at least 1: use the policy skip to leave links out";
    else if ( 0 == readChunkBytes || 0 != readChunkBytes % ( 64 * 1024 ) || readChunkBytes > 64 * 1024 * 1024 )
        problem = "the read chunk size must be a multiple of 64 KiB, at most 64 MiB";
    else if ( 0 == leavesPerTask )
        problem = "the leaves per task must be at least 1";
    else if ( cpuThreadPoolName.IsNULLOrEmpty() || jobThreadPoolName.IsNULLOrEmpty() )
        problem = "the thread pools must have names";
    else if ( cpuThreadPoolName == jobThreadPoolName )
        problem = "the job and the hashing need different thread pools: the job waits for the hashing";
    else if ( documentCodec.IsNULLOrEmpty() )
        problem = "no document codec is given";
    if ( !problem.IsNULLOrEmpty() )
        return false;

    for ( size_t p=0; p<platforms.size(); ++p )
    {
        if ( !CReleaseDocumentRules::IsIdentifier( platforms[ p ].os ) ||
             ( !platforms[ p ].arch.IsNULLOrEmpty() && !CReleaseDocumentRules::IsIdentifier( platforms[ p ].arch ) ) )
        {
            problem = "the platform \"" + platforms[ p ].os + "/" + platforms[ p ].arch + "\" is not valid";
            return false;
        }
    }
    if ( !AreValidGlobs( includes, problem ) || !AreValidGlobs( excludes, problem ) )
        return false;

    CORE::CString::StringSet names;
    for ( size_t c=0; c<components.size(); ++c )
    {
        const SComponentRule& rule = components[ c ];
        if ( !CReleaseDocumentRules::IsIdentifier( rule.name ) )
            problem = "the component \"" + rule.name + "\" is not an identifier";
        else if ( rule.ownership != CReleaseComponent::OwnershipLauncher && rule.ownership != CReleaseComponent::OwnershipStore )
            problem = "the component \"" + rule.name + "\" has the ownership \"" + rule.ownership + "\", not \"launcher\" or \"store\"";
        else if ( !names.insert( rule.name ).second )
            problem = "the component \"" + rule.name + "\" is there twice";
        else
            AreValidGlobs( rule.includes, problem );
        if ( !problem.IsNULLOrEmpty() )
            return false;
    }
    if ( !packDelta.IsValid( problem ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublisherSettings::Serialize( CORE::CDataNode& domRootNode                        ,
                                      const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "sourcePath", sourcePath );
    domRootNode.SetAttribute( "repositoryPath", repositoryPath );
    domRootNode.SetAttribute( "product", product );
    domRootNode.SetAttribute( "channel", channel );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "sequence", sequence );
    domRootNode.SetAttribute( "version", version );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "createdUtc", createdUtc );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "expiresUtc", expiresUtc );
    domRootNode.SetAttribute( "minimumEngineVersion", minimumEngineVersion );

    CORE::CDataNode* platformList = domRootNode.AddChild( "platforms", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == platformList )
        return false;
    for ( size_t p=0; p<platforms.size(); ++p )
    {
        CORE::CDataNode* platformNode = platformList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == platformNode )
            return false;
        platformNode->SetAttribute( "os", platforms[ p ].os );
        platformNode->SetAttribute( "arch", platforms[ p ].arch );
    }

    if ( !domRootNode.SetValuesOfChildByName( "include", includes ) || !domRootNode.SetValuesOfChildByName( "exclude", excludes ) )
        return false;
    domRootNode.SetAttribute( "caseSensitiveRules", caseSensitiveRules ? "true" : "false" );
    domRootNode.SetAttribute( "symlinks", SymlinkPolicyToString( symlinkPolicy ) );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "maxLinkDepth", maxLinkDepth );
    {
        CORE::CDataNode* packDeltaNode = domRootNode.AddChild( "packDelta", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == packDeltaNode || !packDelta.SaveConfig( *packDeltaNode ) )
            return false;
    }

    CORE::CDataNode* componentList = domRootNode.AddChild( "components", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == componentList )
        return false;
    for ( size_t c=0; c<components.size(); ++c )
    {
        CORE::CDataNode* componentNode = componentList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == componentNode )
            return false;
        componentNode->SetAttribute( "name", components[ c ].name );
        componentNode->SetAttribute( "ownership", components[ c ].ownership );
        componentNode->SetAttribute( "optional", components[ c ].optional ? "true" : "false" );
        if ( !componentNode->SetValuesOfChildByName( "include", components[ c ].includes ) )
            return false;
    }

    CReleaseDocumentRules::WriteUInt64( domRootNode, "zlibBelowBytes", zlibBelowBytes );
    CORE::CString::StringVector deny( zlibDenyExtensions.begin(), zlibDenyExtensions.end() );
    if ( !domRootNode.SetValuesOfChildByName( "zlibDenyExtensions", deny ) )
        return false;
    CReleaseDocumentRules::WriteUInt64( domRootNode, "treeSidecarFromBytes", treeSidecarFromBytes );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "readChunkBytes", readChunkBytes );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "leavesPerTask", leavesPerTask );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "maxFilesInFlight", maxFilesInFlight );
    domRootNode.SetAttribute( "cpuThreadPool", cpuThreadPoolName );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "cpuThreads", cpuThreads );
    domRootNode.SetAttribute( "jobThreadPool", jobThreadPoolName );
    domRootNode.SetAttribute( "documentCodec", documentCodec );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePublisherSettings::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                        const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CReleasePublisherSettings read( *this );
    ReadOptionalString( domRootNode, "sourcePath", read.sourcePath );
    ReadOptionalString( domRootNode, "repositoryPath", read.repositoryPath );
    ReadOptionalString( domRootNode, "product", read.product );
    ReadOptionalString( domRootNode, "channel", read.channel );
    ReadOptionalString( domRootNode, "version", read.version );
    ReadOptionalString( domRootNode, "minimumEngineVersion", read.minimumEngineVersion );
    ReadOptionalString( domRootNode, "cpuThreadPool", read.cpuThreadPoolName );
    ReadOptionalString( domRootNode, "jobThreadPool", read.jobThreadPoolName );
    ReadOptionalString( domRootNode, "documentCodec", read.documentCodec );
    if ( !CReleaseDocumentRules::ReadUInt64( domRootNode, "sequence", false, read.sequence, read.sequence )                           ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "createdUtc", false, read.createdUtc, read.createdUtc )                     ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "expiresUtc", false, read.expiresUtc, read.expiresUtc )                     ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "zlibBelowBytes", false, read.zlibBelowBytes, read.zlibBelowBytes )         ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "treeSidecarFromBytes", false, read.treeSidecarFromBytes, read.treeSidecarFromBytes ) ||
         !ReadUInt32( domRootNode, "readChunkBytes", read.readChunkBytes )                                                            ||
         !ReadUInt32( domRootNode, "leavesPerTask", read.leavesPerTask )                                                              ||
         !ReadUInt32( domRootNode, "maxFilesInFlight", read.maxFilesInFlight )                                                        ||
         !ReadUInt32( domRootNode, "cpuThreads", read.cpuThreads )                                                                    ||
         !ReadUInt32( domRootNode, "maxLinkDepth", read.maxLinkDepth )                                                                ||
         !CReleaseDocumentRules::ReadBool( domRootNode, "caseSensitiveRules", read.caseSensitiveRules, read.caseSensitiveRules )      )
        return false;

    ReadOptionalStringList( domRootNode, "include", read.includes );
    ReadOptionalStringList( domRootNode, "exclude", read.excludes );

    if ( GUCEF_NULL != domRootNode.FindChild( "symlinks" ) || GUCEF_NULL != domRootNode.GetAttribute( "symlinks" ) )
    {
        if ( !SymlinkPolicyFromString( CReleaseDocumentRules::ReadString( domRootNode, "symlinks" ), read.symlinkPolicy ) )
            return false;
    }

    const CORE::CDataNode* packDeltaNode = domRootNode.FindChild( "packDelta" );
    if ( GUCEF_NULL != packDeltaNode && !read.packDelta.LoadConfig( *packDeltaNode ) )
        return false;

    CORE::CString::StringVector deny;
    if ( domRootNode.GetStringListByName( "zlibDenyExtensions", deny, ',' ) )
    {
        read.zlibDenyExtensions.clear();
        for ( size_t i=0; i<deny.size(); ++i )
            read.zlibDenyExtensions.insert( deny[ i ].Lowercase() );
    }

    const CORE::CDataNode* platformList = domRootNode.FindChild( "platforms" );
    if ( GUCEF_NULL != platformList )
    {
        read.platforms.clear();
        CORE::CDataNode::const_iterator i = platformList->ConstBegin();
        while ( i != platformList->ConstEnd() )
        {
            const CORE::CDataNode* platformNode = (*i);
            read.platforms.push_back( CReleaseManifest::SPlatform( CReleaseDocumentRules::ReadString( *platformNode, "os" ),
                                                                   CReleaseDocumentRules::ReadString( *platformNode, "arch" ) ) );
            ++i;
        }
    }

    const CORE::CDataNode* componentList = domRootNode.FindChild( "components" );
    if ( GUCEF_NULL != componentList )
    {
        read.components.clear();
        CORE::CDataNode::const_iterator i = componentList->ConstBegin();
        while ( i != componentList->ConstEnd() )
        {
            const CORE::CDataNode* componentNode = (*i);
            SComponentRule rule;
            rule.name = CReleaseDocumentRules::ReadString( *componentNode, "name" );
            ReadOptionalString( *componentNode, "ownership", rule.ownership );
            if ( !CReleaseDocumentRules::ReadBool( *componentNode, "optional", false, rule.optional ) )
                return false;
            ReadOptionalStringList( *componentNode, "include", rule.includes );
            read.components.push_back( rule );
            ++i;
        }
    }

    *this = read;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CReleasePublisherSettings::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CReleasePublisherSettings( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CReleasePublisherSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CReleasePublisherSettings";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
