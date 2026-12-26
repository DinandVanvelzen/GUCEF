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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CREDACTOR_H
#include "gucefCORE_CRedactor.h"
#define GUCEF_CORE_CREDACTOR_H
#endif /* GUCEF_CORE_CREDACTOR_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLURIS_H
#include "gucefASSETSTORE_CAssetToolUris.h"
#define GUCEF_ASSETSTORE_CASSETTOOLURIS_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLURIS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#include "gucefASSETSTORE_CAssetRootedPath.h"
#define GUCEF_ASSETSTORE_CASSETROOTEDPATH_H
#endif /* GUCEF_ASSETSTORE_CASSETROOTEDPATH_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "gucefASSETSTORE_CAssetStoreReadTool.h"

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

/** The entries of one kind (folders, files) upload_list reads of a folder at most */
const UInt32 MaxUploadListEntries = 2000;

const UInt32 RelationsPerAsset = 50;
const UInt32 IngestHistoryEntries = 10;

void
ReadRange( const CORE::CDataNode& arguments, const char* name, Int64& minimum, Int64& maximum )
{GUCEF_TRACE;

    const CORE::CDataNode* range = arguments.FindChild( name );
    if ( GUCEF_NULL == range )
        return;
    const CORE::CVariant& low = range->GetAttributeValueOrChildValueByName( "min" );
    const CORE::CVariant& high = range->GetAttributeValueOrChildValueByName( "max" );
    if ( !low.IsNULLOrEmpty() )
        minimum = (Int64) low.AsFloat64( -1.0, true );
    if ( !high.IsNULLOrEmpty() )
        maximum = (Int64) high.AsFloat64( -1.0, true );
}

void
ReadTriState( const CORE::CDataNode& arguments, const char* name, Int64& value )
{GUCEF_TRACE;

    const CORE::CVariant& flag = arguments.GetAttributeValueOrChildValueByName( name );
    if ( !flag.IsNULLOrEmpty() )
        value = flag.AsBool( false, true ) ? 1 : 0;
}

/** "p<page index>", or "p<page index>.<skip>" for the rest of a page that was too large to show at once */
bool
ParsePageCursor( const CORE::CString& cursor, Int64& pageIndex, UInt32& skip )
{GUCEF_TRACE;

    pageIndex = 0;
    skip = 0;
    if ( cursor.IsNULLOrEmpty() )
        return true;
    if ( cursor.Length() < 2 || 'p' != cursor[ 0 ] )
        return false;
    UInt32 dot = 0;
    for ( UInt32 i=1; i<cursor.Length(); ++i )
    {
        if ( '.' == cursor[ i ] && 0 == dot && i > 1 && i + 1 < cursor.Length() )
            dot = i;
        else
        if ( cursor[ i ] < '0' || cursor[ i ] > '9' )
            return false;
    }
    pageIndex = (Int64) CORE::StringToUInt32( cursor.SubstrToIndex( 0 == dot ? cursor.Length() : dot, true ).CutChars( 1, true ) );
    if ( 0 != dot )
        skip = CORE::StringToUInt32( cursor.CutChars( dot + 1, true ) );
    return true;
}

/** The cursor of what follows a page of which the entries [skip, skip + shown) of its 'onPage' were given; empty: nothing */
CORE::CString
NextPageCursor( Int64 pageIndex, UInt32 skip, UInt32 shown, UInt32 onPage, bool morePages )
{GUCEF_TRACE;

    if ( skip + shown < onPage )
        return "p" + CORE::ToString( (UInt32) pageIndex ) + "." + CORE::ToString( skip + shown );
    return morePages ? "p" + CORE::ToString( (UInt32) pageIndex + 1 ) : CORE::CString::Empty;
}

void
SetStringList( CORE::CDataNode& object, const char* name, const CORE::CString::StringSet& values )
{GUCEF_TRACE;

    CORE::CString::StringVector list( values.begin(), values.end() );
    CORE::CDataNode* node = object.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<list.size(); ++i )
        node->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( list[ i ] ) );
}

