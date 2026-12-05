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

#include "gucefASSETSTORE_CAssetStorageScanEntry.h"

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

/*-------------------------------------------------------------------------*/

const CORE::CString CAssetStorageScanEntry::ActionAdopted = "adopted";
const CORE::CString CAssetStorageScanEntry::ActionUpdated = "updated";
const CORE::CString CAssetStorageScanEntry::ActionMissing = "missing";
const CORE::CString CAssetStorageScanEntry::ActionRecovered = "recovered";
const CORE::CString CAssetStorageScanEntry::ActionLicence = "licence";
const CORE::CString CAssetStorageScanEntry::ActionSettling = "settling";
const CORE::CString CAssetStorageScanEntry::ActionBusy = "busy";
const CORE::CString CAssetStorageScanEntry::ActionNotAPack = "notAPack";
const CORE::CString CAssetStorageScanEntry::ActionOffline = "offline";
const CORE::CString CAssetStorageScanEntry::ActionFailed = "failed";
const CORE::CString CAssetStorageScanEntry::ActionDiffers = "differs";

/*-------------------------------------------------------------------------*/

CAssetStorageScanEntry::CAssetStorageScanEntry( void )
    : CORE::CIDataNodeSerializable()
    , locationId()
    , path()
    , packId()
    , action()
    , message()
    , duplicateOfPackId()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetStorageScanEntry::~CAssetStorageScanEntry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScanEntry::Serialize( CORE::CDataNode& domRootNode                        ,
                                   const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = domRootNode.SetAttribute( "locationId", locationId );
    success = domRootNode.SetAttribute( "path", path ) && success;
    success = domRootNode.SetAttribute( "packId", packId ) && success;
    success = domRootNode.SetAttribute( "action", action ) && success;
    success = domRootNode.SetAttribute( "message", message ) && success;
    if ( !duplicateOfPackId.IsNULLOrEmpty() )
        success = domRootNode.SetAttribute( "duplicateOfPackId", duplicateOfPackId ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScanEntry::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                     const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    locationId = domRootNode.GetAttributeValueOrChildValueByName( "locationId" ).AsString( CORE::CString::Empty, true );
    path = domRootNode.GetAttributeValueOrChildValueByName( "path" ).AsString( CORE::CString::Empty, true );
    packId = domRootNode.GetAttributeValueOrChildValueByName( "packId" ).AsString( CORE::CString::Empty, true );
    action = domRootNode.GetAttributeValueOrChildValueByName( "action" ).AsString( CORE::CString::Empty, true );
    message = domRootNode.GetAttributeValueOrChildValueByName( "message" ).AsString( CORE::CString::Empty, true );
    duplicateOfPackId = domRootNode.GetAttributeValueOrChildValueByName( "duplicateOfPackId" ).AsString( CORE::CString::Empty, true );
    return !action.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetStorageScanEntry::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetStorageScanEntry( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetStorageScanEntry::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetStorageScanEntry";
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
