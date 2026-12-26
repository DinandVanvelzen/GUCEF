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

#include "gucefASSETSTORE_CAssetSearchHit.h"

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

CAssetSearchHit::CAssetSearchHit( void )
    : CORE::CIDataNodeSerializable()
    , m_assetId()
    , m_packId()
    , m_name()
    , m_kind()
    , m_categoryId()
    , m_sourceId()
    , m_seller()
    , m_packTitle()
    , m_licenceClass()
    , m_locationId()
    , m_vfsPath()
    , m_available( false )
    , m_score( 0 )
    , m_sizeBytes( 0 )
    , m_ingestedAtMs( 0 )
    , m_currentRevision( 0 )
    , m_needsReview( false )
    , m_adjustedAssets( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSearchHit::~CAssetSearchHit()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetSearchHit::Clear( void )
{GUCEF_TRACE;

    *this = CAssetSearchHit();
}

/*-------------------------------------------------------------------------*/

bool
CAssetSearchHit::Serialize( CORE::CDataNode& domRootNode                        ,
                           const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = true;
    success = domRootNode.SetAttribute( "assetId", m_assetId ) && success;
    success = domRootNode.SetAttribute( "packId", m_packId ) && success;
    success = domRootNode.SetAttribute( "name", m_name ) && success;
    success = domRootNode.SetAttribute( "kind", m_kind ) && success;
    success = domRootNode.SetAttribute( "categoryId", m_categoryId ) && success;
    success = domRootNode.SetAttribute( "sourceId", m_sourceId ) && success;
    success = domRootNode.SetAttribute( "seller", m_seller ) && success;
    success = domRootNode.SetAttribute( "packTitle", m_packTitle ) && success;
    success = domRootNode.SetAttribute( "licenceClass", m_licenceClass ) && success;
    success = domRootNode.SetAttribute( "locationId", m_locationId ) && success;
    success = domRootNode.SetAttribute( "vfsPath", m_vfsPath ) && success;
    success = domRootNode.SetAttribute( "available", m_available ) && success;
    success = domRootNode.SetAttribute( "score", m_score ) && success;
    success = domRootNode.SetAttribute( "sizeBytes", m_sizeBytes ) && success;
    success = domRootNode.SetAttribute( "ingestedAtMs", m_ingestedAtMs ) && success;
    if ( m_currentRevision > 0 )
        success = domRootNode.SetAttribute( "currentRevision", m_currentRevision ) && success;
    if ( m_needsReview )
        success = domRootNode.SetAttribute( "needsReview", m_needsReview ) && success;
    if ( m_adjustedAssets > 0 )
        success = domRootNode.SetAttribute( "adjustedAssets", m_adjustedAssets ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSearchHit::Deserialize( const CORE::CDataNode& domRootNode                  ,
                             const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CAssetSearchHit defaults;
    m_assetId = domRootNode.GetAttributeValueOrChildValueByName( "assetId" ).AsString( defaults.m_assetId );
    m_packId = domRootNode.GetAttributeValueOrChildValueByName( "packId" ).AsString( defaults.m_packId );
    m_name = domRootNode.GetAttributeValueOrChildValueByName( "name" ).AsString( defaults.m_name );
    m_kind = domRootNode.GetAttributeValueOrChildValueByName( "kind" ).AsString( defaults.m_kind );
    m_categoryId = domRootNode.GetAttributeValueOrChildValueByName( "categoryId" ).AsString( defaults.m_categoryId );
    m_sourceId = domRootNode.GetAttributeValueOrChildValueByName( "sourceId" ).AsString( defaults.m_sourceId );
    m_seller = domRootNode.GetAttributeValueOrChildValueByName( "seller" ).AsString( defaults.m_seller );
    m_packTitle = domRootNode.GetAttributeValueOrChildValueByName( "packTitle" ).AsString( defaults.m_packTitle );
    m_licenceClass = domRootNode.GetAttributeValueOrChildValueByName( "licenceClass" ).AsString( defaults.m_licenceClass );
    m_locationId = domRootNode.GetAttributeValueOrChildValueByName( "locationId" ).AsString( defaults.m_locationId );
    m_vfsPath = domRootNode.GetAttributeValueOrChildValueByName( "vfsPath" ).AsString( defaults.m_vfsPath );
    m_available = domRootNode.GetAttributeValueOrChildValueByName( "available" ).AsBool( defaults.m_available, true );
    m_score = domRootNode.GetAttributeValueOrChildValueByName( "score" ).AsInt64( defaults.m_score, true );
    m_sizeBytes = domRootNode.GetAttributeValueOrChildValueByName( "sizeBytes" ).AsInt64( defaults.m_sizeBytes, true );
    m_ingestedAtMs = domRootNode.GetAttributeValueOrChildValueByName( "ingestedAtMs" ).AsInt64( defaults.m_ingestedAtMs, true );
    m_currentRevision = domRootNode.GetAttributeValueOrChildValueByName( "currentRevision" ).AsInt64( defaults.m_currentRevision, true );
    m_needsReview = domRootNode.GetAttributeValueOrChildValueByName( "needsReview" ).AsBool( defaults.m_needsReview, true );
    m_adjustedAssets = domRootNode.GetAttributeValueOrChildValueByName( "adjustedAssets" ).AsInt64( defaults.m_adjustedAssets, true );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetSearchHit::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetSearchHit( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetSearchHit::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetSearchHit";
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
