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

#include "gucefASSETSTORE_CAssetStorageScanReport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

struct SCount
{
    const char* name;
    UInt32 CAssetStorageScanReport::* member;
};

const SCount Counts[] =
{
    { "locations", &CAssetStorageScanReport::locations }, { "offline", &CAssetStorageScanReport::offline }, { "packs", &CAssetStorageScanReport::packs },
    { "adopted", &CAssetStorageScanReport::adopted }, { "updated", &CAssetStorageScanReport::updated }, { "unchanged", &CAssetStorageScanReport::unchanged },
    { "missing", &CAssetStorageScanReport::missing }, { "recovered", &CAssetStorageScanReport::recovered }, { "licenceChanges", &CAssetStorageScanReport::licenceChanges },
    { "settling", &CAssetStorageScanReport::settling }, { "busy", &CAssetStorageScanReport::busy }, { "notPacks", &CAssetStorageScanReport::notPacks },
    { "duplicates", &CAssetStorageScanReport::duplicates }, { "failed", &CAssetStorageScanReport::failed }, { "filesAdded", &CAssetStorageScanReport::filesAdded },
    { "filesChanged", &CAssetStorageScanReport::filesChanged }, { "filesMissing", &CAssetStorageScanReport::filesMissing },
    { "filesReturned", &CAssetStorageScanReport::filesReturned }, { "filesHashed", &CAssetStorageScanReport::filesHashed },
    { "differs", &CAssetStorageScanReport::differs }
};
const UInt32 CountOfCounts = (UInt32) ( sizeof( Counts ) / sizeof( Counts[ 0 ] ) );

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CAssetStorageScanReport::CAssetStorageScanReport( void )
    : CORE::CIDataNodeSerializable()
    , status( ASSETSTORE_STATUS_OK )
    , message()
    , locations( 0 )
    , offline( 0 )
    , packs( 0 )
    , adopted( 0 )
    , updated( 0 )
    , unchanged( 0 )
    , missing( 0 )
    , recovered( 0 )
    , licenceChanges( 0 )
    , settling( 0 )
    , busy( 0 )
    , notPacks( 0 )
    , duplicates( 0 )
    , differs( 0 )
    , failed( 0 )
    , filesAdded( 0 )
    , filesChanged( 0 )
    , filesMissing( 0 )
    , filesReturned( 0 )
    , filesHashed( 0 )
    , entries()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetStorageScanReport::~CAssetStorageScanReport()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetStorageScanReport::Add( const CORE::CString& locationId, const CORE::CString& path, const CORE::CString& packId, const CORE::CString& action,
                              const CORE::CString& text, const CORE::CString& duplicateOfPackId )
{GUCEF_TRACE;

    if ( entries.size() >= MaxEntries )
        return;
    CAssetStorageScanEntry entry;
    entry.locationId = locationId;
    entry.path = path;
    entry.packId = packId;
    entry.action = action;
    entry.message = text;
    entry.duplicateOfPackId = duplicateOfPackId;
    entries.push_back( entry );
}

/*-------------------------------------------------------------------------*/

const CAssetStorageScanEntry*
CAssetStorageScanReport::Find( const CORE::CString& path, const CORE::CString& action ) const
{GUCEF_TRACE;

    for ( size_t e=0; e<entries.size(); ++e )
        if ( ( path.IsNULLOrEmpty() || entries[ e ].path == path ) && ( action.IsNULLOrEmpty() || entries[ e ].action == action ) )
            return &entries[ e ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetStorageScanReport::ToSummaryText( void ) const
{GUCEF_TRACE;

    CORE::CString text = CORE::ToString( packs ) + " pack(s): " + CORE::ToString( adopted ) + " adopted, " + CORE::ToString( updated ) + " updated, " +
                         CORE::ToString( unchanged ) + " unchanged, " + CORE::ToString( missing ) + " missing, " + CORE::ToString( recovered ) + " recovered";
    if ( settling > 0 )
        text += ", " + CORE::ToString( settling ) + " still settling";
    if ( busy > 0 )
        text += ", " + CORE::ToString( busy ) + " busy";
    if ( duplicates > 0 )
        text += ", " + CORE::ToString( duplicates ) + " duplicate(s)";
    if ( differs > 0 )
        text += ", " + CORE::ToString( differs ) + " differing from the catalogue (not applied)";
    if ( notPacks > 0 )
        text += ", " + CORE::ToString( notPacks ) + " not a pack";
    if ( offline > 0 )
        text += ", " + CORE::ToString( offline ) + " location(s) offline";
    if ( failed > 0 )
        text += ", " + CORE::ToString( failed ) + " failed";
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScanReport::Serialize( CORE::CDataNode& domRootNode                        ,
                                    const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = domRootNode.SetAttribute( "status", CORE::CString( AssetStoreStatusToString( status ) ) );
    success = domRootNode.SetAttribute( "message", message ) && success;
    CORE::CDataNode* counts = domRootNode.AddChild( "counts", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* items = domRootNode.AddChild( "items", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == counts || GUCEF_NULL == items )
        return false;
    for ( UInt32 c=0; c<CountOfCounts; ++c )
        success = counts->SetAttribute( Counts[ c ].name, this->*( Counts[ c ].member ) ) && success;
    for ( size_t e=0; e<entries.size(); ++e )
    {
        CORE::CDataNode* item = items->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        success = GUCEF_NULL != item && entries[ e ].Serialize( *item, settings ) && success;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScanReport::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                      const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    *this = CAssetStorageScanReport();
    status = AssetStoreStatusFromString( domRootNode.GetAttributeValueOrChildValueByName( "status" ).AsString( CORE::CString::Empty, true ) );
    message = domRootNode.GetAttributeValueOrChildValueByName( "message" ).AsString( CORE::CString::Empty, true );
    const CORE::CDataNode* counts = domRootNode.FindChild( "counts" );
    if ( GUCEF_NULL != counts )
        for ( UInt32 c=0; c<CountOfCounts; ++c )
            this->*( Counts[ c ].member ) = counts->GetAttributeValueOrChildValueByName( Counts[ c ].name ).AsUInt32( 0, true );
    const CORE::CDataNode* items = domRootNode.FindChild( "items" );
    if ( GUCEF_NULL != items )
    {
        CORE::CDataNode::const_iterator i = items->ConstBegin();
        for ( ; i != items->ConstEnd(); ++i )
        {
            CAssetStorageScanEntry entry;
            if ( entry.Deserialize( *(*i), settings ) )
                entries.push_back( entry );
        }
    }
    return GUCEF_NULL != counts;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetStorageScanReport::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetStorageScanReport( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetStorageScanReport::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetStorageScanReport";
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
