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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CReleasePack.h"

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

const CORE::CString CReleasePack::KindGupPack = "guppack";
const UInt32 CReleasePack::MaxDeltas;
const UInt32 CReleasePack::MaxPacksPerComponent;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleasePack::CReleasePack( void )
    : CORE::CIDataNodeSerializable()
    , target()
    , kind( KindGupPack )
    , version()
    , required( false )
    , deltas()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePack::CReleasePack( const CReleasePack& src )
    : CORE::CIDataNodeSerializable( src )
    , target( src.target )
    , kind( src.kind )
    , version( src.version )
    , required( src.required )
    , deltas( src.deltas )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePack::~CReleasePack()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleasePack&
CReleasePack::operator=( const CReleasePack& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        target = src.target;
        kind = src.kind;
        version = src.version;
        required = src.required;
        deltas = src.deltas;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePack::operator==( const CReleasePack& other ) const
{GUCEF_TRACE;

    return target == other.target && kind == other.kind && version == other.version && required == other.required && deltas == other.deltas;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePack::IsKnownKind( const CORE::CString& kind )
{GUCEF_TRACE;

    return KindGupPack == kind;
}

/*-------------------------------------------------------------------------*/

const CReleasePackDelta*
CReleasePack::FindDelta( const CORE::CString& fromVersion, const CORE::CString& toVersion ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<deltas.size(); ++i )
    {
        if ( deltas[ i ].fromVersion == fromVersion && deltas[ i ].toVersion == toVersion )
            return &deltas[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt64
CReleasePack::GetTotalFetchBytes( void ) const
{GUCEF_TRACE;

    UInt64 total = 0;
    for ( size_t i=0; i<deltas.size(); ++i )
    {
        if ( !CReleaseDocumentRules::AddWithLimit( total, deltas[ i ].GetFetchBytes(), CReleaseDocumentRules::MaxTotalSize ) )
            return CReleaseDocumentRules::MaxTotalSize;
    }
    return total;
}

/*-------------------------------------------------------------------------*/

void
CReleasePack::Validate( CReleaseValidationReport& report, const TReleaseFileEntryVector& componentFiles, const CReleaseDocumentRules::SLimits& limits ) const
{GUCEF_TRACE;

    bool targetFound = false;
    for ( size_t f=0; f<componentFiles.size(); ++f )
    {
        if ( componentFiles[ f ].path == target )
        {
            targetFound = true;
            break;
        }
    }
    if ( !targetFound )
        report.Add( CReleaseValidationReport::ISSUE_BAD_PACK, target, "the target is not a file of the component" );
    if ( !CReleaseDocumentRules::IsIdentifier( kind ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_PACK, target, "the kind is not an identifier" );
    else
    if ( required && !IsKnownKind( kind ) )
        report.Add( CReleaseValidationReport::ISSUE_UNSUPPORTED_REQUIRED_KIND, target, kind );
    if ( !CORE::IsLowerHexDigest( version, CReleaseDocumentRules::DigestHexDigits ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_PACK, target, "the version is not a version digest" );

    if ( deltas.size() > MaxDeltas )
    {
        report.Add( CReleaseValidationReport::ISSUE_BAD_PACK_DELTA, target, "too many links" );
        return;
    }
    bool endsAtVersion = deltas.empty();
    for ( size_t i=0; i<deltas.size(); ++i )
    {
        deltas[ i ].Validate( report, limits );
        for ( size_t j=0; j<i; ++j )
        {
            if ( deltas[ j ].fromVersion == deltas[ i ].fromVersion && deltas[ j ].toVersion == deltas[ i ].toVersion )
                report.Add( CReleaseValidationReport::ISSUE_BAD_PACK_DELTA, deltas[ i ].file.path, "the same pair of versions twice" );
        }
        if ( deltas[ i ].toVersion == version )
            endsAtVersion = true;
    }
    if ( !endsAtVersion )
        report.Add( CReleaseValidationReport::ISSUE_BAD_PACK_DELTA, target, "no link leads to the version of the pack" );
}

/*-------------------------------------------------------------------------*/

bool
CReleasePack::Serialize( CORE::CDataNode& domRootNode                        ,
                         const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "target", target );
    domRootNode.SetAttribute( "kind", kind );
    domRootNode.SetAttribute( "version", version );
    domRootNode.SetAttribute( "required", required );
    CORE::CDataNode* list = domRootNode.AddChild( "deltas", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    for ( size_t i=0; i<deltas.size(); ++i )
    {
        CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !deltas[ i ].Serialize( *node, settings ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleasePack::Deserialize( const CORE::CDataNode& domRootNode                  ,
                           const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CReleasePack pack;
    pack.target = CReleaseDocumentRules::ReadString( domRootNode, "target" );
    pack.kind = CReleaseDocumentRules::ReadString( domRootNode, "kind" );
    pack.version = CReleaseDocumentRules::ReadString( domRootNode, "version" );
    if ( !CReleaseDocumentRules::ReadBool( domRootNode, "required", false, pack.required ) )
        return false;

    const CORE::CDataNode* list = domRootNode.FindChild( "deltas" );
    if ( GUCEF_NULL != list )
    {
        if ( list->GetNrOfDirectChildNodes() > MaxDeltas )
            return false;
        CORE::CDataNode::const_iterator i = list->ConstBegin();
        while ( i != list->ConstEnd() )
        {
            CReleasePackDelta delta;
            if ( GUCEF_NULL == (*i) || !delta.Deserialize( *(*i), settings ) )
                return false;
            pack.deltas.push_back( delta );
            ++i;
        }
    }
    else
    if ( !domRootNode.GetAttributeValueOrChildValueByName( "deltas" ).IsNULLOrEmpty() )
    {
        return false;
    }
    *this = pack;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CReleasePack::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CReleasePack( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CReleasePack::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CReleasePack";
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
