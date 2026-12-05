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

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#include "gucefPATCHER_CReleaseComponent.h"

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

const CORE::CString CReleaseComponent::OwnershipStore = "store";
const CORE::CString CReleaseComponent::OwnershipLauncher = "launcher";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleaseComponent::CReleaseComponent( void )
    : CORE::CIDataNodeSerializable()
    , name()
    , ownership( OwnershipLauncher )
    , optional( false )
    , files()
    , packs()
    , hasDeclaredSize( false )
    , declaredSize( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseComponent::CReleaseComponent( const CReleaseComponent& src )
    : CORE::CIDataNodeSerializable( src )
    , name( src.name )
    , ownership( src.ownership )
    , optional( src.optional )
    , files( src.files )
    , packs( src.packs )
    , hasDeclaredSize( src.hasDeclaredSize )
    , declaredSize( src.declaredSize )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseComponent::~CReleaseComponent()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseComponent&
CReleaseComponent::operator=( const CReleaseComponent& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        name = src.name;
        ownership = src.ownership;
        optional = src.optional;
        files = src.files;
        packs = src.packs;
        hasDeclaredSize = src.hasDeclaredSize;
        declaredSize = src.declaredSize;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseComponent::IsStoreOwned( void ) const
{GUCEF_TRACE;

    return OwnershipStore == ownership;
}

/*-------------------------------------------------------------------------*/

const CReleasePack*
CReleaseComponent::FindPack( const CORE::CString& target ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<packs.size(); ++i )
    {
        if ( packs[ i ].target == target )
            return &packs[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseComponent::GetTotalSize( UInt64& totalSize, UInt64 limit ) const
{GUCEF_TRACE;

    UInt64 total = 0;
    for ( size_t i=0; i<files.size(); ++i )
    {
        if ( !CReleaseDocumentRules::AddWithLimit( total, files[ i ].size, limit ) )
        {
            totalSize = limit;
            return false;
        }
    }
    totalSize = total;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CReleaseComponent::GetTotalSize( void ) const
{GUCEF_TRACE;

    UInt64 total = 0;
    GetTotalSize( total );
    return total;
}

/*-------------------------------------------------------------------------*/

UInt64
CReleaseComponent::GetTotalStoredSize( void ) const
{GUCEF_TRACE;

    UInt64 total = 0;
    for ( size_t i=0; i<files.size(); ++i )
    {
        if ( !CReleaseDocumentRules::AddWithLimit( total, files[ i ].storedSize, CReleaseDocumentRules::MaxTotalSize ) )
            return CReleaseDocumentRules::MaxTotalSize;
    }
    return total;
}

/*-------------------------------------------------------------------------*/

void
CReleaseComponent::Validate( CReleaseValidationReport& report ) const
{GUCEF_TRACE;

    Validate( report, CReleaseDocumentRules::SLimits() );
}

/*-------------------------------------------------------------------------*/

void
CReleaseComponent::Validate( CReleaseValidationReport& report, const CReleaseDocumentRules::SLimits& limits ) const
{GUCEF_TRACE;

    if ( !CReleaseDocumentRules::IsIdentifier( name ) )
        report.Add( CReleaseValidationReport::ISSUE_BAD_IDENTIFIER, name, "component name" );
    if ( OwnershipStore != ownership && OwnershipLauncher != ownership )
        report.Add( CReleaseValidationReport::ISSUE_BAD_OWNERSHIP, name, ownership );

    UInt64 total = 0;
    if ( !GetTotalSize( total, limits.maxTotalSize ) )
        report.Add( CReleaseValidationReport::ISSUE_TOTAL_TOO_LARGE, name );
    else
    if ( hasDeclaredSize && declaredSize != total )
        report.Add( CReleaseValidationReport::ISSUE_SIZE_ROLLUP_MISMATCH, name, "component size" );

    for ( size_t i=0; i<files.size(); ++i )
        files[ i ].Validate( report, limits );

    if ( packs.size() > CReleasePack::MaxPacksPerComponent )
    {
        report.Add( CReleaseValidationReport::ISSUE_TOO_MANY_PACKS, name );
        return;
    }
    for ( size_t i=0; i<packs.size(); ++i )
    {
        packs[ i ].Validate( report, files, limits );
        for ( size_t j=0; j<i; ++j )
        {
            if ( packs[ j ].target == packs[ i ].target )
                report.Add( CReleaseValidationReport::ISSUE_BAD_PACK, packs[ i ].target, "the same target twice" );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CReleaseComponent::Serialize( CORE::CDataNode& domRootNode                        ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "name", name );
    domRootNode.SetAttribute( "ownership", ownership );
    domRootNode.SetAttribute( "optional", optional );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "size", GetTotalSize() );
    CORE::CDataNode* fileList = domRootNode.AddChild( "files", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == fileList )
        return false;
    for ( size_t i=0; i<files.size(); ++i )
    {
        CORE::CDataNode* fileNode = fileList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == fileNode || !files[ i ].Serialize( *fileNode, settings ) )
            return false;
    }
    if ( !packs.empty() )
    {
        CORE::CDataNode* packList = domRootNode.AddChild( "packs", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == packList )
            return false;
        for ( size_t i=0; i<packs.size(); ++i )
        {
            CORE::CDataNode* packNode = packList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == packNode || !packs[ i ].Serialize( *packNode, settings ) )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseComponent::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CReleaseComponent component;
    component.name = CReleaseDocumentRules::ReadString( domRootNode, "name" );
    component.ownership = CReleaseDocumentRules::ReadString( domRootNode, "ownership" );
    if ( !CReleaseDocumentRules::ReadBool( domRootNode, "optional", false, component.optional ) )
        return false;
    component.hasDeclaredSize = !domRootNode.GetAttributeValueOrChildValueByName( "size" ).IsNULLOrEmpty();
    if ( !CReleaseDocumentRules::ReadUInt64( domRootNode, "size", false, 0, component.declaredSize ) )
        return false;

    const CORE::CDataNode* fileList = domRootNode.FindChild( "files" );
    if ( GUCEF_NULL != fileList )
    {
        if ( fileList->GetNrOfDirectChildNodes() > CReleaseDocumentRules::MaxFiles )
            return false;
        component.files.reserve( fileList->GetNrOfDirectChildNodes() );
        CORE::CDataNode::const_iterator i = fileList->ConstBegin();
        while ( i != fileList->ConstEnd() )
        {
            CReleaseFileEntry entry;
            if ( GUCEF_NULL == (*i) || !entry.Deserialize( *(*i), settings ) )
                return false;
            component.files.push_back( entry );
            ++i;
        }
    }
    else
    if ( !domRootNode.GetAttributeValueOrChildValueByName( "files" ).IsNULLOrEmpty() )
    {
        // a value where the list of files belongs
        return false;
    }
    const CORE::CDataNode* packList = domRootNode.FindChild( "packs" );
    if ( GUCEF_NULL != packList )
    {
        if ( packList->GetNrOfDirectChildNodes() > CReleasePack::MaxPacksPerComponent )
            return false;
        CORE::CDataNode::const_iterator i = packList->ConstBegin();
        while ( i != packList->ConstEnd() )
        {
            CReleasePack pack;
            if ( GUCEF_NULL == (*i) || !pack.Deserialize( *(*i), settings ) )
                return false;
            component.packs.push_back( pack );
            ++i;
        }
    }
    else
    if ( !domRootNode.GetAttributeValueOrChildValueByName( "packs" ).IsNULLOrEmpty() )
    {
        return false;
    }
    *this = component;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CReleaseComponent::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CReleaseComponent( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CReleaseComponent::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CReleaseComponent";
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
