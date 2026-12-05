/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefASSETSTORE_CAssetRevision.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetRevision::StatePending = "pending";
const CORE::CString CAssetRevision::StateCooking = "cooking";
const CORE::CString CAssetRevision::StateCurrent = "current";
const CORE::CString CAssetRevision::StateSuperseded = "superseded";
const CORE::CString CAssetRevision::StateFailed = "failed";
const CORE::CString CAssetRevision::StateNeedsReview = "needs-review";

/*-------------------------------------------------------------------------*/

CAssetRevision::CAssetRevision( void )
    : CORE::CIDataNodeSerializable()
    , assetId()
    , assetPath()
    , packId()
    , revision( 0 )
    , parentRevision( 0 )
    , setId()
    , revertsTo( -1 )
    , createdUtcMs( 0 )
    , entries()
    , state()
    , documentDigest()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetRevision::~CAssetRevision()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetRevision::Clear( void )
{GUCEF_TRACE;

    *this = CAssetRevision();
}

/*-------------------------------------------------------------------------*/

const CAssetRevisionEntry*
CAssetRevision::FindEntry( const CORE::CString& entryKey ) const
{GUCEF_TRACE;

    for ( size_t e=0; e<entries.size(); ++e )
        if ( entries[ e ].GetEntryKey() == entryKey )
            return &entries[ e ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt64
CAssetRevision::GetTotalBytes( void ) const
{GUCEF_TRACE;

    UInt64 total = 0;
    for ( size_t e=0; e<entries.size(); ++e )
        if ( !entries[ e ].removes )
            total += entries[ e ].sizeBytes;
    return total;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevision::HasContent( void ) const
{GUCEF_TRACE;

    if ( revision <= 0 )
        return false;
    for ( size_t e=0; e<entries.size(); ++e )
        if ( !entries[ e ].removes )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevision::Serialize( CORE::CDataNode& domRootNode                        ,
                           const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = true;
    success = domRootNode.SetAttribute( "assetId", assetId ) && success;
    success = domRootNode.SetAttribute( "assetPath", assetPath ) && success;
    success = domRootNode.SetAttribute( "packId", packId ) && success;
    success = domRootNode.SetAttribute( "revision", revision ) && success;
    success = domRootNode.SetAttribute( "parentRevision", parentRevision ) && success;
    success = domRootNode.SetAttribute( "setId", setId ) && success;
    success = domRootNode.SetAttribute( "revertsTo", revertsTo ) && success;
    success = domRootNode.SetAttribute( "createdUtcMs", createdUtcMs ) && success;
    CORE::CDataNode* entriesNode = domRootNode.AddChild( "entries", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == entriesNode )
        return false;
    for ( size_t e=0; e<entries.size(); ++e )
    {
        CORE::CDataNode* entryNode = entriesNode->AddChild( "entry", GUCEF_DATATYPE_OBJECT );
        success = GUCEF_NULL != entryNode && entries[ e ].Serialize( *entryNode, settings ) && success;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevision::Deserialize( const CORE::CDataNode& domRootNode                  ,
                             const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CAssetRevision defaults;
    assetId = domRootNode.GetAttributeValueOrChildValueByName( "assetId" ).AsString( defaults.assetId );
    assetPath = domRootNode.GetAttributeValueOrChildValueByName( "assetPath" ).AsString( defaults.assetPath );
    packId = domRootNode.GetAttributeValueOrChildValueByName( "packId" ).AsString( defaults.packId );
    revision = domRootNode.GetAttributeValueOrChildValueByName( "revision" ).AsInt64( defaults.revision, true );
    parentRevision = domRootNode.GetAttributeValueOrChildValueByName( "parentRevision" ).AsInt64( defaults.parentRevision, true );
    setId = domRootNode.GetAttributeValueOrChildValueByName( "setId" ).AsString( defaults.setId );
    revertsTo = domRootNode.GetAttributeValueOrChildValueByName( "revertsTo" ).AsInt64( defaults.revertsTo, true );
    createdUtcMs = domRootNode.GetAttributeValueOrChildValueByName( "createdUtcMs" ).AsInt64( defaults.createdUtcMs, true );
    entries.clear();
    const CORE::CDataNode* entriesNode = domRootNode.FindChild( "entries" );
    if ( GUCEF_NULL != entriesNode )
    {
        CORE::CDataNode::const_iterator i = entriesNode->ConstBegin();
        while ( i != entriesNode->ConstEnd() )
        {
            CAssetRevisionEntry entry;
            if ( entry.Deserialize( *(*i), settings ) )
                entries.push_back( entry );
            ++i;
        }
    }
    return !assetId.IsNULLOrEmpty() && revision > 0;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetRevision::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetRevision( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetRevision::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetRevision";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
