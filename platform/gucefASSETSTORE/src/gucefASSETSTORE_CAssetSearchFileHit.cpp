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
    , assetId()
    , assetName()
    , kind()
    , categoryId()
    , packId()
    , packTitle()
    , sourceId()
    , seller()
    , licenceClass()
    , locationId()
    , path()
    , name()
    , digest()
    , role()
    , vfsPath()
    , sizeBytes( 0 )
    , score( 0 )
    , available( false )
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
    success = domRootNode.SetAttribute( "assetId", assetId ) && success;
    success = domRootNode.SetAttribute( "assetName", assetName ) && success;
    success = domRootNode.SetAttribute( "kind", kind ) && success;
    success = domRootNode.SetAttribute( "categoryId", categoryId ) && success;
    success = domRootNode.SetAttribute( "packId", packId ) && success;
    success = domRootNode.SetAttribute( "packTitle", packTitle ) && success;
    success = domRootNode.SetAttribute( "sourceId", sourceId ) && success;
    success = domRootNode.SetAttribute( "seller", seller ) && success;
    success = domRootNode.SetAttribute( "licenceClass", licenceClass ) && success;
    success = domRootNode.SetAttribute( "locationId", locationId ) && success;
    success = domRootNode.SetAttribute( "path", path ) && success;
    success = domRootNode.SetAttribute( "name", name ) && success;
    success = domRootNode.SetAttribute( "digest", digest ) && success;
    success = domRootNode.SetAttribute( "role", role ) && success;
    success = domRootNode.SetAttribute( "vfsPath", vfsPath ) && success;
    success = domRootNode.SetAttribute( "sizeBytes", sizeBytes ) && success;
    success = domRootNode.SetAttribute( "score", score ) && success;
    success = domRootNode.SetAttribute( "available", available ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSearchFileHit::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                 const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    assetId = domRootNode.GetAttributeValueOrChildValueByName( "assetId" ).AsString( CORE::CString::Empty );
    assetName = domRootNode.GetAttributeValueOrChildValueByName( "assetName" ).AsString( CORE::CString::Empty );
    kind = domRootNode.GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty );
    categoryId = domRootNode.GetAttributeValueOrChildValueByName( "categoryId" ).AsString( CORE::CString::Empty );
    packId = domRootNode.GetAttributeValueOrChildValueByName( "packId" ).AsString( CORE::CString::Empty );
    packTitle = domRootNode.GetAttributeValueOrChildValueByName( "packTitle" ).AsString( CORE::CString::Empty );
    sourceId = domRootNode.GetAttributeValueOrChildValueByName( "sourceId" ).AsString( CORE::CString::Empty );
    seller = domRootNode.GetAttributeValueOrChildValueByName( "seller" ).AsString( CORE::CString::Empty );
    licenceClass = domRootNode.GetAttributeValueOrChildValueByName( "licenceClass" ).AsString( CORE::CString::Empty );
    locationId = domRootNode.GetAttributeValueOrChildValueByName( "locationId" ).AsString( CORE::CString::Empty );
    path = domRootNode.GetAttributeValueOrChildValueByName( "path" ).AsString( CORE::CString::Empty );
    name = domRootNode.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty );
    digest = domRootNode.GetAttributeValueOrChildValueByName( "digest" ).AsString( CORE::CString::Empty );
    role = domRootNode.GetAttributeValueOrChildValueByName( "role" ).AsString( CORE::CString::Empty );
    vfsPath = domRootNode.GetAttributeValueOrChildValueByName( "vfsPath" ).AsString( CORE::CString::Empty );
    sizeBytes = domRootNode.GetAttributeValueOrChildValueByName( "sizeBytes" ).AsInt64( 0, true );
    score = domRootNode.GetAttributeValueOrChildValueByName( "score" ).AsInt64( 0, true );
    available = domRootNode.GetAttributeValueOrChildValueByName( "available" ).AsBool( false, true );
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
