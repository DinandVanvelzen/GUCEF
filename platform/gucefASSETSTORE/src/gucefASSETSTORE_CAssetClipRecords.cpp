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

#ifndef GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#include "gucefASSETSTORE_CAssetRootedPath.h"
#define GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#endif /* GUCEF_ASSETSTORE_CASSETROOTEDPATH_H ? */

#include "gucefASSETSTORE_CAssetClipRecords.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetClipRecords::Kind = "animation-clip";
const CORE::CString CAssetClipRecords::TableName = "asset_clip_props";
const CORE::CString CAssetClipRecords::SourceRelation = "dependsOn";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
TextStat( const CAssetCatalogue::TRow& stats, const char* name )
{
    CAssetCatalogue::TRow::const_iterator s = stats.find( name );
    return s == stats.end() ? CORE::CString::Empty : (*s).second.AsString( CORE::CString::Empty, true );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CAssetClipRecords::IsClipKind( const CORE::CString& kind )
{GUCEF_TRACE;

    return Kind == kind;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetClipRecords::MakeLogicalPath( const CPackStorageLayout& layout          ,
                                    const CORE::CString& indexDocumentPath    ,
                                    const CORE::CString& resourcePath         )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !CAssetRootedPath::IsSafeRelativePath( resourcePath, false, false, problem ) )
        return CORE::CString::Empty;
    if ( layout.IsAreaLayout() )
        return CPackStorageLayout::Join( CPackStorageLayout::IntermediateArea, resourcePath );

    // the earlier layout: "<pack root>/converted/<profile>/pack-index.json"
    const CORE::CString document = indexDocumentPath.ReplaceChar( '\\', '/' );
    const CORE::CString marker = CPackStorageLayout::Join( layout.GetLegacyRoot(), "converted" ) + "/";
    const Int32 at = document.HasSubstr( marker, false );
    CORE::CString folder = "converted";
    if ( at >= 0 )
    {
        const CORE::CString below = document.CutChars( (UInt32) at + marker.Length(), true );
        const Int32 slash = below.HasChar( '/', false );
        if ( slash > 0 )
            folder = CPackStorageLayout::Join( folder, below.SubstrToIndex( (UInt32) slash, true ) );
    }
    return CPackStorageLayout::Join( folder, resourcePath );
}

/*-------------------------------------------------------------------------*/

void
CAssetClipRecords::MakePropsRow( const CORE::CString& clipId                   ,
                                 const CORE::CString& packId                   ,
                                 const CAssetCatalogue::TRow& stats            ,
                                 const CORE::CString::StringVector& tags       ,
                                 const CORE::CString& sourceAssetId            ,
                                 CAssetCatalogue::TRow& row                    )
{GUCEF_TRACE;

    row.clear();
    row[ "asset_id" ] = CORE::CVariant( clipId );
    row[ "pack_id" ] = CORE::CVariant( packId );
    CAssetCatalogue::TRow::const_iterator s = stats.find( "lengthS" );
    if ( s != stats.end() )
        row[ "length_s" ] = CORE::CVariant( (Float64) (*s).second.AsFloat64( 0.0, true ) );
    s = stats.find( "frameRate" );
    if ( s != stats.end() )
        row[ "frame_rate" ] = CORE::CVariant( (Float64) (*s).second.AsFloat64( 0.0, true ) );
    row[ "skeleton" ] = CORE::CVariant( TextStat( stats, "skeleton" ) );
    row[ "clip_space" ] = CORE::CVariant( TextStat( stats, "clipSpace" ) );
    row[ "rig_profile" ] = CORE::CVariant( TextStat( stats, "rigProfile" ) );
    row[ "tags" ] = CORE::CVariant( CAssetCatalogue::JoinLines( tags ) );
    s = stats.find( "loop" );
    row[ "loop" ] = CORE::CVariant( s != stats.end() && (*s).second.AsBool( false, true ) );
    row[ "root_motion" ] = CORE::CVariant( TextStat( stats, "rootMotion" ) );
    row[ "additive" ] = CORE::CVariant( TextStat( stats, "additive" ) );
    row[ "source_asset_id" ] = CORE::CVariant( sourceAssetId );
}

/*-------------------------------------------------------------------------*/

