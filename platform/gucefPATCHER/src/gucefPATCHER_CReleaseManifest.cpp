/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#include "gucefPATCHER_CReleaseManifest.h"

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

const CORE::CString CReleaseManifest::FormatName = "gucef-patcher-manifest-v1";

static const UInt32 MaxPlatformIdBytes = 32;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef GUCEF::map< CORE::CString, CORE::CString, CReleaseDocumentRules::SPathLess > TPathToPathMap;
typedef GUCEF::map< CORE::CString, const CReleaseFileEntry*, CReleaseDocumentRules::SPathLess > TBlobToEntryMap;

/*-------------------------------------------------------------------------*/

/** Reports the paths that are also the directory of another path: "a" and "a/b" cannot both be files */
static void
CheckFileDirectoryClashes( const CReleaseDocumentRules::TPathSet& paths, CReleaseValidationReport::TIssueCode code, CReleaseValidationReport& report )
{GUCEF_TRACE;

    CReleaseDocumentRules::TPathSet::const_iterator i = paths.begin();
    while ( i != paths.end() )
    {
        const CORE::CString& path = (*i);
        const char* chars = path.C_String();
        UInt32 length = path.ByteSize() > 0 ? path.ByteSize() - 1 : 0;
        for ( UInt32 c=0; c<length; ++c )
        {
            if ( '/' != chars[ c ] )
                continue;
            CORE::CString ancestor;
            ancestor.Set( chars, c );
            if ( paths.find( ancestor ) != paths.end() )
            {
                report.Add( code, path, ancestor );
                break;
            }
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleaseManifest::SPlatform::SPlatform( void )
    : os()
    , arch()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseManifest::SPlatform::SPlatform( const CORE::CString& platformOs, const CORE::CString& platformArch )
    : os( platformOs )
    , arch( platformArch )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CReleaseManifest::SPlatform::operator==( const SPlatform& other ) const
{GUCEF_TRACE;

    return os == other.os && arch == other.arch;
}

/*-------------------------------------------------------------------------*/

CReleaseManifest::CReleaseManifest( void )
    : CORE::CIDataNodeSerializable()
    , format( FormatName )
    , product()
    , channel()
    , sequence( 0 )
    , version()
    , createdUtc( 0 )
    , expiresUtc( 0 )
    , platforms()
    , minimumEngineVersion()
    , components()
    , hasDeclaredTotalSize( false )
    , declaredTotalSize( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseManifest::CReleaseManifest( const CReleaseManifest& src )
    : CORE::CIDataNodeSerializable( src )
    , format( src.format )
    , product( src.product )
    , channel( src.channel )
    , sequence( src.sequence )
    , version( src.version )
    , createdUtc( src.createdUtc )
    , expiresUtc( src.expiresUtc )
    , platforms( src.platforms )
    , minimumEngineVersion( src.minimumEngineVersion )
    , components( src.components )
    , hasDeclaredTotalSize( src.hasDeclaredTotalSize )
    , declaredTotalSize( src.declaredTotalSize )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseManifest::~CReleaseManifest()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseManifest&
CReleaseManifest::operator=( const CReleaseManifest& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        format = src.format;
        product = src.product;
        channel = src.channel;
        sequence = src.sequence;
        version = src.version;
        createdUtc = src.createdUtc;
        expiresUtc = src.expiresUtc;
        platforms = src.platforms;
        minimumEngineVersion = src.minimumEngineVersion;
        components = src.components;
        hasDeclaredTotalSize = src.hasDeclaredTotalSize;
        declaredTotalSize = src.declaredTotalSize;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CReleaseManifest::Validate( CReleaseValidationReport& report ) const
{GUCEF_TRACE;

    Validate( report, CReleaseDocumentRules::SLimits() );
}

/*-------------------------------------------------------------------------*/

void
CReleaseManifest::Validate( CReleaseValidationReport& report, const CReleaseDocumentRules::SLimits& limits ) const
{GUCEF_TRACE;

    if ( FormatName != format )
        report.Add( CReleaseValidationReport::ISSUE_UNKNOWN_FORMAT, "format", format );
    if ( !CReleaseDocumentRules::IsIdentifier( product ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_IDENTIFIER, "product", product );
    if ( !CReleaseDocumentRules::IsIdentifier( channel ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_IDENTIFIER, "channel", channel );
    if ( !CReleaseDocumentRules::IsDisplayText( version, CReleaseDocumentRules::MaxTextBytes, false ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_TEXT, "version" );
    if ( !CReleaseDocumentRules::IsDisplayText( minimumEngineVersion, CReleaseDocumentRules::MaxTextBytes, true ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_TEXT, "minimumEngineVersion" );
    if ( 0 == sequence )
        report.Add( CReleaseValidationReport::ISSUE_BAD_SEQUENCE, "sequence" );
    if ( 0 == createdUtc )
        report.Add( CReleaseValidationReport::ISSUE_BAD_TIMES, "createdUtc" );
    if ( 0 != expiresUtc && expiresUtc <= createdUtc )
        report.Add( CReleaseValidationReport::ISSUE_BAD_TIMES, "expiresUtc" );

    if ( platforms.size() > limits.maxPlatforms )
        report.Add( CReleaseValidationReport::ISSUE_TOO_MANY_PLATFORMS, "requires" );
    else
    {
        for ( size_t p=0; p<platforms.size(); ++p )
        {
            if ( !CReleaseDocumentRules::IsIdentifier( platforms[ p ].os, MaxPlatformIdBytes ) ||
                 ( !platforms[ p ].arch.IsNULLOrEmpty() && !CReleaseDocumentRules::IsIdentifier( platforms[ p ].arch, MaxPlatformIdBytes ) ) )
                report.Add( CReleaseValidationReport::ISSUE_BAD_IDENTIFIER, "requires", platforms[ p ].os + "/" + platforms[ p ].arch );
        }
    }

    // the stops for absurd documents come first, so nothing below spends time on one
    if ( components.size() > limits.maxComponents )
    {
        report.Add( CReleaseValidationReport::ISSUE_TOO_MANY_COMPONENTS, "components" );
        return;
    }
    UInt64 fileCount = 0;
    for ( size_t c=0; c<components.size(); ++c )
        fileCount += components[ c ].files.size();
    if ( fileCount > limits.maxFiles )
    {
        report.Add( CReleaseValidationReport::ISSUE_TOO_MANY_FILES, "components" );
        return;
    }

    CReleaseDocumentRules::TPathSet componentNames;
    CReleaseDocumentRules::TPathSet paths;
    CReleaseDocumentRules::TPathSet foldedPaths;
    TPathToPathMap foldedToPath;
    TBlobToEntryMap blobs;
    UInt64 total = 0;
    bool totalTooLarge = false;
    for ( size_t c=0; c<components.size(); ++c )
    {
        const CReleaseComponent& component = components[ c ];
        if ( !componentNames.insert( component.name ).second )
            report.Add( CReleaseValidationReport::ISSUE_DUPLICATE_COMPONENT, component.name );
        component.Validate( report, limits );

        for ( size_t f=0; f<component.files.size(); ++f )
        {
            const CReleaseFileEntry& entry = component.files[ f ];
            if ( !totalTooLarge && !CReleaseDocumentRules::AddWithLimit( total, entry.size, limits.maxTotalSize ) )
            {
                totalTooLarge = true;
                report.Add( CReleaseValidationReport::ISSUE_TOTAL_TOO_LARGE, "components" );
            }
            if ( CReleaseValidationReport::ISSUE_NONE != CReleaseDocumentRules::CheckRelativePath( entry.path ) )
                continue;   // reported by the entry

            if ( !paths.insert( entry.path ).second )
            {
                report.Add( CReleaseValidationReport::ISSUE_DUPLICATE_PATH, entry.path );
                continue;
            }
            CORE::CString folded = CReleaseDocumentRules::FoldCase( entry.path );
            TPathToPathMap::iterator collision = foldedToPath.find( folded );
            if ( collision != foldedToPath.end() )
                report.Add( CReleaseValidationReport::WARNING_CASE_COLLISION, entry.path, (*collision).second );
            else
                foldedToPath[ folded ] = entry.path;
            foldedPaths.insert( folded );

            if ( CORE::IsLowerHexDigest( entry.blob, CReleaseDocumentRules::DigestHexDigits ) )
            {
                TBlobToEntryMap::iterator b = blobs.find( entry.blob );
                if ( b == blobs.end() )
                    blobs[ entry.blob ] = &entry;
                else
                {
                    const CReleaseFileEntry& first = *(*b).second;
                    if ( first.size != entry.size || first.encoding != entry.encoding || first.storedSize != entry.storedSize || first.sha256 != entry.sha256 )
                        report.Add( CReleaseValidationReport::ISSUE_BLOB_INCONSISTENT, entry.path, first.path );
                }
            }
        }
    }

    // the delta files of the packs are blobs of the release as well: one blob has one size, encoding and stored size
    for ( size_t c=0; c<components.size(); ++c )
    {
        for ( size_t p=0; p<components[ c ].packs.size(); ++p )
        {
            const TReleasePackDeltaVector& deltas = components[ c ].packs[ p ].deltas;
            for ( size_t d=0; d<deltas.size(); ++d )
            {
                const CReleaseFileEntry& entry = deltas[ d ].file;
                if ( !CORE::IsLowerHexDigest( entry.blob, CReleaseDocumentRules::DigestHexDigits ) )
                    continue;
                TBlobToEntryMap::iterator b = blobs.find( entry.blob );
                if ( b == blobs.end() )
                    blobs[ entry.blob ] = &entry;
                else
                {
                    const CReleaseFileEntry& first = *(*b).second;
                    if ( first.size != entry.size || first.encoding != entry.encoding || first.storedSize != entry.storedSize || first.sha256 != entry.sha256 )
                        report.Add( CReleaseValidationReport::ISSUE_BLOB_INCONSISTENT, entry.path, first.path );
                }
            }
        }
    }

    CheckFileDirectoryClashes( paths, CReleaseValidationReport::ISSUE_FILE_DIRECTORY_CLASH, report );
    CheckFileDirectoryClashes( foldedPaths, CReleaseValidationReport::WARNING_CASE_COLLISION, report );

    if ( !totalTooLarge && hasDeclaredTotalSize && declaredTotalSize != total )
        report.Add( CReleaseValidationReport::ISSUE_SIZE_ROLLUP_MISMATCH, "totalSize" );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseManifest::IsValid( void ) const
{GUCEF_TRACE;

    CReleaseValidationReport report;
    Validate( report );
    return report.IsValid();
}

/*-------------------------------------------------------------------------*/

bool
CReleaseManifest::IsExpired( UInt64 nowUtc ) const
{GUCEF_TRACE;

    return 0 != expiresUtc && nowUtc >= expiresUtc;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseManifest::SupportsPlatform( const CORE::CString& os, const CORE::CString& arch ) const
{GUCEF_TRACE;

    if ( platforms.empty() )
        return true;
    for ( size_t p=0; p<platforms.size(); ++p )
    {
        if ( platforms[ p ].os == os && ( platforms[ p ].arch.IsNULLOrEmpty() || platforms[ p ].arch == arch ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CReleaseManifest::GetFileCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t c=0; c<components.size(); ++c )
        count += (UInt32) components[ c ].files.size();
    return count;
}

/*-------------------------------------------------------------------------*/

UInt64
CReleaseManifest::GetTotalSize( void ) const
{GUCEF_TRACE;

    UInt64 total = 0;
    for ( size_t c=0; c<components.size(); ++c )
    {
        if ( !CReleaseDocumentRules::AddWithLimit( total, components[ c ].GetTotalSize(), CReleaseDocumentRules::MaxTotalSize ) )
            return CReleaseDocumentRules::MaxTotalSize;
    }
    return total;
}

/*-------------------------------------------------------------------------*/

UInt64
CReleaseManifest::GetTotalStoredSize( void ) const
{GUCEF_TRACE;

    UInt64 total = 0;
    for ( size_t c=0; c<components.size(); ++c )
    {
        if ( !CReleaseDocumentRules::AddWithLimit( total, components[ c ].GetTotalStoredSize(), CReleaseDocumentRules::MaxTotalSize ) )
            return CReleaseDocumentRules::MaxTotalSize;
    }
    return total;
}

/*-------------------------------------------------------------------------*/

void
CReleaseManifest::CollectBlobEntries( TReleaseFileEntryVector& entries ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<components.size(); ++c )
    {
        for ( size_t f=0; f<components[ c ].files.size(); ++f )
            entries.push_back( components[ c ].files[ f ] );
    }
    for ( size_t c=0; c<components.size(); ++c )
    {
        for ( size_t p=0; p<components[ c ].packs.size(); ++p )
        {
            for ( size_t d=0; d<components[ c ].packs[ p ].deltas.size(); ++d )
                entries.push_back( components[ c ].packs[ p ].deltas[ d ].file );
        }
    }
}

/*-------------------------------------------------------------------------*/

const CReleaseComponent*
CReleaseManifest::FindComponent( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<components.size(); ++c )
        if ( components[ c ].name == name )
            return &components[ c ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CReleaseFileEntry*
CReleaseManifest::FindFile( const CORE::CString& path, const CReleaseComponent** component ) const
{GUCEF_TRACE;

    for ( size_t c=0; c<components.size(); ++c )
    {
        for ( size_t f=0; f<components[ c ].files.size(); ++f )
        {
            if ( components[ c ].files[ f ].path == path )
            {
                if ( GUCEF_NULL != component )
                    *component = &components[ c ];
                return &components[ c ].files[ f ];
            }
        }
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseManifest::Serialize( CORE::CDataNode& domRootNode                        ,
                             const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "format", format );
    domRootNode.SetAttribute( "product", product );
    domRootNode.SetAttribute( "channel", channel );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "sequence", sequence );
    domRootNode.SetAttribute( "version", version );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "createdUtc", createdUtc );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "expiresUtc", expiresUtc );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "totalSize", GetTotalSize() );

    CORE::CDataNode* requiresNode = domRootNode.AddChild( "requires", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == requiresNode )
        return false;
    requiresNode->SetAttribute( "minimumEngineVersion", minimumEngineVersion );
    CORE::CDataNode* platformList = requiresNode->AddChild( "platforms", GUCEF_DATATYPE_ARRAY );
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

    CORE::CDataNode* componentList = domRootNode.AddChild( "components", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == componentList )
        return false;
    for ( size_t c=0; c<components.size(); ++c )
    {
        CORE::CDataNode* componentNode = componentList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == componentNode || !components[ c ].Serialize( *componentNode, settings ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseManifest::Deserialize( const CORE::CDataNode& domRootNode                  ,
                               const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CReleaseManifest manifest;
    manifest.format = CReleaseDocumentRules::ReadString( domRootNode, "format" );
    if ( FormatName != manifest.format )
        return false;
    manifest.product = CReleaseDocumentRules::ReadString( domRootNode, "product" );
    manifest.channel = CReleaseDocumentRules::ReadString( domRootNode, "channel" );
    manifest.version = CReleaseDocumentRules::ReadString( domRootNode, "version" );
    manifest.hasDeclaredTotalSize = !domRootNode.GetAttributeValueOrChildValueByName( "totalSize" ).IsNULLOrEmpty();
    if ( !CReleaseDocumentRules::ReadUInt64( domRootNode, "sequence", true, 0, manifest.sequence )               ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "createdUtc", true, 0, manifest.createdUtc )           ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "expiresUtc", false, 0, manifest.expiresUtc )          ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "totalSize", false, 0, manifest.declaredTotalSize )    )
        return false;

    const CORE::CDataNode* requiresNode = domRootNode.FindChild( "requires" );
    if ( GUCEF_NULL != requiresNode )
    {
        manifest.minimumEngineVersion = CReleaseDocumentRules::ReadString( *requiresNode, "minimumEngineVersion" );
        const CORE::CDataNode* platformList = requiresNode->FindChild( "platforms" );
        if ( GUCEF_NULL != platformList )
        {
            if ( platformList->GetNrOfDirectChildNodes() > CReleaseDocumentRules::MaxPlatforms )
                return false;
            CORE::CDataNode::const_iterator p = platformList->ConstBegin();
            while ( p != platformList->ConstEnd() )
            {
                if ( GUCEF_NULL == (*p) )
                    return false;
                manifest.platforms.push_back( SPlatform( CReleaseDocumentRules::ReadString( *(*p), "os" ), CReleaseDocumentRules::ReadString( *(*p), "arch" ) ) );
                ++p;
            }
        }
    }

    const CORE::CDataNode* componentList = domRootNode.FindChild( "components" );
    if ( GUCEF_NULL != componentList )
    {
        if ( componentList->GetNrOfDirectChildNodes() > CReleaseDocumentRules::MaxComponents )
            return false;
        UInt64 fileCount = 0;
        CORE::CDataNode::const_iterator c = componentList->ConstBegin();
        while ( c != componentList->ConstEnd() )
        {
            CReleaseComponent component;
            if ( GUCEF_NULL == (*c) || !component.Deserialize( *(*c), settings ) )
                return false;
            fileCount += component.files.size();
            if ( fileCount > CReleaseDocumentRules::MaxFiles )
                return false;
            manifest.components.push_back( component );
            ++c;
        }
    }
    else
    if ( !domRootNode.GetAttributeValueOrChildValueByName( "components" ).IsNULLOrEmpty() )
    {
        return false;
    }
    *this = manifest;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CReleaseManifest::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CReleaseManifest( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CReleaseManifest::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CReleaseManifest";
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