void
SetStringList( CORE::CDataNode& object, const char* name, const CORE::CString::StringVector& values )
{GUCEF_TRACE;

    CORE::CDataNode* node = object.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<values.size(); ++i )
        node->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( values[ i ] ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetStoreReadTool::CAssetStoreReadTool( CAssetToolContext& context, const CORE::CString& name )
    : CAssetToolBase( context, name )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetStoreReadTool::~CAssetStoreReadTool()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetStoreReadTool::BuildQuery( const CORE::CDataNode& arguments, CAssetSearchQuery& query )
{GUCEF_TRACE;

    query.Clear();
    query.m_text = GetStringArgument( arguments, "text" );
    GetStringSetArgument( arguments, "kinds", query.m_kinds );
    GetStringSetArgument( arguments, "categories", query.m_categories );
    GetStringSetArgument( arguments, "themes", query.m_themes );
    GetStringSetArgument( arguments, "artStyles", query.m_artStyles );
    GetStringSetArgument( arguments, "sources", query.m_sources );
    GetStringSetArgument( arguments, "sellers", query.m_sellers );
    GetStringSetArgument( arguments, "licenceClasses", query.m_licenceClasses );
    GetStringSetArgument( arguments, "requireLicenceRestrictions", query.m_requireLicenceRestrictions );
    GetStringSetArgument( arguments, "excludeLicenceRestrictions", query.m_excludeLicenceRestrictions );
    GetStringSetArgument( arguments, "formats", query.m_formats );
    GetStringSetArgument( arguments, "pbrRoles", query.m_pbrRoles );
    GetStringSetArgument( arguments, "storePackIds", query.m_packIds );
    ReadRange( arguments, "triangles", query.m_minTriangles, query.m_maxTriangles );
    ReadRange( arguments, "vertices", query.m_minVertices, query.m_maxVertices );
    ReadRange( arguments, "assetBytes", query.m_minAssetBytes, query.m_maxAssetBytes );
    ReadRange( arguments, "packBytes", query.m_minPackBytes, query.m_maxPackBytes );
    ReadRange( arguments, "textureResolution", query.m_minTextureResolution, query.m_maxTextureResolution );
    const CORE::CDataNode* seconds = arguments.FindChild( "animationSeconds" );
    if ( GUCEF_NULL != seconds )
    {
        const CORE::CVariant& low = seconds->GetAttributeValueOrChildValueByName( "min" );
        const CORE::CVariant& high = seconds->GetAttributeValueOrChildValueByName( "max" );
        if ( !low.IsNULLOrEmpty() )
            query.m_minAnimationSeconds = low.AsFloat64( -1.0, true );
        if ( !high.IsNULLOrEmpty() )
            query.m_maxAnimationSeconds = high.AsFloat64( -1.0, true );
    }
    ReadTriState( arguments, "rigged", query.m_rigged );
    ReadTriState( arguments, "animated", query.m_animated );
    ReadTriState( arguments, "hasLods", query.m_hasLods );
    ReadTriState( arguments, "hasCollision", query.m_hasCollision );
    ReadTriState( arguments, "adjusted", query.m_adjusted );
    query.m_unclassified = GetBoolArgument( arguments, "unclassified", false );
    GetStringSetArgument( arguments, "filePatterns", query.m_filePatterns );
    query.m_filePatternsOnPath = "path" == GetStringArgument( arguments, "filePatternsOn" );
    GetStringSetArgument( arguments, "fileExtensions", query.m_fileExtensions );
    ReadRange( arguments, "fileBytes", query.m_minFileBytes, query.m_maxFileBytes );
    GetStringSetArgument( arguments, "fileRoles", query.m_fileRoles );
    GetStringSetArgument( arguments, "fileDigests", query.m_fileDigests );
    const CORE::CString resultKind = GetStringArgument( arguments, "resultKind" );
    if ( !resultKind.IsNULLOrEmpty() )
        query.m_resultKind = resultKind;
    const CORE::CString sort = GetStringArgument( arguments, "sort" );
    if ( !sort.IsNULLOrEmpty() )
        query.m_sort = sort;
    query.m_withFacets = GetBoolArgument( arguments, "withFacets", true );
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreReadTool::AddLicenceSummary( const CAssetLicence& licence, const CORE::CString& storePackId, CORE::CDataNode& object )
{GUCEF_TRACE;

    CORE::CDataNode* node = object.AddChild( "licence", GUCEF_DATATYPE_OBJECT );
    node->SetAttribute( "licenceId", licence.m_licenceId );
    node->SetAttribute( "licenceClass", licence.m_licenceClass );
    node->SetAttribute( "name", licence.m_name );
    SetTextOrNull( *node, "url", CORE::CRedactor::ForUrl().RedactUrl( licence.m_url ) );
    SetStringList( *node, "restrictions", licence.m_restrictions );
    CORE::CString reason;
    const bool allowed = m_context.GetGate().IsStorePackAllowed( storePackId, reason );
    node->SetAttribute( "contentExposure", allowed ? "allowed" : "withheld" );
    SetTextOrNull( *node, "exposureReason", allowed ? CORE::CString::Empty : reason );
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetStoreReadTool::Search( const CORE::CDataNode& arguments, COM::CMcpToolResult& result, bool unclassified )
{GUCEF_TRACE;

    Int64 pageIndex = 0;
    UInt32 skip = 0;
    if ( !ParsePageCursor( GetStringArgument( arguments, "cursor" ), pageIndex, skip ) )
    {
        m_context.SetError( result, "invalid-arguments", "The cursor is not one this tool gave", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    const UInt32 limit = m_context.GetPageLimit( GetUInt32Argument( arguments, "limit", 0 ) );
    CAssetSearchResultPage page;
    TAssetStoreStatus status = ASSETSTORE_STATUS_OK;
    const CORE::CString savedSearchId = GetStringArgument( arguments, "savedSearchId" );
    if ( !unclassified && !savedSearchId.IsNULLOrEmpty() )
    {
        status = m_context.GetService().RunSavedSearch( savedSearchId, (UInt32) pageIndex, page );
    }
    else
    {
        CAssetSearchQuery query;
        if ( unclassified )
        {
            query.m_unclassified = true;
            query.m_resultKind = "pack" == GetStringArgument( arguments, "level" ) ? "packs" : "assets";
            const CORE::CString kind = GetStringArgument( arguments, "kind" );
            if ( !kind.IsNULLOrEmpty() )
                query.m_kinds.insert( kind );
            const CORE::CString storePackId = GetStringArgument( arguments, "storePackId" );
            if ( !storePackId.IsNULLOrEmpty() )
                query.m_packIds.insert( storePackId );
            query.m_withFacets = false;
        }
        else
        {
            BuildQuery( arguments, query );
        }
        query.m_pageIndex = pageIndex;
        query.m_pageSize = (Int64) limit;
        CORE::CString refusal;
        if ( !query.Validate( refusal ) )
        {
            m_context.SetError( result, "invalid-arguments", refusal, false );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        status = m_context.GetService().Search( query, page );
    }
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, CORE::CString::Empty, GUCEF_NULL );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* items = document.AddChild( "items", GUCEF_DATATYPE_ARRAY );
    CORE::CString::StringMap exposures;
    for ( size_t i=skip; i<page.m_hits.size(); ++i )
    {
        const CAssetSearchHit& hit = page.m_hits[ i ];
        CORE::CDataNode* item = items->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        SetTextOrNull( *item, "storeAssetId", hit.m_assetId );
        item->SetAttribute( "storePackId", hit.m_packId );
        item->SetAttribute( "name", hit.m_name );
        item->SetAttribute( "kind", hit.m_kind );
        SetTextOrNull( *item, "categoryId", hit.m_categoryId );
        item->SetAttribute( "packTitle", hit.m_packTitle );
        item->SetAttribute( "store", hit.m_sourceId );
        item->SetAttribute( "seller", hit.m_seller );
        item->SetAttribute( "licenceClass", hit.m_licenceClass );
        item->SetAttribute( "available", hit.m_available );
        if ( exposures.end() == exposures.find( hit.m_packId ) )
        {
            CORE::CString reason;
            exposures[ hit.m_packId ] = m_context.GetGate().IsStorePackAllowed( hit.m_packId, reason ) ? "allowed" : "withheld";
        }
        item->SetAttribute( "contentExposure", exposures[ hit.m_packId ] );
        // an asset whose current revision adjusts it; for a pack the number of its adjusted assets
        if ( hit.m_adjustedAssets > 0 )
        {
            if ( hit.m_assetId.IsNULLOrEmpty() )
                item->SetAttribute( "adjustedAssets", hit.m_adjustedAssets );
            else
                item->SetAttribute( "currentRevision", hit.m_currentRevision );
        }
        if ( unclassified )
        {
            // what a classification goes by: keywords and the categories of the store (untrusted)
            if ( !hit.m_assetId.IsNULLOrEmpty() )
            {
                CAssetRecord asset;
                if ( ASSETSTORE_STATUS_OK == m_context.GetService().GetAsset( hit.m_assetId, asset ) )
                {
                    CORE::CDataNode* keywords = item->AddChild( "keywords", GUCEF_DATATYPE_ARRAY );
                    for ( size_t k=0; k<asset.m_keywords.size() && k<32; ++k )
                        keywords->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( asset.m_keywords[ k ].keyword ) );
                }
            }
            CAssetPackRecord pack;
            if ( ASSETSTORE_STATUS_OK == m_context.GetService().GetPack( hit.m_packId, pack ) )
            {
                CORE::CDataNode* categories = item->AddChild( "sourceCategories", GUCEF_DATATYPE_ARRAY );
                for ( size_t c=0; c<pack.m_sourceCategories.size() && c<16; ++c )
                    categories->AddChild( MakeUntrusted( "store-category", pack.m_sourceCategories[ c ] ) );
                item->SetAttribute( "store", pack.m_sourceId );
            }
        }
    }
    for ( size_t i=skip; i<page.m_files.size(); ++i )
    {
        const CAssetSearchFileHit& file = page.m_files[ i ];
        CORE::CDataNode* item = items->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        item->SetAttribute( "storeAssetId", file.m_assetId );
        item->SetAttribute( "storePackId", file.m_packId );
        item->SetAttribute( "path", file.m_path );
        item->SetAttribute( "name", file.m_name );
        item->SetAttribute( "sizeBytes", file.m_sizeBytes );
        item->SetAttribute( "digest", file.m_digest );
        item->SetAttribute( "role", file.m_role );
        item->SetAttribute( "assetName", file.m_assetName );
        item->SetAttribute( "kind", file.m_kind );
        SetTextOrNull( *item, "categoryId", file.m_categoryId );
        item->SetAttribute( "packTitle", file.m_packTitle );
        item->SetAttribute( "store", file.m_sourceId );
        item->SetAttribute( "seller", file.m_seller );
        item->SetAttribute( "licenceClass", file.m_licenceClass );
        item->SetAttribute( "available", file.m_available );
        if ( exposures.end() == exposures.find( file.m_packId ) )
        {
            CORE::CString reason;
            exposures[ file.m_packId ] = m_context.GetGate().IsStorePackAllowed( file.m_packId, reason ) ? "allowed" : "withheld";
        }
        item->SetAttribute( "contentExposure", exposures[ file.m_packId ] );
    }
    document.SetAttribute( "total", page.m_total );
    if ( page.m_totalIsLowerBound )
        document.SetAttribute( "totalIsLowerBound", true );
    if ( !unclassified )
    {
        CORE::CDataNode* facets = document.AddChild( "facets", GUCEF_DATATYPE_OBJECT );
        CAssetSearchResultPage::TFacetMap::const_iterator f = page.m_facets.begin();
        while ( f != page.m_facets.end() )
        {
            CORE::CDataNode* facet = facets->AddChild( (*f).first, GUCEF_DATATYPE_OBJECT );
            CAssetSearchResultPage::TValueCountMap::const_iterator v = (*f).second.begin();
            while ( v != (*f).second.end() )
            {
                facet->SetAttribute( (*v).first, (*v).second );
                ++v;
            }
            ++f;
        }
    }
    // the cursor follows what is shown: a page that does not fit the result budget goes on where it was cut
    const UInt32 shown = m_context.FitPage( document, *items );
    const UInt64 pageSize = page.m_pageSize > 0 ? page.m_pageSize : (UInt64) limit;
    const UInt32 found = (UInt32) ( page.m_hits.size() + page.m_files.size() );
    bool morePages = ( (UInt64) pageIndex + 1 ) * pageSize < page.m_total && found > 0;
    if ( !page.m_files.empty() && ( (UInt64) pageIndex + 2 ) * pageSize > (UInt64) CAssetSearchQuery::MaxFileResultWindow )
        morePages = false;     // the next page would be refused
    SetTextOrNull( document, "nextCursor", NextPageCursor( pageIndex, skip, shown, found, morePages ) );
    SetStructured( result, document );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetStoreReadTool::Asset( const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    const CORE::CString assetId = GetStringArgument( arguments, "storeAssetId" );
    CAssetRecord asset;
    const TAssetStoreStatus status = m_context.GetService().GetAsset( assetId, asset );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, "There is no asset " + assetId + " in the store", GUCEF_NULL );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CORE::CDataNodeSerializableSettings settings;
    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    asset.Serialize( document, settings );
    document.SetAttribute( "storeAssetId", asset.m_assetId );
    document.SetAttribute( "storePackId", asset.m_packId );
    CORE::CString::StringVector tags;
    for ( size_t k=0; k<asset.m_keywords.size(); ++k )
        if ( "tag" == asset.m_keywords[ k ].field && !asset.m_keywords[ k ].original.IsNULLOrEmpty() )
            tags.push_back( asset.m_keywords[ k ].original );
    document.SetValuesOfChildByName( "tags", tags );

    CAssetRelationPage relations;
    if ( ASSETSTORE_STATUS_OK == m_context.GetService().GetRelations( assetId, CORE::CString::Empty, RelationsPerAsset, relations ) )
    {
        CORE::CDataNode* list = document.AddChild( "relations", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<relations.entries.size(); ++i )
        {
            CORE::CDataNode* relation = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            relation->SetAttribute( "from", relations.entries[ i ].fromAssetId );
            relation->SetAttribute( "kind", relations.entries[ i ].kind );
            relation->SetAttribute( "to", relations.entries[ i ].toAssetId );
        }
        document.SetAttribute( "relationsTotal", relations.total );
    }
    CAssetPackRecord pack;
    if ( ASSETSTORE_STATUS_OK == m_context.GetService().GetPack( asset.m_packId, pack ) )
    {
        CORE::CDataNode* summary = document.AddChild( "pack", GUCEF_DATATYPE_OBJECT );
        summary->SetAttribute( "storePackId", pack.m_packId );
        summary->SetAttribute( "title", pack.m_title );
        summary->SetAttribute( "seller", pack.m_seller );
        summary->SetAttribute( "store", pack.m_sourceId );
        summary->SetAttribute( "locationId", pack.m_locationId );
        AddLicenceSummary( pack.m_licence, pack.m_packId, document );
        CAssetLocationPage locations;
        bool online = false;
        if ( ASSETSTORE_STATUS_OK == m_context.GetService().GetLocations( locations ) )
            for ( size_t l=0; l<locations.entries.size(); ++l )
                if ( locations.entries[ l ].location.locationId == pack.m_locationId )
                    online = locations.entries[ l ].online;
        document.SetAttribute( "available", online );
    }
    document.SetAttribute( "renderHint", "render_sheet with { \"storeAssetId\": \"" + asset.m_assetId + "\" } where the licence allows content" );
    SetStructured( result, document );
    result.AddContent( COM::CMcpContent::ResourceLink( CAssetToolUris::ForStoreRecord( "assets", asset.m_assetId ), "asset record", "application/json" ) );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetStoreReadTool::Pack( const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    const CORE::CString packId = GetStringArgument( arguments, "storePackId" );
    CAssetPackRecord pack;
    const TAssetStoreStatus status = m_context.GetService().GetPack( packId, pack );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, "There is no pack " + packId + " in the store", GUCEF_NULL );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CORE::CDataNodeSerializableSettings settings;
    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    pack.Serialize( document, settings );
    document.SetAttribute( "storePackId", pack.m_packId );
    document.DelAttribute( "description" );
    document.AddChild( MakeUntrusted( "store-description", pack.m_description ) )->SetName( "description" );
    document.DelAttribute( "sourceUrl" );
    SetTextOrNull( document, "sourceUrl", CORE::CRedactor::ForUrl().RedactUrl( pack.m_sourceUrl ) );
    while ( document.DelChild( "sourceCategories" ) ) {}
    CORE::CDataNode* untrustedCategories = document.AddChild( "sourceCategories", GUCEF_DATATYPE_ARRAY );
    for ( size_t c=0; c<pack.m_sourceCategories.size() && c<32; ++c )
        untrustedCategories->AddChild( MakeUntrusted( "store-category", pack.m_sourceCategories[ c ] ) );
    while ( document.DelChild( "licence" ) ) {}
    AddLicenceSummary( pack.m_licence, pack.m_packId, document );

    // the assets per kind, from the first page of its assets
    CAssetRecordPage assets;
    if ( ASSETSTORE_STATUS_OK == m_context.GetService().GetAssets( packId, CORE::CString::Empty, CIAssetStoreService::MaxPageEntries, assets ) )
    {
        CORE::CDataNode* kinds = document.AddChild( "assetsPerKind", GUCEF_DATATYPE_OBJECT );
        CORE::CString::StringMap counted;
        GUCEF::map< CORE::CString, UInt32 > counts;
        for ( size_t a=0; a<assets.entries.size(); ++a )
            ++counts[ assets.entries[ a ].m_kind ];
        GUCEF::map< CORE::CString, UInt32 >::const_iterator k = counts.begin();
        while ( k != counts.end() )
        {
            kinds->SetAttribute( (*k).first.IsNULLOrEmpty() ? CORE::CString( "unknown" ) : (*k).first, (*k).second );
            ++k;
        }
        document.SetAttribute( "assetsCounted", (UInt32) assets.entries.size() );
        document.SetAttribute( "assetsTotal", assets.total );
        document.SetAttribute( "catalogueRevision", assets.revision );
    }
    CAssetIngestHistoryPage history;
    if ( ASSETSTORE_STATUS_OK == m_context.GetService().GetIngestHistory( packId, CORE::CString::Empty, IngestHistoryEntries, history ) )
    {
        CORE::CDataNode* list = document.AddChild( "ingestHistory", GUCEF_DATATYPE_ARRAY );
        for ( size_t h=0; h<history.entries.size(); ++h )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "ingestId", history.entries[ h ].ingestId );
            entry->SetAttribute( "outcome", history.entries[ h ].outcome );
            entry->SetAttribute( "step", history.entries[ h ].step );
            entry->SetAttribute( "policy", history.entries[ h ].policy );
        }
    }
    SetStructured( result, document );
    result.AddContent( COM::CMcpContent::ResourceLink( CAssetToolUris::ForStoreRecord( "packs", pack.m_packId ), "pack record", "application/json" ) );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetStoreReadTool::Licence( const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CORE::CString id = GetStringArgument( arguments, "licenceId" );
    const CORE::CString packId = GetStringArgument( arguments, "storePackId" );
    if ( id.IsNULLOrEmpty() )
        id = packId;
    if ( id.IsNULLOrEmpty() )
    {
        m_context.SetError( result, "invalid-arguments", "Give licenceId or storePackId", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CAssetLicence licence;
    const TAssetStoreStatus status = m_context.GetService().GetLicence( id, licence );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, "There is no licence " + id + " in the store", GUCEF_NULL );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "licenceId", licence.m_licenceId );
    document.SetAttribute( "licenceClass", licence.m_licenceClass );
    document.SetAttribute( "name", licence.m_name );
    SetTextOrNull( document, "url", CORE::CRedactor::ForUrl().RedactUrl( licence.m_url ) );
    SetStringList( document, "restrictions", licence.m_restrictions );
    document.AddChild( MakeUntrusted( "licence-text", licence.m_text ) )->SetName( "text" );
    SetStructured( result, document );
    if ( !licence.m_licenceId.IsNULLOrEmpty() )
        result.AddContent( COM::CMcpContent::ResourceLink( CAssetToolUris::ForStoreLicenceText( licence.m_licenceId ), "licence text", "text/plain" ) );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetStoreReadTool::Locations( COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CAssetLocationPage locations;
    const TAssetStoreStatus status = m_context.GetService().GetLocations( locations );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, CORE::CString::Empty, GUCEF_NULL );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* items = document.AddChild( "items", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<locations.entries.size(); ++i )
    {
        const CAssetLocationInfo& info = locations.entries[ i ];
        CORE::CDataNode* item = items->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        item->SetAttribute( "locationId", info.location.locationId );
        item->SetAttribute( "name", info.location.name );
        item->SetAttribute( "online", info.online );
        item->SetAttribute( "writeable", info.location.writeable );
        item->SetAttribute( "root", CORE::CRedactor::ForUrl().RedactUrl( info.location.vfsRoot ) );
    }
    document.SetAttribute( "total", (UInt32) locations.entries.size() );
    SetNull( document, "nextCursor" );
    SetStructured( result, document );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetStoreReadTool::Vocabulary( const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CAssetVocabularyInfo vocabulary;
    const TAssetStoreStatus status = m_context.GetService().GetVocabulary( vocabulary );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, CORE::CString::Empty, GUCEF_NULL );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    const CORE::CString axis = GetStringArgument( arguments, "axis" );
    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    if ( axis.IsNULLOrEmpty() || "kind" == axis )
        SetStringList( document, "kinds", vocabulary.kinds );
    if ( axis.IsNULLOrEmpty() || "category" == axis )
        SetStringList( document, "categories", vocabulary.categories );
    if ( axis.IsNULLOrEmpty() || "theme" == axis )
        SetStringList( document, "themes", vocabulary.themes );
    if ( axis.IsNULLOrEmpty() || "style" == axis )
        SetStringList( document, "styles", vocabulary.styles );
    if ( axis.IsNULLOrEmpty() )
    {
        SetStringList( document, "licenceClasses", vocabulary.licenceClasses );
        SetStringList( document, "restrictionFlags", vocabulary.restrictionFlags );
    }
    SetStructured( result, document );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetStoreReadTool::SavedSearches( const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    CAssetSavedSearchPage page;
    const TAssetStoreStatus status = m_context.GetService().GetSavedSearches( GetStringArgument( arguments, "cursor" ),
                                                                             m_context.GetPageLimit( GetUInt32Argument( arguments, "limit", 0 ) ), page );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        m_context.SetServiceError( result, status, CORE::CString::Empty, GUCEF_NULL );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    CORE::CDataNodeSerializableSettings settings;
    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* items = document.AddChild( "items", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<page.entries.size(); ++i )
    {
        CORE::CDataNode* item = items->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        item->SetAttribute( "searchId", page.entries[ i ].m_searchId );
        item->SetAttribute( "name", page.entries[ i ].m_name );
        item->SetAttribute( "owner", page.entries[ i ].m_precanned ? "seed" : "user" );
        CORE::CDataNode* query = item->AddChild( "query", GUCEF_DATATYPE_OBJECT );
        page.entries[ i ].m_query.Serialize( *query, settings );
    }
    document.SetAttribute( "total", page.total );
    SetTextOrNull( document, "nextCursor", page.nextPageToken );
    SetStructured( result, document );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetStoreReadTool::UploadList( const CORE::CDataNode& arguments, COM::CMcpToolResult& result )
{GUCEF_TRACE;

    Int64 pageIndex = 0;
    UInt32 skip = 0;
    if ( !ParsePageCursor( GetStringArgument( arguments, "cursor" ), pageIndex, skip ) )
    {
        m_context.SetError( result, "invalid-arguments", "The cursor is not one this tool gave", false );
        return COM::MCP_EXECUTE_COMPLETE;
    }
    const UInt32 limit = m_context.GetPageLimit( GetUInt32Argument( arguments, "limit", 0 ) );
    const TAssetToolRootVector& roots = m_context.GetSettings().roots;
    const CORE::CString path = GetStringArgument( arguments, "path" );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    // per entry its name (the key sorts folders first), whether it is a folder and its size
    GUCEF::map< CORE::CString, UInt64 > entries;
    GUCEF::map< CORE::CString, CORE::CString > names;
    UInt32 leftOut = 0;
    bool truncated = false;
    const CAssetToolRoot* root = GUCEF_NULL;
    CAssetRootedPath rooted;
    if ( path.IsNULLOrEmpty() )
    {
        for ( size_t r=0; r<roots.size(); ++r )
            if ( CAssetToolRoot::KindUpload == roots[ r ].kind )
                names[ roots[ r ].id ] = roots[ r ].id;
    }
    else
    {
        CORE::CString vfsPath;
        CORE::CString problem;
        if ( !CAssetRootedPath::ParseAndResolve( path, roots, CAssetToolRoot::KindUpload, rooted, root, vfsPath, problem ) || GUCEF_NULL == root ||
             !CAssetRootedPath::IsInsideRootOnDisk( *root, rooted.relativePath, problem ) )
        {
            m_context.SetError( result, "path-refused", "The path is refused: " + problem + " (the roots of the kind upload only are listed)", false );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        if ( !vfs.DirExists( vfsPath ) )
        {
            m_context.SetError( result, "not-found", "There is no folder " + path, false );
            return COM::MCP_EXECUTE_COMPLETE;
        }
        for ( UInt32 kind=0; kind<2; ++kind )
        {
            VFS::CVFS::TStringVector found;
            if ( 0 == kind )
                vfs.GetDirList( found, vfsPath, false, false, CORE::CString::EmptyStringSet, MaxUploadListEntries + 1 );
            else
                vfs.GetFileList( found, vfsPath, false, false, CORE::CString::EmptyStringSet, MaxUploadListEntries + 1 );
            truncated = truncated || found.size() > MaxUploadListEntries;
            for ( size_t f=0; f<found.size() && f<MaxUploadListEntries; ++f )
            {
                CORE::CString name = found[ f ].ReplaceChar( '\\', '/' );
                while ( name.Length() > 0 && '/' == name[ name.Length()-1 ] )
                    name = name.CutChars( 1, false );
                if ( name.IsNULLOrEmpty() || "." == name || ".." == name || name.HasChar( '/', true ) >= 0 )
                    continue;
                // what local_upload would refuse is not offered: names it cannot take and links that leave the root
                const CORE::CString relative = rooted.relativePath.IsNULLOrEmpty() ? name : rooted.relativePath + "/" + name;
                if ( !CAssetRootedPath::IsSafeRelativePath( relative, false, false, problem ) || !CAssetRootedPath::IsInsideRootOnDisk( *root, relative, problem ) )
                {
                    ++leftOut;
                    continue;
                }
                const CORE::CString key = CORE::CString( 0 == kind ? "d" : "f" ) + name;
                names[ key ] = name;
                if ( 0 != kind )
                    entries[ key ] = vfs.GetFileSize( CAssetRootedPath::JoinVfsPath( vfsPath, name ) );
            }
        }
    }

    CORE::CDataNode document( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* items = document.AddChild( "items", GUCEF_DATATYPE_ARRAY );
    const UInt64 first = (UInt64) pageIndex * (UInt64) limit + skip;
    const UInt64 last = ( (UInt64) pageIndex + 1 ) * (UInt64) limit;
    UInt64 index = 0;
    UInt32 shown = 0;
    for ( GUCEF::map< CORE::CString, CORE::CString >::const_iterator n=names.begin(); n!=names.end(); ++n, ++index )
    {
        if ( index < first || index >= last )
            continue;
        ++shown;
        CORE::CDataNode* item = items->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == root )
        {
            const CORE::CString& id = (*n).second;
            item->SetAttribute( "path", id + ":" );
            item->SetAttribute( "name", id );
            item->SetAttribute( "folder", true );
            for ( size_t r=0; r<roots.size(); ++r )
                if ( roots[ r ].id == id && CAssetToolRoot::KindUpload == roots[ r ].kind )
                    item->SetAttribute( "licenceClass", roots[ r ].licenceClass );
            continue;
        }
        const bool folder = 'd' == (*n).first[ 0 ];
        item->SetAttribute( "path", rooted.rootId + ":" + ( rooted.relativePath.IsNULLOrEmpty() ? (*n).second : rooted.relativePath + "/" + (*n).second ) );
        item->SetAttribute( "name", (*n).second );
        item->SetAttribute( "folder", folder );
        if ( !folder )
            item->SetAttribute( "bytes", entries[ (*n).first ] );
    }
    document.SetAttribute( "total", (UInt64) names.size() );
    document.SetAttribute( "truncated", truncated );
    if ( GUCEF_NULL != root )
    {
        document.SetAttribute( "licenceClass", root->licenceClass );
        if ( leftOut > 0 )
            document.SetAttribute( "leftOut", leftOut );
    }
    const UInt32 fitting = m_context.FitPage( document, *items );
    SetTextOrNull( document, "nextCursor", NextPageCursor( pageIndex, skip, fitting, skip + shown, last < (UInt64) names.size() ) );
    SetStructured( result, document );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------*/

COM::EMcpExecuteResult
CAssetStoreReadTool::Compute( COM::CMcpRequestContext& context      ,
                              const CORE::CDataNode& arguments      ,
                              COM::CMcpToolResult& result           ,
                              COM::CMcpInputRequired& inputRequired ,
                              SCallState& state                     )
{GUCEF_TRACE;

    if ( "store_search" == m_name )
        return Search( arguments, result, false );
    if ( "store_unclassified" == m_name )
        return Search( arguments, result, true );
    if ( "store_asset" == m_name )
        return Asset( arguments, result );
    if ( "store_pack" == m_name )
        return Pack( arguments, result );
    if ( "store_licence" == m_name )
        return Licence( arguments, result );
    if ( "store_locations" == m_name )
        return Locations( result );
    if ( "store_vocabulary" == m_name )
        return Vocabulary( arguments, result );
    if ( "store_saved_searches" == m_name )
        return SavedSearches( arguments, result );
    if ( "upload_list" == m_name )
        return UploadList( arguments, result );
    m_context.SetError( result, "unsupported", "unsupported: the tool " + m_name + " is not a store read tool", false );
    return COM::MCP_EXECUTE_COMPLETE;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
