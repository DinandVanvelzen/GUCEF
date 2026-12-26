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

#include <algorithm>

#ifndef GUCEF_ASSETSTORE_CASSETVOCABULARY_H
#include "gucefASSETSTORE_CAssetVocabulary.h"
#define GUCEF_ASSETSTORE_CASSETVOCABULARY_H
#endif /* GUCEF_ASSETSTORE_CASSETVOCABULARY_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCLIPRECORDS_H
#include "gucefASSETSTORE_CAssetClipRecords.h"
#define GUCEF_ASSETSTORE_CASSETCLIPRECORDS_H
#endif /* GUCEF_ASSETSTORE_CASSETCLIPRECORDS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#include "gucefASSETSTORE_CAssetRevisionRecords.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETFILESCAN_H
#include "gucefASSETSTORE_CAssetFileScan.h"
#define GUCEF_ASSETSTORE_CASSETFILESCAN_H
#endif /* GUCEF_ASSETSTORE_CASSETFILESCAN_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETFILERESULTCOLLECTOR_H
#include "gucefASSETSTORE_CAssetFileResultCollector.h"
#define GUCEF_ASSETSTORE_CASSETFILERESULTCOLLECTOR_H
#endif /* GUCEF_ASSETSTORE_CASSETFILERESULTCOLLECTOR_H ? */

#include "gucefASSETSTORE_CAssetSearchEngine.h"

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

struct SScoredHit
{
    CAssetSearchHit hit;
    Int64 sortValue;
};

struct SByRelevance
{
    bool operator()( const SScoredHit& a, const SScoredHit& b ) const
    {
        if ( a.hit.m_score != b.hit.m_score )
            return a.hit.m_score > b.hit.m_score;
        if ( a.hit.m_name != b.hit.m_name )
            return a.hit.m_name < b.hit.m_name;
        return a.hit.m_assetId + a.hit.m_packId < b.hit.m_assetId + b.hit.m_packId;
    }
};

struct SByName
{
    bool operator()( const SScoredHit& a, const SScoredHit& b ) const
    {
        if ( a.hit.m_name != b.hit.m_name )
            return a.hit.m_name < b.hit.m_name;
        return a.hit.m_assetId + a.hit.m_packId < b.hit.m_assetId + b.hit.m_packId;
    }
};

struct SByValue
{
    bool operator()( const SScoredHit& a, const SScoredHit& b ) const
    {
        if ( a.sortValue != b.sortValue )
            return a.sortValue > b.sortValue;
        return SByName()( a, b );
    }
};

CORE::CVariant::VariantVector
ToVariants( const CORE::CString::StringSet& values )
{
    CORE::CVariant::VariantVector variants;
    CORE::CString::StringSet::const_iterator i = values.begin();
    while ( i != values.end() )
    {
        variants.push_back( CORE::CVariant( (*i) ) );
        ++i;
    }
    return variants;
}

void
AddRange( CORE::CDataTableQuery& query, const CORE::CString& column, Int64 low, Int64 high, bool& any )
{
    if ( low < 0 && high < 0 )
        return;
    query.WhereRange( column, low >= 0 ? CORE::CVariant( low ) : CORE::CVariant::Empty, true, high >= 0 ? CORE::CVariant( high ) : CORE::CVariant::Empty, true );
    any = true;
}

void
AddRange( CORE::CDataTableQuery& query, const CORE::CString& column, Float64 low, Float64 high, bool& any )
{
    if ( low < 0.0 && high < 0.0 )
        return;
    query.WhereRange( column, low >= 0.0 ? CORE::CVariant( low ) : CORE::CVariant::Empty, true, high >= 0.0 ? CORE::CVariant( high ) : CORE::CVariant::Empty, true );
    any = true;
}

void
AddFlag( CORE::CDataTableQuery& query, const CORE::CString& column, Int64 flag, bool& any )
{
    if ( flag < 0 )
        return;
    query.WhereEquals( column, CORE::CVariant( 0 != flag ) );
    any = true;
}

CORE::CString
JoinVfsPath( const CORE::CString& a, const CORE::CString& b )
{
    if ( a.IsNULLOrEmpty() )
        return b;
    if ( b.IsNULLOrEmpty() )
        return a;
    return a + "/" + b;
}

