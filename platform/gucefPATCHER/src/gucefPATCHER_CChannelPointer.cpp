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

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#include "gucefPATCHER_CReleaseManifest.h"
#define GUCEF_PATCHER_CRELEASEMANIFEST_H
#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */

#include "gucefPATCHER_CChannelPointer.h"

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

const CORE::CString CChannelPointer::FormatName = "gucef-patcher-pointer-v1";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CChannelPointer::CChannelPointer( void )
    : CORE::CIDataNodeSerializable()
    , format( FormatName )
    , product()
    , channel()
    , sequence( 0 )
    , manifestName()
    , manifestSha256()
    , createdUtc( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CChannelPointer::CChannelPointer( const CChannelPointer& src )
    : CORE::CIDataNodeSerializable( src )
    , format( src.format )
    , product( src.product )
    , channel( src.channel )
    , sequence( src.sequence )
    , manifestName( src.manifestName )
    , manifestSha256( src.manifestSha256 )
    , createdUtc( src.createdUtc )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CChannelPointer::~CChannelPointer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CChannelPointer&
CChannelPointer::operator=( const CChannelPointer& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        format = src.format;
        product = src.product;
        channel = src.channel;
        sequence = src.sequence;
        manifestName = src.manifestName;
        manifestSha256 = src.manifestSha256;
        createdUtc = src.createdUtc;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CChannelPointer::operator==( const CChannelPointer& other ) const
{GUCEF_TRACE;

    return format == other.format                   &&
           product == other.product                 &&
           channel == other.channel                 &&
           sequence == other.sequence               &&
           manifestName == other.manifestName       &&
           manifestSha256 == other.manifestSha256   &&
           createdUtc == other.createdUtc;
}

/*-------------------------------------------------------------------------*/

void
CChannelPointer::Validate( CReleaseValidationReport& report ) const
{GUCEF_TRACE;

    if ( FormatName != format )
        report.Add( CReleaseValidationReport::ISSUE_UNKNOWN_FORMAT, "format", format );
    if ( !CReleaseDocumentRules::IsIdentifier( product ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_IDENTIFIER, "product", product );
    if ( !CReleaseDocumentRules::IsIdentifier( channel ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_IDENTIFIER, "channel", channel );
    if ( 0 == sequence )
        report.Add( CReleaseValidationReport::ISSUE_BAD_SEQUENCE, "sequence" );
    if ( 0 == createdUtc )
        report.Add( CReleaseValidationReport::ISSUE_BAD_TIMES, "createdUtc" );
    CReleaseValidationReport::TIssueCode nameIssue = CReleaseDocumentRules::CheckRelativePath( manifestName );
    if ( CReleaseValidationReport::ISSUE_NONE != nameIssue )
        report.Add( CReleaseValidationReport::ISSUE_BAD_MANIFEST_NAME, manifestName, CReleaseValidationReport::IssueCodeToString( nameIssue ) );
    if ( !CORE::IsLowerHexDigest( manifestSha256, CReleaseDocumentRules::DigestHexDigits ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_DIGEST, "manifestSha256" );
}

/*-------------------------------------------------------------------------*/

bool
CChannelPointer::IsValid( void ) const
{GUCEF_TRACE;

    CReleaseValidationReport report;
    Validate( report );
    return report.IsValid();
}

/*-------------------------------------------------------------------------*/

bool
CChannelPointer::IsConsistentWith( const CReleaseManifest& manifest, const CORE::CString& manifestBytesSha256 ) const
{GUCEF_TRACE;

    return product == manifest.product                              &&
           channel == manifest.channel                              &&
           sequence == manifest.sequence                            &&
           CORE::IsLowerHexDigest( manifestSha256, CReleaseDocumentRules::DigestHexDigits ) &&
           manifestSha256 == manifestBytesSha256;
}

/*-------------------------------------------------------------------------*/

bool
CChannelPointer::Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "format", format );
    domRootNode.SetAttribute( "product", product );
    domRootNode.SetAttribute( "channel", channel );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "sequence", sequence );
    domRootNode.SetAttribute( "manifestName", manifestName );
    domRootNode.SetAttribute( "manifestSha256", manifestSha256 );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "createdUtc", createdUtc );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChannelPointer::Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CChannelPointer pointer;
    pointer.format = CReleaseDocumentRules::ReadString( domRootNode, "format" );
    if ( FormatName != pointer.format )
        return false;
    pointer.product = CReleaseDocumentRules::ReadString( domRootNode, "product" );
    pointer.channel = CReleaseDocumentRules::ReadString( domRootNode, "channel" );
    pointer.manifestName = CReleaseDocumentRules::ReadString( domRootNode, "manifestName" );
    pointer.manifestSha256 = CReleaseDocumentRules::ReadString( domRootNode, "manifestSha256" );
    if ( !CReleaseDocumentRules::ReadUInt64( domRootNode, "sequence", true, 0, pointer.sequence )       ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "createdUtc", true, 0, pointer.createdUtc )   )
        return false;
    *this = pointer;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CChannelPointer::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CChannelPointer( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CChannelPointer::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CChannelPointer";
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
