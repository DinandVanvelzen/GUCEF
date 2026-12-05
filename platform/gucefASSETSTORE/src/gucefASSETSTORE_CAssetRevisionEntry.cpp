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

#include "gucefASSETSTORE_CAssetRevisionEntry.h"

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

const CORE::CString CAssetRevisionEntry::TierIntermediate = "intermediate";
const CORE::CString CAssetRevisionEntry::TierTarget = "target";
const CORE::CString CAssetRevisionEntry::OverlayApplied = "applied";
const CORE::CString CAssetRevisionEntry::OverlayNeedsReview = "needs-review";

/*-------------------------------------------------------------------------*/

CAssetRevisionEntry::CAssetRevisionEntry( void )
    : CORE::CIDataNodeSerializable()
    , kind()
    , tier()
    , targetId()
    , relativePath()
    , sha256()
    , sizeBytes( 0 )
    , removes( false )
    , cookerId()
    , cookerVersion( 0 )
    , baseDigest()
    , overlayState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetRevisionEntry::~CAssetRevisionEntry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetRevisionEntry::Clear( void )
{GUCEF_TRACE;

    *this = CAssetRevisionEntry();
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionEntry::IsTargetEntry( void ) const
{GUCEF_TRACE;

    return TierTarget == tier;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetRevisionEntry::GetEntryKey( void ) const
{GUCEF_TRACE;

    if ( IsTargetEntry() )
        return tier + "/" + targetId + "/" + relativePath;
    return tier + "/" + relativePath;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionEntry::Serialize( CORE::CDataNode& domRootNode                        ,
                                const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = true;
    success = domRootNode.SetAttribute( "kind", kind ) && success;
    success = domRootNode.SetAttribute( "tier", tier ) && success;
    success = domRootNode.SetAttribute( "targetId", targetId ) && success;
    success = domRootNode.SetAttribute( "relativePath", relativePath ) && success;
    success = domRootNode.SetAttribute( "sha256", sha256 ) && success;
    success = domRootNode.SetAttribute( "sizeBytes", sizeBytes ) && success;
    success = domRootNode.SetAttribute( "removes", removes ) && success;
    if ( IsTargetEntry() )
    {
        success = domRootNode.SetAttribute( "cookerId", cookerId ) && success;
        success = domRootNode.SetAttribute( "cookerVersion", cookerVersion ) && success;
        success = domRootNode.SetAttribute( "baseDigest", baseDigest ) && success;
        success = domRootNode.SetAttribute( "overlayState", overlayState ) && success;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetRevisionEntry::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                  const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CAssetRevisionEntry defaults;
    kind = domRootNode.GetAttributeValueOrChildValueByName( "kind" ).AsString( defaults.kind );
    tier = domRootNode.GetAttributeValueOrChildValueByName( "tier" ).AsString( defaults.tier );
    targetId = domRootNode.GetAttributeValueOrChildValueByName( "targetId" ).AsString( defaults.targetId );
    relativePath = domRootNode.GetAttributeValueOrChildValueByName( "relativePath" ).AsString( defaults.relativePath );
    sha256 = domRootNode.GetAttributeValueOrChildValueByName( "sha256" ).AsString( defaults.sha256 );
    sizeBytes = domRootNode.GetAttributeValueOrChildValueByName( "sizeBytes" ).AsUInt64( defaults.sizeBytes, true );
    removes = domRootNode.GetAttributeValueOrChildValueByName( "removes" ).AsBool( defaults.removes, true );
    cookerId = domRootNode.GetAttributeValueOrChildValueByName( "cookerId" ).AsString( defaults.cookerId );
    cookerVersion = domRootNode.GetAttributeValueOrChildValueByName( "cookerVersion" ).AsInt64( defaults.cookerVersion, true );
    baseDigest = domRootNode.GetAttributeValueOrChildValueByName( "baseDigest" ).AsString( defaults.baseDigest );
    overlayState = domRootNode.GetAttributeValueOrChildValueByName( "overlayState" ).AsString( defaults.overlayState );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetRevisionEntry::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetRevisionEntry( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetRevisionEntry::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetRevisionEntry";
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
