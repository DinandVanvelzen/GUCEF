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

#include "gucefASSETSTORE_CAssetSearchFileHit.h"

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

CAssetSearchFileHit::CAssetSearchFileHit( void )
    : CORE::CIDataNodeSerializable()
    , m_assetId()
    , m_assetName()
    , m_kind()
    , m_categoryId()
    , m_packId()
    , m_packTitle()
    , m_sourceId()
    , m_seller()
    , m_licenceClass()
    , m_locationId()
    , m_path()
    , m_name()
    , m_digest()
    , m_role()
    , m_vfsPath()
    , m_sizeBytes( 0 )
    , m_score( 0 )
    , m_available( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSearchFileHit::~CAssetSearchFileHit()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetSearchFileHit::Clear( void )
{GUCEF_TRACE;

    *this = CAssetSearchFileHit();
}

/*-------------------------------------------------------------------------*/

bool
CAssetSearchFileHit::Serialize( CORE::CDataNode& domRootNode                        ,
                               const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = true;
    success = domRootNode.SetAttribute( "assetId", m_assetId ) && success;
    success = domRootNode.SetAttribute( "assetName", m_assetName ) && success;
    success = domRootNode.SetAttribute( "kind", m_kind ) && success;
    success = domRootNode.SetAttribute( "categoryId", m_categoryId ) && success;
    success = domRootNode.SetAttribute( "packId", m_packId ) && success;
    success = domRootNode.SetAttribute( "packTitle", m_packTitle ) && success;
    success = domRootNode.SetAttribute( "sourceId", m_sourceId ) && success;
    success = domRootNode.SetAttribute( "seller", m_seller ) && success;
    success = domRootNode.SetAttribute( "licenceClass", m_licenceClass ) && success;
    success = domRootNode.SetAttribute( "locationId", m_locationId ) && success;
    success = domRootNode.SetAttribute( "path", m_path ) && success;
    success = domRootNode.SetAttribute( "name", m_name ) && success;
    success = domRootNode.SetAttribute( "digest", m_digest ) && success;
    success = domRootNode.SetAttribute( "role", m_role ) && success;
    success = domRootNode.SetAttribute( "vfsPath", m_vfsPath ) && success;
    success = domRootNode.SetAttribute( "sizeBytes", m_sizeBytes ) && success;
    success = domRootNode.SetAttribute( "score", m_score ) && success;
    success = domRootNode.SetAttribute( "available", m_available ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSearchFileHit::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                 const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_assetId = domRootNode.GetAttributeValueOrChildValueByName( "assetId" ).AsString( CORE::CString::Empty );
    m_assetName = domRootNode.GetAttributeValueOrChildValueByName( "assetName" ).AsString( CORE::CString::Empty );
    m_kind = domRootNode.GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty );
    m_categoryId = domRootNode.GetAttributeValueOrChildValueByName( "categoryId" ).AsString( CORE::CString::Empty );
    m_packId = domRootNode.GetAttributeValueOrChildValueByName( "packId" ).AsString( CORE::CString::Empty );
    m_packTitle = domRootNode.GetAttributeValueOrChildValueByName( "packTitle" ).AsString( CORE::CString::Empty );
    m_sourceId = domRootNode.GetAttributeValueOrChildValueByName( "sourceId" ).AsString( CORE::CString::Empty );
    m_seller = domRootNode.GetAttributeValueOrChildValueByName( "seller" ).AsString( CORE::CString::Empty );
    m_licenceClass = domRootNode.GetAttributeValueOrChildValueByName( "licenceClass" ).AsString( CORE::CString::Empty );
    m_locationId = domRootNode.GetAttributeValueOrChildValueByName( "locationId" ).AsString( CORE::CString::Empty );
    m_path = domRootNode.GetAttributeValueOrChildValueByName( "path" ).AsString( CORE::CString::Empty );
    m_name = domRootNode.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty );
    m_digest = domRootNode.GetAttributeValueOrChildValueByName( "digest" ).AsString( CORE::CString::Empty );
    m_role = domRootNode.GetAttributeValueOrChildValueByName( "role" ).AsString( CORE::CString::Empty );
    m_vfsPath = domRootNode.GetAttributeValueOrChildValueByName( "vfsPath" ).AsString( CORE::CString::Empty );
    m_sizeBytes = domRootNode.GetAttributeValueOrChildValueByName( "sizeBytes" ).AsInt64( 0, true );
    m_score = domRootNode.GetAttributeValueOrChildValueByName( "score" ).AsInt64( 0, true );
    m_available = domRootNode.GetAttributeValueOrChildValueByName( "available" ).AsBool( false, true );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetSearchFileHit::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetSearchFileHit( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetSearchFileHit::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetSearchFileHit";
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