void
CAssetClipRecords::ApplyProps( const CAssetCatalogue::TRow& row, CAssetAnimationProps& props )
{GUCEF_TRACE;

    props.Clear();
    props.isSet = true;
    props.lengthSeconds = CAssetCatalogue::GetFloat( row, "length_s" );
    props.frameRate = CAssetCatalogue::GetFloat( row, "frame_rate" );
    props.skeleton = CAssetCatalogue::GetText( row, "skeleton" );
    props.clipSpace = CAssetCatalogue::GetText( row, "clip_space" );
    props.rigProfile = CAssetCatalogue::GetText( row, "rig_profile" );
    props.tags = CAssetCatalogue::SplitLines( CAssetCatalogue::GetText( row, "tags" ) );
    props.loop = CAssetCatalogue::GetBool( row, "loop" );
    props.rootMotion = CAssetCatalogue::GetText( row, "root_motion" );
    props.additive = CAssetCatalogue::GetText( row, "additive" );
    props.sourceAssetId = CAssetCatalogue::GetText( row, "source_asset_id" );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetClipRecords::SelectResources( const CAssetCatalogue& catalogue          ,
                                    const CORE::CString::StringSet& packIds   ,
                                    CAssetCatalogue::TRowVector& rows         )
{GUCEF_TRACE;

    rows.clear();
    if ( catalogue.GetSchemaVersion() < 4 )
        return ASSETSTORE_STATUS_OK;
    CORE::CDataTableQuery query;
    query.WhereEquals( "kind", CORE::CVariant( Kind ) );
    if ( !packIds.empty() )
    {
        CORE::CVariant::VariantVector values;
        for ( CORE::CString::StringSet::const_iterator p=packIds.begin(); p!=packIds.end(); ++p )
            values.push_back( CORE::CVariant( *p ) );
        query.WhereIn( "pack_id", values );
    }
    return catalogue.Select( "pack_resources", query, rows );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetClipRecords::GetRecord( const CAssetCatalogue& catalogue, const CORE::CString& clipId, CAssetRecord& record )
{GUCEF_TRACE;

    record = CAssetRecord();
    if ( clipId.IsNULLOrEmpty() || catalogue.GetSchemaVersion() < 4 )
        return ASSETSTORE_STATUS_NOT_FOUND;
    CORE::CDataTableQuery query;
    query.WhereEquals( "resource_id", CORE::CVariant( clipId ) );
    CAssetCatalogue::TRowVector rows;
    TAssetStoreStatus status = catalogue.Select( "pack_resources", query, rows );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    if ( rows.empty() || !IsClipKind( CAssetCatalogue::GetText( rows[ 0 ], "kind" ) ) )
        return ASSETSTORE_STATUS_NOT_FOUND;
    const CAssetCatalogue::TRow resource = rows[ 0 ];
    const CORE::CString packId = CAssetCatalogue::GetText( resource, "pack_id" );

    CORE::CDataTableQuery packQuery;
    packQuery.WhereEquals( "pack_id", CORE::CVariant( packId ) );
    status = catalogue.Select( "packs", packQuery, rows );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    if ( rows.empty() )
        return ASSETSTORE_STATUS_NOT_FOUND;
    const CPackStorageLayout layout( CAssetCatalogue::GetText( rows[ 0 ], "root_path" ) );
    CORE::CString documentPath;
    if ( ASSETSTORE_STATUS_OK == catalogue.Select( "pack_indexes", packQuery, rows ) && !rows.empty() )
        documentPath = CAssetCatalogue::GetText( rows[ 0 ], "document_path" );
    const CORE::CString path = MakeLogicalPath( layout, documentPath, CAssetCatalogue::GetText( resource, "path" ) );
    if ( path.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_NOT_FOUND;

    record.m_assetId = clipId;
    record.m_packId = packId;
    record.m_kind = Kind;
    record.m_name = CAssetCatalogue::GetText( resource, "title" );
    if ( record.m_name.IsNULLOrEmpty() )
        record.m_name = CAssetCatalogue::GetText( resource, "name" );
    record.m_originalPath = path;
    record.m_sourceFormat = CAssetCatalogue::GetText( resource, "format" );
    record.m_sizeBytes = CAssetCatalogue::GetInt( resource, "size_bytes" );
    record.m_digest = CAssetCatalogue::GetText( resource, "digest" );
    CAssetFileRecord file;
    file.path = path;
    file.sizeBytes = record.m_sizeBytes;
    file.digest = record.m_digest;
    file.role = "main";
    record.m_files.push_back( file );

    if ( catalogue.GetSchemaVersion() >= SchemaVersion )
    {
        CORE::CDataTableQuery propsQuery;
        propsQuery.WhereEquals( "asset_id", CORE::CVariant( clipId ) );
        status = catalogue.Select( TableName, propsQuery, rows );
        if ( ASSETSTORE_STATUS_OK != status )
            return status;
        if ( !rows.empty() )
            ApplyProps( rows[ 0 ], record.m_animation );
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
