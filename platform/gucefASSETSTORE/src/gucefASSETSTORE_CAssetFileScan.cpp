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

#ifndef GUCEF_CORE_CDATATABLEROWCURSOR_H
#include "gucefCORE_CDataTableRowCursor.h"
#define GUCEF_CORE_CDATATABLEROWCURSOR_H
#endif /* GUCEF_CORE_CDATATABLEROWCURSOR_H ? */

#ifndef GUCEF_CORE_CDATATABLESCAN_H
#include "gucefCORE_CDataTableScan.h"
#define GUCEF_CORE_CDATATABLESCAN_H
#endif /* GUCEF_CORE_CDATATABLESCAN_H ? */

#include "gucefASSETSTORE_CAssetFileScan.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

const UInt32 CAssetFileScan::MaxIdsInQuery = 1000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The bounds of the ranges of asset ids a full read is cut in: "as" and a hexadecimal digit, open at both ends */
const char* const AssetIdBounds[] = { "as1", "as2", "as3", "as4", "as5", "as6", "as7", "as8", "as9", "asa", "asb", "asc", "asd", "ase", "asf" };
const UInt32 AssetIdBoundCount = 15;

CORE::CVariant::VariantVector
ToVariants( const CORE::CString::StringSet& values )
{GUCEF_TRACE;

    CORE::CVariant::VariantVector variants;
    for ( CORE::CString::StringSet::const_iterator i=values.begin(); i!=values.end(); ++i )
        variants.push_back( CORE::CVariant( (*i) ) );
    return variants;
}

void
ReadText( const CORE::CDataTableColumnBatch& column, UInt32 row, CORE::CString& value )
{GUCEF_TRACE;

    UInt32 length = 0;
    const char* text = column.GetVariableValue( row, length );
    if ( GUCEF_NULL == text || 0 == length )
        value.Clear();
    else
        value.Set( text, length+1 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetFileScan::Run( const CAssetCatalogue& catalogue, const CAssetFileFilter& filter, CIAssetFileVisitor& visitor )
{GUCEF_TRACE;

    CORE::CString message;
    if ( !filter.Validate( message ) )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    if ( filter.MatchesNothing() )
        return ASSETSTORE_STATUS_OK;

    CORE::CDataTableQuery query;
    query.Select( "asset_id" ).Select( "pack_id" ).Select( "path" ).Select( "size_bytes" ).Select( "digest" ).Select( "role" );
    filter.AddPredicates( query );
    if ( filter.m_limitToPacks && filter.m_packIds.size() <= MaxIdsInQuery )
        query.WhereIn( "pack_id", ToVariants( filter.m_packIds ) );
    if ( filter.m_limitToAssets && filter.m_assetIds.size() <= MaxIdsInQuery )
    {
        query.WhereIn( "asset_id", ToVariants( filter.m_assetIds ) );
        return ScanRows( catalogue, query, filter, visitor );
    }

    // in ranges of the primary key, so no backend holds the whole table as one result
    for ( UInt32 r=0; r<=AssetIdBoundCount; ++r )
    {
        CORE::CDataTableQuery range( query );
        range.WhereRange( "asset_id", r > 0 ? CORE::CVariant( CORE::CString( AssetIdBounds[ r-1 ] ) ) : CORE::CVariant::Empty, true,
                          r < AssetIdBoundCount ? CORE::CVariant( CORE::CString( AssetIdBounds[ r ] ) ) : CORE::CVariant::Empty, false );
        const TAssetStoreStatus status = ScanRows( catalogue, range, filter, visitor );
        if ( ASSETSTORE_STATUS_OK != status )
            return status;
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetFileScan::ScanRows( const CAssetCatalogue& catalogue, const CORE::CDataTableQuery& query,
                          const CAssetFileFilter& filter, CIAssetFileVisitor& visitor )
{GUCEF_TRACE;

    CORE::CDataTableScanPtr scan;
    TAssetStoreStatus status = catalogue.Scan( "asset_files", query, scan );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;

    CAssetFileRow file;
    CORE::CVariant size;
    for ( ;; )
    {
        CORE::CDataTableBatchPtr batch;
        const CORE::TDataTableStatus read = scan->NextBatch( batch );
        if ( CORE::DATATABLE_STATUS_END == read )
            return ASSETSTORE_STATUS_OK;
        if ( CORE::DATATABLE_STATUS_OK != read )
            return ASSETSTORE_STATUS_DATABASE_ERROR;
        if ( batch.IsNULL() )
            continue;
        CORE::CDataTableRowCursor cursor( batch );
        while ( CORE::DATATABLE_STATUS_OK == cursor.Next() )
        {
            // the columns in the order of the selection
            const UInt32 row = cursor.GetCurrentRow();
            ReadText( batch->GetColumn( 0 ), row, file.assetId );
            if ( filter.m_limitToAssets && filter.m_assetIds.end() == filter.m_assetIds.find( file.assetId ) )
                continue;
            ReadText( batch->GetColumn( 1 ), row, file.packId );
            if ( filter.m_limitToPacks && filter.m_packIds.end() == filter.m_packIds.find( file.packId ) )
                continue;
            ReadText( batch->GetColumn( 2 ), row, file.path );
            if ( !filter.MatchesPath( file.path ) )
                continue;
            file.sizeBytes = cursor.GetValue( 3, size, true ) && !size.IsNULL() ? size.AsInt64( 0 ) : 0;
            ReadText( batch->GetColumn( 4 ), row, file.digest );
            ReadText( batch->GetColumn( 5 ), row, file.role );
            visitor.OnAssetFile( file );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
