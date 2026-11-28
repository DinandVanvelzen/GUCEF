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

#include "gucefPATCHER_CReleaseFileEntry.h"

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

const CORE::CString CReleaseFileEntry::EncodingIdentity = "identity";
const CORE::CString CReleaseFileEntry::EncodingZlib = "zlib";
const UInt32 CReleaseFileEntry::MaxAttributes;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleaseFileEntry::CReleaseFileEntry( void )
    : CORE::CIDataNodeSerializable()
    , path()
    , size( 0 )
    , sha256()
    , merkleRoot()
    , blob()
    , encoding( EncodingIdentity )
    , storedSize( 0 )
    , executable( false )
    , attributes()
    , btv2Root()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseFileEntry::CReleaseFileEntry( const CReleaseFileEntry& src )
    : CORE::CIDataNodeSerializable( src )
    , path( src.path )
    , size( src.size )
    , sha256( src.sha256 )
    , merkleRoot( src.merkleRoot )
    , blob( src.blob )
    , encoding( src.encoding )
    , storedSize( src.storedSize )
    , executable( src.executable )
    , attributes( src.attributes )
    , btv2Root( src.btv2Root )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseFileEntry::~CReleaseFileEntry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseFileEntry&
CReleaseFileEntry::operator=( const CReleaseFileEntry& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        path = src.path;
        size = src.size;
        sha256 = src.sha256;
        merkleRoot = src.merkleRoot;
        blob = src.blob;
        encoding = src.encoding;
        storedSize = src.storedSize;
        executable = src.executable;
        attributes = src.attributes;
        btv2Root = src.btv2Root;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseFileEntry::operator==( const CReleaseFileEntry& other ) const
{GUCEF_TRACE;

    return path == other.path                 &&
           size == other.size                 &&
           sha256 == other.sha256             &&
           merkleRoot == other.merkleRoot     &&
           blob == other.blob                 &&
           encoding == other.encoding         &&
           storedSize == other.storedSize     &&
           executable == other.executable     &&
           attributes == other.attributes     &&
           btv2Root == other.btv2Root;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseFileEntry::operator!=( const CReleaseFileEntry& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseFileEntry::HasSameAttributes( bool otherExecutable, const CORE::CString::StringMap& otherAttributes ) const
{GUCEF_TRACE;

    return executable == otherExecutable && attributes == otherAttributes;
}

/*-------------------------------------------------------------------------*/

void
CReleaseFileEntry::Validate( CReleaseValidationReport& report ) const
{GUCEF_TRACE;

    Validate( report, CReleaseDocumentRules::SLimits() );
}

/*-------------------------------------------------------------------------*/

void
CReleaseFileEntry::Validate( CReleaseValidationReport& report, const CReleaseDocumentRules::SLimits& limits ) const
{GUCEF_TRACE;

    CReleaseValidationReport::TIssueCode pathIssue = CReleaseDocumentRules::CheckRelativePath( path );
    if ( CReleaseValidationReport::ISSUE_NONE != pathIssue )
    {
        report.Add( pathIssue, path );
        return;
    }
    if ( !CReleaseDocumentRules::IsPortablePath( path ) )
        report.Add( CReleaseValidationReport::WARNING_UNPORTABLE_NAME, path );

    if ( size > limits.maxFileSize )
        report.Add( CReleaseValidationReport::ISSUE_FILE_TOO_LARGE, path );
    if ( !CORE::IsLowerHexDigest( sha256, CReleaseDocumentRules::DigestHexDigits ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_DIGEST, path );
    else
    if ( 0 == size && CReleaseDocumentRules::EmptySha256Hex != sha256 )
        report.Add( CReleaseValidationReport::ISSUE_EMPTY_FILE_DIGEST, path );
    if ( !CORE::IsLowerHexDigest( merkleRoot, CReleaseDocumentRules::DigestHexDigits ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_MERKLE_ROOT, path );
    if ( !CORE::IsLowerHexDigest( blob, CReleaseDocumentRules::DigestHexDigits ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_BLOB, path );
    else
    if ( blob != sha256 )
        report.Add( CReleaseValidationReport::ISSUE_BLOB_DIGEST_MISMATCH, path );
    if ( !btv2Root.IsNULLOrEmpty() && !CORE::IsLowerHexDigest( btv2Root, CReleaseDocumentRules::DigestHexDigits ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_BTV2_ROOT, path );

    if ( EncodingIdentity == encoding )
    {
        if ( storedSize != size )
            report.Add( CReleaseValidationReport::ISSUE_STORED_SIZE_MISMATCH, path, "identity blobs are the file" );
    }
    else
    if ( EncodingZlib == encoding )
    {
        // a zlib stream has a header and a checksum, also for no bytes
        if ( 0 == storedSize || storedSize > limits.maxFileSize )
            report.Add( CReleaseValidationReport::ISSUE_STORED_SIZE_MISMATCH, path, "a zlib blob is never empty" );
    }
    else
    {
        report.Add( CReleaseValidationReport::ISSUE_UNKNOWN_ENCODING, path, encoding );
    }

    if ( !CReleaseDocumentRules::AreValidAttributes( attributes, MaxAttributes ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_ATTRIBUTE, path );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseFileEntry::Serialize( CORE::CDataNode& domRootNode                        ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "path", path );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "size", size );
    domRootNode.SetAttribute( "sha256", sha256 );
    domRootNode.SetAttribute( "merkleRoot", merkleRoot );
    domRootNode.SetAttribute( "blob", blob );
    domRootNode.SetAttribute( "encoding", encoding );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "storedSize", storedSize );
    domRootNode.SetAttribute( "executable", executable );
    if ( !btv2Root.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "btv2Root", btv2Root );
    CReleaseDocumentRules::WriteStringMap( domRootNode, "attributes", attributes );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseFileEntry::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CReleaseFileEntry entry;
    entry.path = CReleaseDocumentRules::ReadString( domRootNode, "path" );
    entry.sha256 = CReleaseDocumentRules::ReadString( domRootNode, "sha256" );
    entry.merkleRoot = CReleaseDocumentRules::ReadString( domRootNode, "merkleRoot" );
    entry.blob = CReleaseDocumentRules::ReadString( domRootNode, "blob" );
    entry.encoding = CReleaseDocumentRules::ReadString( domRootNode, "encoding" );
    entry.btv2Root = CReleaseDocumentRules::ReadString( domRootNode, "btv2Root" );
    if ( !CReleaseDocumentRules::ReadUInt64( domRootNode, "size", true, 0, entry.size )             ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "storedSize", true, 0, entry.storedSize ) ||
         !CReleaseDocumentRules::ReadBool( domRootNode, "executable", false, entry.executable )     ||
         !CReleaseDocumentRules::ReadStringMap( domRootNode, "attributes", MaxAttributes, entry.attributes ) )
        return false;
    *this = entry;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CReleaseFileEntry::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CReleaseFileEntry( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CReleaseFileEntry::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CReleaseFileEntry";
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