CORE::CString
TopLevelOf( const CORE::CString& categoryId )
{
    return categoryId.SubstrToChar( '/', true );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt64 CAssetSearchEngine::DefaultMaxCountedFileRows = 4000000;

/*-------------------------------------------------------------------------*/

CAssetSearchEngine::CAssetSearchEngine( const CAssetCatalogue& catalogue, const CAssetVocabulary& vocabulary )
    : m_catalogue( catalogue )
    , m_vocabulary( vocabulary )
    , m_maxCountedFileRows( DefaultMaxCountedFileRows )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetSearchEngine::SetMaxCountedFileRows( UInt64 maxRows )
{GUCEF_TRACE;

    m_maxCountedFileRows = maxRows;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetSearchEngine::PrefixUpperBound( const CORE::CString& prefix )
{GUCEF_TRACE;

    return prefix + "\xF4\x8F\xBF\xBF";
}

/*-------------------------------------------------------------------------*/

void
CAssetSearchEngine::Intersect( TIdSet& target, const TIdSet& other, bool& hasTarget )
{GUCEF_TRACE;

    if ( !hasTarget )
    {
        target = other;
        hasTarget = true;
        return;
    }
    TIdSet result;
    TIdSet::const_iterator i = target.begin();
    while ( i != target.end() )
    {
        if ( other.end() != other.find( (*i) ) )
            result.insert( (*i) );
        ++i;
    }
    target = result;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetSearchEngine::SelectIds( const CORE::CString& table, const CORE::CDataTableQuery& query, const CORE::CString& idColumn, TIdSet& ids ) const
{GUCEF_TRACE;

    ids.clear();
    CAssetCatalogue::TRowVector rows;
    const TAssetStoreStatus status = m_catalogue.Select( table, query, rows );
    for ( size_t r=0; r<rows.size(); ++r )
        ids.insert( CAssetCatalogue::GetText( rows[ r ], idColumn ) );
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetSearchEngine::SelectFacetObjects( const CORE::CString& facet, const CORE::CString::StringSet& values, bool all, TIdSet& objects ) const
{GUCEF_TRACE;

    objects.clear();
    if ( !all )
    {
        CORE::CDataTableQuery query;
        query.WhereEquals( "facet", CORE::CVariant( facet ) );
        query.WhereIn( "value", ToVariants( values ) );
        return SelectIds( "facets", query, "object_id", objects );
    }
    bool hasObjects = false;
    CORE::CString::StringSet::const_iterator i = values.begin();
    while ( i != values.end() )
    {
        CORE::CDataTableQuery query;
        query.WhereEquals( "facet", CORE::CVariant( facet ) );
        query.WhereEquals( "value", CORE::CVariant( (*i) ) );
        TIdSet found;
        const TAssetStoreStatus status = SelectIds( "facets", query, "object_id", found );
        if ( ASSETSTORE_STATUS_OK != status )
            return status;
        Intersect( objects, found, hasObjects );
        ++i;
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetSearchEngine::FindKeyword( const CORE::CString& word, bool prefix, TWeightMap& assetWeights, TWeightMap& packWeights, CORE::CString::StringMap& assetPacks ) const
{GUCEF_TRACE;

    CORE::CDataTableQuery query;
    if ( prefix )
        query.WhereRange( "keyword", CORE::CVariant( word ), true, CORE::CVariant( PrefixUpperBound( word ) ), false );
    else
        query.WhereEquals( "keyword", CORE::CVariant( word ) );
    CAssetCatalogue::TRowVector rows;
    const TAssetStoreStatus status = m_catalogue.Select( "keywords", query, rows );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    for ( size_t r=0; r<rows.size(); ++r )
    {
        const CORE::CString objectId = CAssetCatalogue::GetText( rows[ r ], "object_id" );
        const Int64 weight = CAssetCatalogue::GetInt( rows[ r ], "weight", 1 );
        TWeightMap& weights = CAssetCatalogue::GetText( rows[ r ], "object_type" ) == "pack" ? packWeights : assetWeights;
        TWeightMap::iterator w = weights.find( objectId );
        if ( w == weights.end() || (*w).second < weight )
            weights[ objectId ] = weight;
        if ( &weights == &assetWeights )
            assetPacks[ objectId ] = CAssetCatalogue::GetText( rows[ r ], "pack_id" );
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetSearchEngine::Search( const CAssetSearchQuery& query, const TLocationStateMap& locations, CAssetSearchResultPage& page ) const
{GUCEF_TRACE;

    page.Clear();
    CORE::CString refusal;
    if ( !query.Validate( refusal ) )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    page.m_pageIndex = query.m_pageIndex > 0 ? (UInt64) query.m_pageIndex : 0;
    page.m_pageSize = query.m_pageSize > 0 ? (UInt64) query.m_pageSize : 50;
    const bool filesMode = query.IsFileSearch();
    if ( filesMode && page.m_pageSize > (UInt64) CAssetSearchQuery::MaxFilePageSize )
        page.m_pageSize = (UInt64) CAssetSearchQuery::MaxFilePageSize;
    page.m_resultKind = filesMode ? "files" : ( query.m_resultKind.Equals( "packs", false ) ? "packs" : "assets" );
    const bool packsMode = query.m_resultKind.Equals( "packs", false );
    TAssetStoreStatus status = ASSETSTORE_STATUS_OK;

    // the keywords
    CORE::CString::StringVector words;
    m_vocabulary.GetKeywordNormalizer().NormalizeQuery( query.m_text, words );
    GUCEF::vector< TWeightMap > assetWeights( words.size() );
    GUCEF::vector< TWeightMap > packWeights( words.size() );
    CORE::CString::StringMap assetPacks;
    for ( size_t w=0; w<words.size(); ++w )
    {
        status = FindKeyword( words[ w ], query.m_prefixLastWord && w+1 == words.size(), assetWeights[ w ], packWeights[ w ], assetPacks );
        if ( ASSETSTORE_STATUS_OK != status )
            return status;
    }

    // the animation clips are resources of the pack indexes, no rows of the table assets: a search for their kind takes them in as
    // rows of their own, and every filter on assets below says which of them pass
    TRowMap clips;
    if ( query.m_kinds.end() != query.m_kinds.find( CAssetClipRecords::Kind ) )
    {
        CAssetCatalogue::TRowVector clipResources;
        if ( ASSETSTORE_STATUS_OK != ( status = CAssetClipRecords::SelectResources( m_catalogue, query.m_packIds, clipResources ) ) )
            return status;
        for ( size_t r=0; r<clipResources.size(); ++r )
        {
            const CAssetCatalogue::TRow& resource = clipResources[ r ];
            const CORE::CString id = CAssetCatalogue::GetText( resource, "resource_id" );
            CAssetCatalogue::TRow& row = clips[ id ];
            row = resource;
            row[ "asset_id" ] = CORE::CVariant( id );
            if ( !CAssetCatalogue::GetText( resource, "title" ).IsNULLOrEmpty() )
                row[ "name" ] = CORE::CVariant( CAssetCatalogue::GetText( resource, "title" ) );
        }
    }

    // the filters on assets
    TIdSet assetFilter;
    bool hasAssetFilter = false;
    {
        CORE::CDataTableQuery assetQuery;
        bool any = false;
        if ( !query.m_kinds.empty() )
        {
            assetQuery.WhereIn( "kind", ToVariants( query.m_kinds ) );
            any = true;
        }
        AddRange( assetQuery, "size_bytes", query.m_minAssetBytes, query.m_maxAssetBytes, any );
        if ( query.m_unclassified && !packsMode )
        {
            assetQuery.WhereEquals( "category_id", CORE::CVariant( CORE::CString::Empty ) );
            any = true;
        }
        if ( any )
        {
            TIdSet ids;
            if ( ASSETSTORE_STATUS_OK != ( status = SelectIds( "assets", assetQuery, "asset_id", ids ) ) )
                return status;
            if ( !( query.m_unclassified && !packsMode ) )     // clips are not classified one by one
            {
                for ( TRowMap::const_iterator c=clips.begin(); c!=clips.end(); ++c )
                {
                    const Int64 size = CAssetCatalogue::GetInt( (*c).second, "size_bytes" );
                    if ( ( query.m_minAssetBytes < 0 || size >= query.m_minAssetBytes ) && ( query.m_maxAssetBytes < 0 || size <= query.m_maxAssetBytes ) )
                        ids.insert( (*c).first );
                }
            }
            Intersect( assetFilter, ids, hasAssetFilter );
        }
    }
    if ( !query.m_categories.empty() )
    {
        TIdSet ids;
        CORE::CString::StringSet::const_iterator c = query.m_categories.begin();
        while ( c != query.m_categories.end() )
        {
            CORE::CDataTableQuery exact;
            exact.WhereEquals( "category_id", CORE::CVariant( (*c) ) );
            CORE::CDataTableQuery below;
            below.WhereRange( "category_id", CORE::CVariant( (*c) + "/" ), true, CORE::CVariant( PrefixUpperBound( (*c) + "/" ) ), false );
            TIdSet found;
            if ( ASSETSTORE_STATUS_OK != ( status = SelectIds( "assets", exact, "asset_id", found ) ) )
                return status;
            ids.insert( found.begin(), found.end() );
            if ( ASSETSTORE_STATUS_OK != ( status = SelectIds( "assets", below, "asset_id", found ) ) )
                return status;
            ids.insert( found.begin(), found.end() );
            ++c;
        }
        Intersect( assetFilter, ids, hasAssetFilter );
    }

    // the typed property families: within a family all filters, the families joined
    {
        TIdSet familyAssets;
        bool anyFamily = false;

        CORE::CDataTableQuery modelQuery;
        bool anyModel = false;
        AddRange( modelQuery, "triangles", query.m_minTriangles, query.m_maxTriangles, anyModel );
        AddRange( modelQuery, "vertices", query.m_minVertices, query.m_maxVertices, anyModel );
        AddFlag( modelQuery, "rigged", query.m_rigged, anyModel );
        AddFlag( modelQuery, "animated", query.m_animated, anyModel );
        AddFlag( modelQuery, "has_collision", query.m_hasCollision, anyModel );
        if ( query.m_hasLods >= 0 )
        {
            if ( 0 != query.m_hasLods )
                modelQuery.Where( CORE::CDataTablePredicate( "lods", CORE::DATATABLE_PREDICATE_GREATER_OR_EQUAL, CORE::CVariant( (Int64) 2 ) ) );
            else
                modelQuery.Where( CORE::CDataTablePredicate( "lods", CORE::DATATABLE_PREDICATE_LESS_OR_EQUAL, CORE::CVariant( (Int64) 1 ) ) );
            anyModel = true;
        }
        if ( anyModel )
        {
            TIdSet ids;
            if ( ASSETSTORE_STATUS_OK != ( status = SelectIds( "asset_model_props", modelQuery, "asset_id", ids ) ) )
                return status;
            familyAssets.insert( ids.begin(), ids.end() );
            anyFamily = true;
        }

        CORE::CDataTableQuery textureQuery;
        bool anyTexture = false;
        AddRange( textureQuery, "resolution", query.m_minTextureResolution, query.m_maxTextureResolution, anyTexture );
        if ( anyTexture )
        {
            TIdSet ids;
            if ( ASSETSTORE_STATUS_OK != ( status = SelectIds( "asset_texture_props", textureQuery, "asset_id", ids ) ) )
                return status;
            familyAssets.insert( ids.begin(), ids.end() );
            anyFamily = true;
        }

        CORE::CDataTableQuery animationQuery;
        bool anyAnimation = false;
        AddRange( animationQuery, "length_s", query.m_minAnimationSeconds, query.m_maxAnimationSeconds, anyAnimation );
        if ( anyAnimation )
        {
            TIdSet ids;
            if ( ASSETSTORE_STATUS_OK != ( status = SelectIds( "asset_animation_props", animationQuery, "asset_id", ids ) ) )
                return status;
            familyAssets.insert( ids.begin(), ids.end() );
            if ( !clips.empty() && m_catalogue.GetSchemaVersion() >= CAssetClipRecords::SchemaVersion )
            {
                if ( ASSETSTORE_STATUS_OK != ( status = SelectIds( CAssetClipRecords::TableName, animationQuery, "asset_id", ids ) ) )
                    return status;
                familyAssets.insert( ids.begin(), ids.end() );
            }
            anyFamily = true;
        }
        if ( anyFamily )
            Intersect( assetFilter, familyAssets, hasAssetFilter );
    }

    // the groups of the pack index: the assets that are resources of them
    if ( !query.m_groups.empty() || !query.m_subGroups.empty() )
    {
        TIdSet ids;
        if ( m_catalogue.GetSchemaVersion() >= 4 )
        {
            CORE::CDataTableQuery groupQuery;
            groupQuery.Select( "asset_id" );
            if ( !query.m_groups.empty() )
                groupQuery.WhereIn( "group_id", ToVariants( query.m_groups ) );
            if ( !query.m_subGroups.empty() )
                groupQuery.WhereIn( "sub_group", ToVariants( query.m_subGroups ) );
            if ( !query.m_packIds.empty() )
                groupQuery.WhereIn( "pack_id", ToVariants( query.m_packIds ) );
            if ( ASSETSTORE_STATUS_OK != ( status = SelectIds( "pack_resources", groupQuery, "asset_id", ids ) ) )
                return status;
            ids.erase( CORE::CString::Empty );
            for ( TRowMap::const_iterator c=clips.begin(); c!=clips.end(); ++c )
                if ( ( query.m_groups.empty() || query.m_groups.end() != query.m_groups.find( CAssetCatalogue::GetText( (*c).second, "group_id" ) ) ) &&
                     ( query.m_subGroups.empty() || query.m_subGroups.end() != query.m_subGroups.find( CAssetCatalogue::GetText( (*c).second, "sub_group" ) ) ) )
                    ids.insert( (*c).first );
        }
        Intersect( assetFilter, ids, hasAssetFilter );
    }

    // the filters on packs
    TIdSet packFilter;
    bool hasPackFilter = false;
    {
        CORE::CDataTableQuery packQuery;
        bool any = false;
        if ( !query.m_sources.empty() )
        {
            CORE::CString::StringSet sources;
            CORE::CString::StringSet::const_iterator s = query.m_sources.begin();
            while ( s != query.m_sources.end() )
                sources.insert( (*s++).Lowercase() );
            packQuery.WhereIn( "source_id", ToVariants( sources ) );
            any = true;
        }
        if ( !query.m_sellers.empty() )
        {
            packQuery.WhereIn( "seller", ToVariants( query.m_sellers ) );
            any = true;
        }
        if ( !query.m_licenceClasses.empty() )
        {
            packQuery.WhereIn( "licence_class", ToVariants( query.m_licenceClasses ) );
            any = true;
        }
        if ( !query.m_packStates.empty() )
        {
            packQuery.WhereIn( "state", ToVariants( query.m_packStates ) );
            any = true;
        }
        if ( !query.m_sourceItemIds.empty() )
        {
            packQuery.WhereIn( "source_item_id", ToVariants( query.m_sourceItemIds ) );
            any = true;
        }
        AddRange( packQuery, "size_bytes", query.m_minPackBytes, query.m_maxPackBytes, any );
        if ( query.m_unclassified && packsMode )
        {
            packQuery.WhereEquals( "categories", CORE::CVariant( CORE::CString::Empty ) );
            any = true;
        }
        if ( any )
        {
            TIdSet ids;
            if ( ASSETSTORE_STATUS_OK != ( status = SelectIds( "packs", packQuery, "pack_id", ids ) ) )
                return status;
            Intersect( packFilter, ids, hasPackFilter );
        }
    }
    if ( !query.m_packIds.empty() )
        Intersect( packFilter, query.m_packIds, hasPackFilter );
    if ( !query.m_requireLicenceRestrictions.empty() )
    {
        TIdSet ids;
        if ( ASSETSTORE_STATUS_OK != ( status = SelectFacetObjects( "licenceRestriction", query.m_requireLicenceRestrictions, true, ids ) ) )
            return status;
        Intersect( packFilter, ids, hasPackFilter );
    }
    if ( !query.m_pbrRoles.empty() )
    {
        TIdSet ids;
        if ( ASSETSTORE_STATUS_OK != ( status = SelectFacetObjects( "pbrRole", query.m_pbrRoles, true, ids ) ) )
            return status;
        Intersect( packFilter, ids, hasPackFilter );
    }
    if ( !query.m_packFormatsOnly.empty() )
    {
        CORE::CDataTableQuery formatQuery;
        formatQuery.WhereEquals( "facet", CORE::CVariant( CORE::CString( "format" ) ) );
        CAssetCatalogue::TRowVector rows;
        if ( ASSETSTORE_STATUS_OK != ( status = m_catalogue.Select( "facets", formatQuery, rows ) ) )
            return status;
        TIdSet inside;
        TIdSet outside;
        for ( size_t r=0; r<rows.size(); ++r )
        {
            const CORE::CString packId = CAssetCatalogue::GetText( rows[ r ], "object_id" );
            if ( query.m_packFormatsOnly.end() != query.m_packFormatsOnly.find( CAssetCatalogue::GetText( rows[ r ], "value" ) ) )
                inside.insert( packId );
            else
                outside.insert( packId );
        }
        TIdSet only;
        TIdSet::const_iterator p = inside.begin();
        while ( p != inside.end() )
        {
            if ( outside.end() == outside.find( (*p) ) )
                only.insert( (*p) );
            ++p;
        }
        Intersect( packFilter, only, hasPackFilter );
    }

    // filters that hold for an asset or for its pack
    GUCEF::vector< TIdSet > eitherFilters;
    if ( !query.m_themes.empty() )
    {
        eitherFilters.push_back( TIdSet() );
        if ( ASSETSTORE_STATUS_OK != ( status = SelectFacetObjects( "theme", query.m_themes, false, eitherFilters.back() ) ) )
            return status;
    }
    if ( !query.m_artStyles.empty() )
    {
        eitherFilters.push_back( TIdSet() );
        if ( ASSETSTORE_STATUS_OK != ( status = SelectFacetObjects( "artStyle", query.m_artStyles, false, eitherFilters.back() ) ) )
            return status;
    }
    if ( !query.m_formats.empty() )
    {
        TIdSet ids;
        if ( ASSETSTORE_STATUS_OK != ( status = SelectFacetObjects( "format", query.m_formats, false, ids ) ) )
            return status;
        CORE::CDataTableQuery formatQuery;
        formatQuery.WhereIn( "source_format", ToVariants( query.m_formats ) );
        TIdSet assets;
        if ( ASSETSTORE_STATUS_OK != ( status = SelectIds( "assets", formatQuery, "asset_id", assets ) ) )
            return status;
        ids.insert( assets.begin(), assets.end() );
        for ( TRowMap::const_iterator c=clips.begin(); c!=clips.end(); ++c )
            if ( query.m_formats.end() != query.m_formats.find( CAssetCatalogue::GetText( (*c).second, "format" ) ) )
                ids.insert( (*c).first );
        eitherFilters.push_back( ids );
    }
    TIdSet excludedPacks;
    if ( !query.m_excludeLicenceRestrictions.empty() )
    {
        if ( ASSETSTORE_STATUS_OK != ( status = SelectFacetObjects( "licenceRestriction", query.m_excludeLicenceRestrictions, false, excludedPacks ) ) )
            return status;
    }

    // the asset revisions: assets whose current revision adjusts them, and those with withheld entries; a catalogue without
    // the tables has no adjusted asset
    const bool hasRevisionTables = m_catalogue.GetSchemaVersion() >= CAssetRevisionRecords::SchemaVersion;
    TIdSet excludedAssets;
    if ( query.m_adjusted >= 0 || query.m_needsReview )
    {
        TIdSet adjustedIds;
        TIdSet reviewIds;
        if ( hasRevisionTables && packsMode )
        {
            CAssetCatalogue::TRowVector stateRows;
            if ( ASSETSTORE_STATUS_OK != ( status = m_catalogue.SelectAll( CAssetRevisionRecords::PackStateTable, stateRows ) ) )
                return status;
            for ( size_t r=0; r<stateRows.size(); ++r )
            {
                const CORE::CString packId = CAssetCatalogue::GetText( stateRows[ r ], "pack_id" );
                if ( CAssetCatalogue::GetInt( stateRows[ r ], "adjusted_assets" ) > 0 )
                    adjustedIds.insert( packId );
                if ( CAssetCatalogue::GetInt( stateRows[ r ], "needs_review_assets" ) > 0 )
                    reviewIds.insert( packId );
            }
        }
        else
        if ( hasRevisionTables )
        {
            CORE::CDataTableQuery adjustedQuery;
            adjustedQuery.WhereEquals( "adjusted", CORE::CVariant( true ) );
            if ( ASSETSTORE_STATUS_OK != ( status = SelectIds( CAssetRevisionRecords::AssetStateTable, adjustedQuery, "asset_id", adjustedIds ) ) )
                return status;
            if ( query.m_needsReview )
            {
                CORE::CDataTableQuery reviewQuery;
                reviewQuery.WhereEquals( "needs_review", CORE::CVariant( true ) );
                if ( ASSETSTORE_STATUS_OK != ( status = SelectIds( CAssetRevisionRecords::AssetStateTable, reviewQuery, "asset_id", reviewIds ) ) )
                    return status;
            }
        }
        if ( packsMode )
        {
            if ( 1 == query.m_adjusted )
                Intersect( packFilter, adjustedIds, hasPackFilter );
            else
            if ( 0 == query.m_adjusted )
                excludedPacks.insert( adjustedIds.begin(), adjustedIds.end() );
            if ( query.m_needsReview )
                Intersect( packFilter, reviewIds, hasPackFilter );
        }
        else
        {
            if ( 1 == query.m_adjusted )
                Intersect( assetFilter, adjustedIds, hasAssetFilter );
            else
            if ( 0 == query.m_adjusted )
                excludedAssets = adjustedIds;
            if ( query.m_needsReview )
                Intersect( assetFilter, reviewIds, hasAssetFilter );
        }
    }

    // the asset rows to work with
    TRowMap assets;
    CAssetCatalogue::TRowVector rows;
    if ( !words.empty() )
    {
        TIdSet hitAssets;
        TIdSet hitPacks;
        for ( size_t w=0; w<words.size(); ++w )
        {
            for ( TWeightMap::const_iterator a=assetWeights[ w ].begin(); a!=assetWeights[ w ].end(); ++a )
                hitAssets.insert( (*a).first );
            for ( TWeightMap::const_iterator p=packWeights[ w ].begin(); p!=packWeights[ w ].end(); ++p )
                hitPacks.insert( (*p).first );
        }
        if ( hasPackFilter )
        {
            TIdSet keep;
            for ( TIdSet::const_iterator p=hitPacks.begin(); p!=hitPacks.end(); ++p )
                if ( packFilter.end() != packFilter.find( (*p) ) )
                    keep.insert( (*p) );
            hitPacks = keep;
        }
        if ( ASSETSTORE_STATUS_OK != ( status = m_catalogue.SelectIn( "assets", "asset_id", hitAssets, rows ) ) )
            return status;
        CAssetCatalogue::TRowVector packAssets;
        if ( ASSETSTORE_STATUS_OK != ( status = m_catalogue.SelectIn( "assets", "pack_id", hitPacks, packAssets ) ) )
            return status;
        rows.insert( rows.end(), packAssets.begin(), packAssets.end() );
    }
    else
    if ( hasAssetFilter )
    {
        if ( ASSETSTORE_STATUS_OK != ( status = m_catalogue.SelectIn( "assets", "asset_id", assetFilter, rows ) ) )
            return status;
    }
    else
    if ( hasPackFilter )
    {
        if ( ASSETSTORE_STATUS_OK != ( status = m_catalogue.SelectIn( "assets", "pack_id", packFilter, rows ) ) )
            return status;
    }
    else
    {
        if ( ASSETSTORE_STATUS_OK != ( status = m_catalogue.SelectAll( "assets", rows ) ) )
            return status;
    }
    for ( size_t r=0; r<rows.size(); ++r )
        assets[ CAssetCatalogue::GetText( rows[ r ], "asset_id" ) ] = rows[ r ];
    assets.insert( clips.begin(), clips.end() );

    // every filter on every asset, and the score of the keywords
    GUCEF::map< CORE::CString, Int64 > scores;
    TIdSet packIds;
    TRowMap::iterator a = assets.begin();
    while ( a != assets.end() )
    {
        const CORE::CString& assetId = (*a).first;
        const CORE::CString packId = CAssetCatalogue::GetText( (*a).second, "pack_id" );
        bool keep = true;
        if ( hasAssetFilter && assetFilter.end() == assetFilter.find( assetId ) )
            keep = false;
        if ( keep && hasPackFilter && packFilter.end() == packFilter.find( packId ) )
            keep = false;
        if ( keep && excludedPacks.end() != excludedPacks.find( packId ) )
            keep = false;
        if ( keep && excludedAssets.end() != excludedAssets.find( assetId ) )
            keep = false;
        for ( size_t e=0; keep && e<eitherFilters.size(); ++e )
            keep = eitherFilters[ e ].end() != eitherFilters[ e ].find( assetId ) || eitherFilters[ e ].end() != eitherFilters[ e ].find( packId );
        Int64 score = 0;
        for ( size_t w=0; keep && w<words.size(); ++w )
        {
            Int64 best = 0;
            TWeightMap::const_iterator aw = assetWeights[ w ].find( assetId );
            if ( aw != assetWeights[ w ].end() )
                best = (*aw).second;
            TWeightMap::const_iterator pw = packWeights[ w ].find( packId );
            if ( pw != packWeights[ w ].end() && (*pw).second > best )
                best = (*pw).second;
            keep = best > 0;
            score += best;
        }
        if ( !keep )
        {
            assets.erase( a++ );
            continue;
        }
        scores[ assetId ] = score;
        packIds.insert( packId );
        ++a;
    }

    // the packs of the assets
    TRowMap packs;
    if ( ASSETSTORE_STATUS_OK != ( status = m_catalogue.SelectIn( "packs", "pack_id", packIds, rows ) ) )
        return status;
    for ( size_t r=0; r<rows.size(); ++r )
    {
        const CORE::CString state = CAssetCatalogue::GetText( rows[ r ], "state" );
        const bool allowed = query.m_packStates.empty() ? AssetPackStateIsIngested( state ) : query.m_packStates.end() != query.m_packStates.find( state );
        if ( allowed )
            packs[ CAssetCatalogue::GetText( rows[ r ], "pack_id" ) ] = rows[ r ];
    }

    if ( filesMode )
        return SearchFiles( query, locations, !words.empty(), assets, packs, scores, page );

    // the hits with their facets
    GUCEF::vector< SScoredHit > hits;
    GUCEF::map< CORE::CString, size_t > packHitIndex;
    const bool withFacets = query.m_withFacets;
    for ( a=assets.begin(); a!=assets.end(); ++a )
    {
        const CAssetCatalogue::TRow& asset = (*a).second;
        TRowMap::const_iterator p = packs.find( CAssetCatalogue::GetText( asset, "pack_id" ) );
        if ( p == packs.end() )
            continue;
        const CAssetCatalogue::TRow& pack = (*p).second;
        const CORE::CString locationId = CAssetCatalogue::GetText( pack, "location_id" );
        TLocationStateMap::const_iterator location = locations.find( locationId );
        const CORE::CString locationRoot = location == locations.end() ? CORE::CString::Empty : (*location).second.vfsRoot;
        const bool online = location != locations.end() && (*location).second.online;
        const CPackStorageLayout layout( CAssetCatalogue::GetText( pack, "root_path" ) );

        if ( packsMode )
        {
            GUCEF::map< CORE::CString, size_t >::iterator existing = packHitIndex.find( (*p).first );
            if ( existing != packHitIndex.end() )
            {
                SScoredHit& packHit = hits[ (*existing).second ];
                if ( scores[ (*a).first ] > packHit.hit.m_score )
                    packHit.hit.m_score = scores[ (*a).first ];
                continue;
            }
            SScoredHit scored;
            scored.hit.m_packId = (*p).first;
            scored.hit.m_name = CAssetCatalogue::GetText( pack, "title" );
            scored.hit.m_packTitle = scored.hit.m_name;
            scored.hit.m_sizeBytes = CAssetCatalogue::GetInt( pack, "size_bytes" );
            scored.hit.m_ingestedAtMs = CAssetCatalogue::GetInt( pack, "ingested_ms" );
            const CORE::CString::StringSet categories = CAssetCatalogue::SplitSet( CAssetCatalogue::GetText( pack, "categories" ) );
            scored.hit.m_categoryId = categories.empty() ? CORE::CString::Empty : *categories.begin();
            scored.hit.m_vfsPath = layout.GetBrowseFolder( locationRoot );
            scored.hit.m_score = scores[ (*a).first ];
            scored.hit.m_sourceId = CAssetCatalogue::GetText( pack, "source_id" );
            scored.hit.m_seller = CAssetCatalogue::GetText( pack, "seller" );
            scored.hit.m_licenceClass = CAssetCatalogue::GetText( pack, "licence_class" );
            scored.hit.m_locationId = locationId;
            scored.hit.m_available = online;
            scored.sortValue = 0;
            packHitIndex[ (*p).first ] = hits.size();
            hits.push_back( scored );
            if ( withFacets )
            {
                const CORE::CString::StringSet kinds = CAssetCatalogue::SplitSet( CAssetCatalogue::GetText( pack, "kinds" ) );
                for ( CORE::CString::StringSet::const_iterator k=kinds.begin(); k!=kinds.end(); ++k )
                    ++page.m_facets[ "kind" ][ (*k) ];
                CORE::CString::StringSet tops;
                for ( CORE::CString::StringSet::const_iterator c=categories.begin(); c!=categories.end(); ++c )
                    tops.insert( TopLevelOf( (*c) ) );
                for ( CORE::CString::StringSet::const_iterator t=tops.begin(); t!=tops.end(); ++t )
                    ++page.m_facets[ "category" ][ (*t) ];
                ++page.m_facets[ "source" ][ scored.hit.m_sourceId ];
                ++page.m_facets[ "licenceClass" ][ scored.hit.m_licenceClass ];
            }
            continue;
        }

        SScoredHit scored;
        scored.hit.m_assetId = (*a).first;
        scored.hit.m_packId = (*p).first;
        scored.hit.m_name = CAssetCatalogue::GetText( asset, "name" );
        scored.hit.m_kind = CAssetCatalogue::GetText( asset, "kind" );
        scored.hit.m_categoryId = CAssetCatalogue::GetText( asset, "category_id" );
        scored.hit.m_sourceId = CAssetCatalogue::GetText( pack, "source_id" );
        scored.hit.m_seller = CAssetCatalogue::GetText( pack, "seller" );
        scored.hit.m_packTitle = CAssetCatalogue::GetText( pack, "title" );
        scored.hit.m_licenceClass = CAssetCatalogue::GetText( pack, "licence_class" );
        scored.hit.m_locationId = locationId;
        CORE::CString logicalPath = CAssetCatalogue::GetText( asset, "original_path" );
        if ( clips.end() != clips.find( (*a).first ) )
        {
            CORE::CString documentPath;
            if ( !layout.IsAreaLayout() )
            {
                CORE::CDataTableQuery indexQuery;
                indexQuery.WhereEquals( "pack_id", CORE::CVariant( (*p).first ) );
                CAssetCatalogue::TRowVector indexRows;
                if ( ASSETSTORE_STATUS_OK == m_catalogue.Select( "pack_indexes", indexQuery, indexRows ) && !indexRows.empty() )
                    documentPath = CAssetCatalogue::GetText( indexRows[ 0 ], "document_path" );
            }
            logicalPath = CAssetClipRecords::MakeLogicalPath( layout, documentPath, CAssetCatalogue::GetText( asset, "path" ) );
            if ( logicalPath.IsNULLOrEmpty() )
                continue;
        }
        scored.hit.m_vfsPath = layout.Resolve( locationRoot, logicalPath );
        scored.hit.m_available = online;
        scored.hit.m_score = scores[ (*a).first ];
        scored.hit.m_sizeBytes = CAssetCatalogue::GetInt( asset, "size_bytes" );
        scored.hit.m_ingestedAtMs = CAssetCatalogue::GetInt( pack, "ingested_ms" );
        scored.sortValue = 0;
        hits.push_back( scored );
        if ( withFacets )
        {
            ++page.m_facets[ "kind" ][ scored.hit.m_kind ];
            ++page.m_facets[ "category" ][ TopLevelOf( scored.hit.m_categoryId ) ];
            ++page.m_facets[ "source" ][ scored.hit.m_sourceId ];
            ++page.m_facets[ "licenceClass" ][ scored.hit.m_licenceClass ];
        }
    }

    // the current revisions of the hits, and the facet of the adjusted ones when there are any
    if ( hasRevisionTables && !hits.empty() )
    {
        TIdSet ids;
        for ( size_t h=0; h<hits.size(); ++h )
            ids.insert( packsMode ? hits[ h ].hit.m_packId : hits[ h ].hit.m_assetId );
        CAssetCatalogue::TRowVector stateRows;
        if ( ASSETSTORE_STATUS_OK != ( status = m_catalogue.SelectIn( packsMode ? CAssetRevisionRecords::PackStateTable : CAssetRevisionRecords::AssetStateTable,
                                                                      packsMode ? "pack_id" : "asset_id", ids, stateRows ) ) )
            return status;
        TRowMap states;
        for ( size_t r=0; r<stateRows.size(); ++r )
            states[ CAssetCatalogue::GetText( stateRows[ r ], packsMode ? "pack_id" : "asset_id" ) ] = stateRows[ r ];
        UInt64 adjustedHits = 0;
        for ( size_t h=0; h<hits.size(); ++h )
        {
            TRowMap::const_iterator state = states.find( packsMode ? hits[ h ].hit.m_packId : hits[ h ].hit.m_assetId );
            if ( state == states.end() )
                continue;
            bool isAdjusted = false;
            if ( packsMode )
            {
                hits[ h ].hit.m_adjustedAssets = CAssetCatalogue::GetInt( (*state).second, "adjusted_assets" );
                isAdjusted = hits[ h ].hit.m_adjustedAssets > 0;
                hits[ h ].hit.m_needsReview = CAssetCatalogue::GetInt( (*state).second, "needs_review_assets" ) > 0;
            }
            else
            {
                isAdjusted = CAssetCatalogue::GetBool( (*state).second, "adjusted" );
                hits[ h ].hit.m_currentRevision = CAssetCatalogue::GetInt( (*state).second, "current_revision" );
                hits[ h ].hit.m_needsReview = CAssetCatalogue::GetBool( (*state).second, "needs_review" );
                hits[ h ].hit.m_adjustedAssets = isAdjusted ? 1 : 0;
            }
            if ( isAdjusted )
                ++adjustedHits;
        }
        if ( withFacets && adjustedHits > 0 )
        {
            page.m_facets[ "adjusted" ][ "yes" ] = adjustedHits;
            if ( hits.size() > adjustedHits )
                page.m_facets[ "adjusted" ][ "no" ] = (UInt64) hits.size() - adjustedHits;
        }
    }

    // the order
    const CORE::CString sort = query.m_sort.Lowercase();
    if ( sort == "size" || sort == "newest" || sort == "triangles" )
    {
        GUCEF::map< CORE::CString, Int64 > triangles;
        if ( sort == "triangles" && !packsMode )
        {
            TIdSet ids;
            for ( size_t h=0; h<hits.size(); ++h )
                ids.insert( hits[ h ].hit.m_assetId );
            CAssetCatalogue::TRowVector modelRows;
            if ( ASSETSTORE_STATUS_OK == m_catalogue.SelectIn( "asset_model_props", "asset_id", ids, modelRows ) )
                for ( size_t r=0; r<modelRows.size(); ++r )
                    triangles[ CAssetCatalogue::GetText( modelRows[ r ], "asset_id" ) ] = CAssetCatalogue::GetInt( modelRows[ r ], "triangles" );
        }
        for ( size_t h=0; h<hits.size(); ++h )
        {
            if ( sort == "newest" )
                hits[ h ].sortValue = hits[ h ].hit.m_ingestedAtMs;
            else if ( sort == "triangles" && !packsMode )
                hits[ h ].sortValue = triangles[ hits[ h ].hit.m_assetId ];
            else
                hits[ h ].sortValue = hits[ h ].hit.m_sizeBytes;
        }
        std::sort( hits.begin(), hits.end(), SByValue() );
    }
    else
    if ( sort == "name" || words.empty() )
        std::sort( hits.begin(), hits.end(), SByName() );
    else
        std::sort( hits.begin(), hits.end(), SByRelevance() );

    // the page
    page.m_total = hits.size();
    const UInt64 first = page.m_pageIndex * page.m_pageSize;
    for ( UInt64 h=first; h<hits.size() && h<first+page.m_pageSize; ++h )
        page.m_hits.push_back( hits[ (size_t) h ].hit );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetSearchEngine::SearchFiles( const CAssetSearchQuery& query, const TLocationStateMap& locations, bool hasWords,
                                 const TRowMap& assets, const TRowMap& packs, const TWeightMap& scores, CAssetSearchResultPage& page ) const
{GUCEF_TRACE;

    const CORE::CString sort = query.m_sort.Lowercase();
    CAssetFileResultCollector::ESortOrder order = CAssetFileResultCollector::SORT_NAME;
    if ( sort == "size" )
        order = CAssetFileResultCollector::SORT_SIZE;
    else
    if ( sort == "path" )
        order = CAssetFileResultCollector::SORT_PATH;
    else
    if ( sort != "name" && hasWords )
        order = CAssetFileResultCollector::SORT_RELEVANCE;

    // the assets and packs that passed every filter, the files of no other
    CAssetFileFilter filter;
    query.GetFileFilter( filter );
    filter.m_limitToAssets = true;
    filter.m_limitToPacks = true;
    const UInt64 first = page.m_pageIndex * page.m_pageSize;
    CAssetFileResultCollector collector( order, first + page.m_pageSize, m_maxCountedFileRows );
    GUCEF::vector< const TRowMap::value_type* > assetRows;
    for ( TRowMap::const_iterator a=assets.begin(); a!=assets.end(); ++a )
    {
        const CORE::CString packId = CAssetCatalogue::GetText( (*a).second, "pack_id" );
        if ( packs.end() == packs.find( packId ) )
            continue;
        TWeightMap::const_iterator score = scores.find( (*a).first );
        collector.AddAsset( (*a).first, score == scores.end() ? 0 : (*score).second );
        assetRows.push_back( &(*a) );
        filter.m_assetIds.insert( (*a).first );
        filter.m_packIds.insert( packId );
    }
    const TAssetStoreStatus status = CAssetFileScan::Run( m_catalogue, filter, collector );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;

    CAssetFileResultCollector::TAssetNumberVector counted;
    page.m_total = collector.CountFiles( counted, page.m_totalIsLowerBound );
    if ( query.m_withFacets )
    {
        GUCEF::vector< UInt64 > filesPerAsset( assetRows.size(), 0 );
        for ( size_t i=0; i<counted.size(); ++i )
            ++filesPerAsset[ counted[ i ] ];
        for ( size_t i=0; i<assetRows.size(); ++i )
        {
            if ( 0 == filesPerAsset[ i ] )
                continue;
            const CAssetCatalogue::TRow& asset = assetRows[ i ]->second;
            const CAssetCatalogue::TRow& pack = (*packs.find( CAssetCatalogue::GetText( asset, "pack_id" ) )).second;
            page.m_facets[ "kind" ][ CAssetCatalogue::GetText( asset, "kind" ) ] += filesPerAsset[ i ];
            page.m_facets[ "category" ][ TopLevelOf( CAssetCatalogue::GetText( asset, "category_id" ) ) ] += filesPerAsset[ i ];
            page.m_facets[ "source" ][ CAssetCatalogue::GetText( pack, "source_id" ) ] += filesPerAsset[ i ];
            page.m_facets[ "licenceClass" ][ CAssetCatalogue::GetText( pack, "licence_class" ) ] += filesPerAsset[ i ];
        }
    }

    // the page
    UInt64 position = 0;
    for ( CAssetFileResultCollector::TFileMap::const_iterator f=collector.GetFiles().begin(); f!=collector.GetFiles().end(); ++f, ++position )
    {
        if ( position < first )
            continue;
        const CAssetCatalogue::TRow& asset = assetRows[ (*f).second.asset ]->second;
        const CAssetCatalogue::TRow& pack = (*packs.find( (*f).first.packId )).second;

        CAssetSearchFileHit hit;
        hit.m_assetId = assetRows[ (*f).second.asset ]->first;
        hit.m_assetName = CAssetCatalogue::GetText( asset, "name" );
        hit.m_kind = CAssetCatalogue::GetText( asset, "kind" );
        hit.m_categoryId = CAssetCatalogue::GetText( asset, "category_id" );
        hit.m_packId = (*f).first.packId;
        hit.m_packTitle = CAssetCatalogue::GetText( pack, "title" );
        hit.m_sourceId = CAssetCatalogue::GetText( pack, "source_id" );
        hit.m_seller = CAssetCatalogue::GetText( pack, "seller" );
        hit.m_licenceClass = CAssetCatalogue::GetText( pack, "licence_class" );
        hit.m_locationId = CAssetCatalogue::GetText( pack, "location_id" );
        hit.m_path = (*f).first.path;
        CAssetFileFilter::GetFileName( hit.m_path, hit.m_name );
        hit.m_sizeBytes = (*f).second.sizeBytes;
        hit.m_digest = (*f).second.digest;
        hit.m_role = (*f).second.role;
        hit.m_score = collector.GetScore( (*f).second.asset );
        TLocationStateMap::const_iterator location = locations.find( hit.m_locationId );
        const CPackStorageLayout layout( CAssetCatalogue::GetText( pack, "root_path" ) );
        hit.m_vfsPath = layout.Resolve( location == locations.end() ? CORE::CString::Empty : (*location).second.vfsRoot, hit.m_path );
        hit.m_available = location != locations.end() && (*location).second.online && hit.m_role != "missing";
        page.m_files.push_back( hit );
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetSearchEngine::Suggest( const CORE::CString& prefix, UInt32 maxCount, CORE::CString::StringVector& keywords ) const
{GUCEF_TRACE;

    keywords.clear();
    const CORE::CString folded = CAssetKeywordNormalizer::Fold( prefix );
    if ( folded.IsNULLOrEmpty() )
        return ASSETSTORE_STATUS_OK;
    CORE::CDataTableQuery query;
    query.WhereRange( "keyword", CORE::CVariant( folded ), true, CORE::CVariant( PrefixUpperBound( folded ) ), false );
    query.Select( "keyword" );
    CAssetCatalogue::TRowVector rows;
    const TAssetStoreStatus status = m_catalogue.Select( "keywords", query, rows );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    GUCEF::map< CORE::CString, Int64 > counts;
    for ( size_t r=0; r<rows.size(); ++r )
        ++counts[ CAssetCatalogue::GetText( rows[ r ], "keyword" ) ];
    GUCEF::vector< std::pair< Int64, CORE::CString > > ordered;
    for ( GUCEF::map< CORE::CString, Int64 >::const_iterator c=counts.begin(); c!=counts.end(); ++c )
        ordered.push_back( std::pair< Int64, CORE::CString >( -(*c).second, (*c).first ) );
    std::sort( ordered.begin(), ordered.end() );
    for ( size_t o=0; o<ordered.size() && o<maxCount; ++o )
        keywords.push_back( ordered[ o ].second );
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
