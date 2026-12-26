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

#ifndef GUCEF_COMCORE_CDATABASETRANSACTION_H
#include "gucefCOMCORE_CDatabaseTransaction.h"
#define GUCEF_COMCORE_CDATABASETRANSACTION_H
#endif /* GUCEF_COMCORE_CDATABASETRANSACTION_H ? */

#ifndef GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#define GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETVOCABULARY_H
#include "gucefASSETSTORE_CAssetVocabulary.h"
#define GUCEF_ASSETSTORE_CASSETVOCABULARY_H
#endif /* GUCEF_ASSETSTORE_CASSETVOCABULARY_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETMETADATANORMALIZER_H
#include "gucefASSETSTORE_CIAssetMetadataNormalizer.h"
#define GUCEF_ASSETSTORE_CIASSETMETADATANORMALIZER_H
#endif /* GUCEF_ASSETSTORE_CIASSETMETADATANORMALIZER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCLIPRECORDS_H
#include "gucefASSETSTORE_CAssetClipRecords.h"
#define GUCEF_ASSETSTORE_CASSETCLIPRECORDS_H
#endif /* GUCEF_ASSETSTORE_CASSETCLIPRECORDS_H ? */

#include "gucefASSETSTORE_CAssetCatalogueCuration.h"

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

const CORE::CString CAssetCatalogueCuration::TagFacet = "tag";
const CORE::CString CAssetCatalogueCuration::TagField = "tag";
const CORE::CString CAssetCatalogueCuration::ClassifiedByFacet = "classifiedBy";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The keywords as rows of the table keywords, one per keyword: the one of the highest weight */
void
AddKeywordRows( const TAssetKeywordVector& keywords, const CORE::CString& objectId, const CORE::CString& objectType, const CORE::CString& packId,
                GUCEF::map< CORE::CString, CAssetCatalogue::TRow >& rows )
{
    for ( size_t k=0; k<keywords.size(); ++k )
    {
        GUCEF::map< CORE::CString, CAssetCatalogue::TRow >::iterator existing = rows.find( keywords[ k ].keyword );
        if ( existing != rows.end() && CAssetCatalogue::GetInt( (*existing).second, "weight" ) >= keywords[ k ].weight )
            continue;
        CAssetCatalogue::TRow row;
        row[ "keyword" ] = CORE::CVariant( keywords[ k ].keyword );
        row[ "object_id" ] = CORE::CVariant( objectId );
        row[ "object_type" ] = CORE::CVariant( objectType );
        row[ "pack_id" ] = CORE::CVariant( packId );
        row[ "field" ] = CORE::CVariant( keywords[ k ].field );
        row[ "weight" ] = CORE::CVariant( keywords[ k ].weight );
        row[ "original" ] = CORE::CVariant( keywords[ k ].original );
        rows[ keywords[ k ].keyword ] = row;
    }
}

CORE::CString
FirstOf( const CORE::CString::StringSet& values )
{
    return values.empty() ? CORE::CString::Empty : *values.begin();
}

bool
IsTermOf( const CAssetVocabulary& vocabulary, const CORE::CString& axis, const CORE::CString& value )
{
    CORE::CString::StringVector terms;
    vocabulary.GetTerms( axis, terms );
    if ( terms.empty() )
        return true;
    for ( size_t t=0; t<terms.size(); ++t )
        if ( terms[ t ] == value )
            return true;
    return false;
}

/** The transaction of a client that has them, else none */
COMCORE::CDatabaseTransaction*
BeginTransaction( CAssetCatalogue& catalogue )
{
    return catalogue.HasTransactions() ? GUCEF_NEW COMCORE::CDatabaseTransaction( catalogue.GetClient() ) : GUCEF_NULL;
}

TAssetStoreStatus
EndTransaction( COMCORE::CDatabaseTransaction* transaction, TAssetStoreStatus status )
{
    if ( GUCEF_NULL == transaction )
        return status;
    if ( ASSETSTORE_STATUS_OK == status && ( !transaction->IsActive() || CORE::DATATABLE_STATUS_OK != transaction->Commit() ) )
        status = ASSETSTORE_STATUS_DATABASE_ERROR;
    GUCEF_DELETE transaction;
    return status;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetCatalogueCuration::CAssetCatalogueCuration( CPrimaryAssetStore& store )
    : m_store( store )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetCatalogueCuration::NormalizeTag( const CORE::CString& tag, CORE::CString& normalized, CORE::CString& problem )
{GUCEF_TRACE;

    normalized = tag.Trim( true ).Trim( false );
    if ( normalized.IsNULLOrEmpty() )
    {
        problem = "a tag is not empty";
        return false;
    }
    if ( normalized.Length() > MaxTagChars )
    {
        problem = "the tag " + normalized.SubstrToIndex( 16, true ) + "... has more than " + CORE::ToString( MaxTagChars ) + " characters";
        return false;
    }
    const char* text = normalized.C_String();
    for ( UInt32 i=0; i+1<normalized.ByteSize(); ++i )
    {
        if ( (unsigned char) text[ i ] < 0x20 || 0x7F == text[ i ] )
        {
            problem = "a tag holds no control characters";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCatalogueCuration::CheckTerms( const CAssetClassification& classification, CORE::CString& message ) const
{GUCEF_TRACE;

    const CAssetVocabulary& vocabulary = m_store.GetVocabulary();
    for ( CORE::CString::StringSet::const_iterator c=classification.categories.begin(); c!=classification.categories.end(); ++c )
    {
        if ( !vocabulary.IsKnownCategory( (*c) ) )
        {
            message = "The category " + (*c) + " is not one of the vocabulary (store_vocabulary)";
            return false;
        }
    }
    for ( CORE::CString::StringSet::const_iterator t=classification.themes.begin(); t!=classification.themes.end(); ++t )
    {
        if ( !IsTermOf( vocabulary, "theme", (*t) ) )
        {
            message = "The theme " + (*t) + " is not one of the vocabulary";
            return false;
        }
    }
    for ( CORE::CString::StringSet::const_iterator s=classification.artStyles.begin(); s!=classification.artStyles.end(); ++s )
    {
        if ( !IsTermOf( vocabulary, "style", (*s) ) )
        {
            message = "The art style " + (*s) + " is not one of the vocabulary";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetCatalogueCuration::IsClassified( const CORE::CString& objectId ) const
{GUCEF_TRACE;

    CORE::CDataTableQuery query;
    query.WhereEquals( "object_id", CORE::CVariant( objectId ) );
    query.WhereEquals( "facet", CORE::CVariant( ClassifiedByFacet ) );
    CAssetCatalogue::TRowVector rows;
    return ASSETSTORE_STATUS_OK == m_store.GetCatalogue().Select( "facets", query, rows ) && !rows.empty();
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetCatalogueCuration::RewriteFacets( const CORE::CString& objectId, const CORE::CString& objectType, const CORE::CString& packId,
                                        const CORE::CString& facet, const CORE::CString::StringSet& values )
{GUCEF_TRACE;

    CAssetCatalogue& catalogue = m_store.GetCatalogue();
    CORE::CDataTableQuery query;
    query.WhereEquals( "object_id", CORE::CVariant( objectId ) );
    query.WhereEquals( "facet", CORE::CVariant( facet ) );
    TAssetStoreStatus status = catalogue.Delete( "facets", query );
    if ( ASSETSTORE_STATUS_OK != status || values.empty() )
        return status;
    CAssetCatalogue::TRowVector rows;
    for ( CORE::CString::StringSet::const_iterator v=values.begin(); v!=values.end(); ++v )
    {
        CAssetCatalogue::TRow row;
        row[ "object_id" ] = CORE::CVariant( objectId );
        row[ "facet" ] = CORE::CVariant( facet );
        row[ "value" ] = CORE::CVariant( (*v) );
        row[ "object_type" ] = CORE::CVariant( objectType );
        row[ "pack_id" ] = CORE::CVariant( packId );
        rows.push_back( row );
    }
    return catalogue.Write( "facets", rows );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetCatalogueCuration::RewritePackKeywords( const CAssetPackRecord& pack )
{GUCEF_TRACE;

    // the keywords of a pack are made of its fields, as an ingest makes them
    const CAssetKeywordNormalizer& normalizer = m_store.GetVocabulary().GetKeywordNormalizer();
    TAssetKeywordVector keywords;
    normalizer.Normalize( pack.m_title, "title", CIAssetMetadataNormalizer::TitleWeight, keywords );
    for ( size_t t=0; t<pack.m_sourceTags.size(); ++t )
        normalizer.Normalize( pack.m_sourceTags[ t ], "tag", CIAssetMetadataNormalizer::TagWeight, keywords );
    for ( size_t c=0; c<pack.m_sourceCategories.size(); ++c )
        normalizer.Normalize( pack.m_sourceCategories[ c ], "category", CIAssetMetadataNormalizer::CategoryWeight, keywords );
    normalizer.Normalize( pack.m_seller, "seller", CIAssetMetadataNormalizer::SellerWeight, keywords );
    normalizer.Normalize( pack.m_description, "description", CIAssetMetadataNormalizer::DescriptionWeight, keywords );
    GUCEF::map< CORE::CString, CAssetCatalogue::TRow > byKeyword;
    AddKeywordRows( keywords, pack.m_packId, "pack", pack.m_packId, byKeyword );

    CAssetCatalogue& catalogue = m_store.GetCatalogue();
    CORE::CDataTableQuery query;
    query.WhereEquals( "object_id", CORE::CVariant( pack.m_packId ) );
    query.WhereEquals( "object_type", CORE::CVariant( CORE::CString( "pack" ) ) );
    TAssetStoreStatus status = catalogue.Delete( "keywords", query );
    if ( ASSETSTORE_STATUS_OK != status || byKeyword.empty() )
        return status;
    CAssetCatalogue::TRowVector rows;
    for ( GUCEF::map< CORE::CString, CAssetCatalogue::TRow >::const_iterator k=byKeyword.begin(); k!=byKeyword.end(); ++k )
        rows.push_back( (*k).second );
    return catalogue.Write( "keywords", rows );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetCatalogueCuration::WritePackClassification( CAssetCatalogue::TRow& row, const CAssetPackRecord& before, const CAssetPackRecord& after )
{GUCEF_TRACE;

    CAssetCatalogue& catalogue = m_store.GetCatalogue();
    row[ "categories" ] = CORE::CVariant( CAssetCatalogue::JoinSet( after.m_categories ) );
    row[ "unmapped_categories" ] = CORE::CVariant( CAssetCatalogue::JoinSet( after.m_unmappedCategories ) );
    row[ "themes" ] = CORE::CVariant( CAssetCatalogue::JoinSet( after.m_themes ) );
    row[ "art_styles" ] = CORE::CVariant( CAssetCatalogue::JoinSet( after.m_artStyles ) );
    CAssetCatalogue::TRowVector packRows( 1, row );
    TAssetStoreStatus status = catalogue.Write( "packs", packRows );
    if ( ASSETSTORE_STATUS_OK == status && before.m_themes != after.m_themes )
        status = RewriteFacets( after.m_packId, "pack", after.m_packId, "theme", after.m_themes );
    if ( ASSETSTORE_STATUS_OK == status && before.m_artStyles != after.m_artStyles )
        status = RewriteFacets( after.m_packId, "pack", after.m_packId, "artStyle", after.m_artStyles );

    // the assets that had the category of the pack follow it; those with a category of their own keep theirs
    const CORE::CString oldCategory = FirstOf( before.m_categories );
    const CORE::CString newCategory = FirstOf( after.m_categories );
    if ( ASSETSTORE_STATUS_OK == status && oldCategory != newCategory )
    {
        CORE::CDataTableQuery query;
        query.WhereEquals( "pack_id", CORE::CVariant( after.m_packId ) );
        query.WhereEquals( "category_id", CORE::CVariant( oldCategory ) );
        CAssetCatalogue::TRowVector assets;
        status = catalogue.Select( "assets", query, assets );
        CAssetCatalogue::TRowVector changed;
        for ( size_t a=0; ASSETSTORE_STATUS_OK == status && a<assets.size(); ++a )
        {
            if ( IsClassified( CAssetCatalogue::GetText( assets[ a ], "asset_id" ) ) )
                continue;
            assets[ a ][ "category_id" ] = CORE::CVariant( newCategory );
            changed.push_back( assets[ a ] );
        }
        if ( ASSETSTORE_STATUS_OK == status && !changed.empty() )
            status = catalogue.Write( "assets", changed );
    }
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetCatalogueCuration::UpdatePackMetadata( const CAssetPackRecord& pack, CORE::CString& message )
{GUCEF_TRACE;

    message.Clear();
    CAssetPackRecord before;
    TAssetStoreStatus status = m_store.GetPack( pack.m_packId, before );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        message = ASSETSTORE_STATUS_NOT_FOUND == status ? "There is no pack " + pack.m_packId : "The pack " + pack.m_packId + " cannot be read";
        return status;
    }
    const CORE::CString title = pack.m_title.Trim( true ).Trim( false );
    if ( title.IsNULLOrEmpty() || title.Length() > MaxTitleChars )
    {
        message = "A pack has a title of 1 to " + CORE::ToString( MaxTitleChars ) + " characters";
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    if ( pack.m_description.Length() > MaxDescriptionChars )
    {
        message = "The description has more than " + CORE::ToString( MaxDescriptionChars ) + " characters";
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    CORE::CString::StringVector sourceTags;
    for ( size_t t=0; t<pack.m_sourceTags.size(); ++t )
    {
        CORE::CString tag;
        if ( !NormalizeTag( pack.m_sourceTags[ t ], tag, message ) )
            return ASSETSTORE_STATUS_INVALID_ARGUMENT;
        sourceTags.push_back( tag );
    }
    if ( sourceTags.size() > MaxSourceTags )
    {
        message = "A pack has at most " + CORE::ToString( MaxSourceTags ) + " tags";
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    if ( ( !pack.m_licence.m_licenceClass.IsNULLOrEmpty() && pack.m_licence.m_licenceClass != before.m_licence.m_licenceClass ) ||
         ( !pack.m_licence.m_restrictions.empty() && pack.m_licence.m_restrictions != before.m_licence.m_restrictions ) )
    {
        message = "The licence of a pack follows its licence record: it is not changed with the metadata";
        return ASSETSTORE_STATUS_REFUSED;
    }
    CAssetClassification terms;
    terms.categories = pack.m_categories;
    terms.themes = pack.m_themes;
    terms.artStyles = pack.m_artStyles;
    if ( !CheckTerms( terms, message ) )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;

    CAssetPackRecord after( before );
    after.m_title = title;
    after.m_description = pack.m_description;
    after.m_sourceTags = sourceTags;
    after.m_categories = pack.m_categories;
    after.m_themes = pack.m_themes;
    after.m_artStyles = pack.m_artStyles;

    CAssetCatalogue& catalogue = m_store.GetCatalogue();
    MT::CScopeMutex indexLock( m_store.GetIndexLock() );
    COMCORE::CDatabaseTransaction* transaction = BeginTransaction( catalogue );
    CORE::CDataTableQuery query;
    query.WhereEquals( "pack_id", CORE::CVariant( pack.m_packId ) );
    CAssetCatalogue::TRowVector rows;
    status = catalogue.Select( "packs", query, rows );
    if ( ASSETSTORE_STATUS_OK == status && rows.empty() )
        status = ASSETSTORE_STATUS_NOT_FOUND;
    if ( ASSETSTORE_STATUS_OK == status )
    {
        CAssetCatalogue::TRow& row = rows[ 0 ];
        row[ "title" ] = CORE::CVariant( after.m_title );
        row[ "description" ] = CORE::CVariant( after.m_description );
        row[ "source_tags" ] = CORE::CVariant( CAssetCatalogue::JoinLines( after.m_sourceTags ) );
        status = WritePackClassification( row, before, after );
    }
    if ( ASSETSTORE_STATUS_OK == status )
        status = RewritePackKeywords( after );
    status = EndTransaction( transaction, status );
    if ( ASSETSTORE_STATUS_OK != status )
        message = "The metadata of the pack cannot be written: " + catalogue.GetLastErrorMessage();
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetCatalogueCuration::SetClassification( const CORE::CString& objectId, const CAssetClassification& classification, const CORE::CString& source,
                                            CORE::CString& packId, CORE::CString& message )
{GUCEF_TRACE;

    message.Clear();
    packId.Clear();
    if ( objectId.IsNULLOrEmpty() )
    {
        message = "No pack or asset is given";
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    if ( !CheckTerms( classification, message ) )
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    const CORE::CString by = source.IsNULLOrEmpty() ? CORE::CString( "person" ) : source;
    CORE::CString::StringSet sources;
    sources.insert( by );

    CAssetCatalogue& catalogue = m_store.GetCatalogue();
    CAssetPackRecord before;
    TAssetStoreStatus status = m_store.GetPack( objectId, before );
    if ( ASSETSTORE_STATUS_OK == status )
    {
        packId = objectId;
        CAssetPackRecord after( before );
        if ( !classification.categories.empty() )
            after.m_categories = classification.categories;
        if ( !classification.themes.empty() )
            after.m_themes = classification.themes;
        if ( !classification.artStyles.empty() )
            after.m_artStyles = classification.artStyles;
        MT::CScopeMutex indexLock( m_store.GetIndexLock() );
        COMCORE::CDatabaseTransaction* transaction = BeginTransaction( catalogue );
        CORE::CDataTableQuery query;
        query.WhereEquals( "pack_id", CORE::CVariant( objectId ) );
        CAssetCatalogue::TRowVector rows;
        status = catalogue.Select( "packs", query, rows );
        if ( ASSETSTORE_STATUS_OK == status && rows.empty() )
            status = ASSETSTORE_STATUS_NOT_FOUND;
        if ( ASSETSTORE_STATUS_OK == status )
            status = WritePackClassification( rows[ 0 ], before, after );
        if ( ASSETSTORE_STATUS_OK == status )
            status = RewriteFacets( objectId, "pack", objectId, ClassifiedByFacet, sources );
        status = EndTransaction( transaction, status );
        if ( ASSETSTORE_STATUS_OK != status )
            message = "The classification of the pack cannot be written: " + catalogue.GetLastErrorMessage();
        return status;
    }
    if ( ASSETSTORE_STATUS_NOT_FOUND != status )
    {
        message = "The catalogue cannot be read";
        return status;
    }

    // an asset: its category
    if ( !classification.kind.IsNULLOrEmpty() )
    {
        message = "The kind of an asset comes from its file: it is not classified";
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    if ( classification.categories.size() > 1 )
    {
        message = "An asset has one category";
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    MT::CScopeMutex indexLock( m_store.GetIndexLock() );
    CORE::CDataTableQuery query;
    query.WhereEquals( "asset_id", CORE::CVariant( objectId ) );
    CAssetCatalogue::TRowVector rows;
    status = catalogue.Select( "assets", query, rows );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        message = "The catalogue cannot be read";
        return status;
    }
    if ( rows.empty() )
    {
        message = "There is no pack or asset " + objectId;
        return ASSETSTORE_STATUS_NOT_FOUND;
    }
    packId = CAssetCatalogue::GetText( rows[ 0 ], "pack_id" );
    if ( classification.categories.empty() )
    {
        message = "An asset is classified with its category";
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    COMCORE::CDatabaseTransaction* transaction = BeginTransaction( catalogue );
    rows[ 0 ][ "category_id" ] = CORE::CVariant( FirstOf( classification.categories ) );
    status = catalogue.Write( "assets", rows );
    if ( ASSETSTORE_STATUS_OK == status )
        status = RewriteFacets( objectId, "asset", packId, ClassifiedByFacet, sources );
    status = EndTransaction( transaction, status );
    if ( ASSETSTORE_STATUS_OK != status )
        message = "The classification of the asset cannot be written: " + catalogue.GetLastErrorMessage();
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetCatalogueCuration::ReclassifyPack( const CORE::CString& packId, bool& changed, UInt32& assetsChanged, bool& kept, CORE::CString& message )
{GUCEF_TRACE;

    changed = false;
    assetsChanged = 0;
    kept = false;
    message.Clear();
    CAssetPackRecord before;
    TAssetStoreStatus status = m_store.GetPack( packId, before );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        message = "There is no pack " + packId;
        return status;
    }
    const CAssetVocabulary& vocabulary = m_store.GetVocabulary();
    CAssetPackRecord after( before );
    kept = IsClassified( packId );
    if ( !kept )
    {
        // the store categories through the map, then the rules on what the pack is called, as the normalisers do
        after.m_categories.clear();
        after.m_unmappedCategories.clear();
        for ( size_t c=0; c<before.m_sourceCategories.size(); ++c )
        {
            CAssetClassification mapped;
            if ( vocabulary.MapStoreCategory( before.m_sourceId, before.m_sourceCategories[ c ], mapped ) &&
                 !( mapped.categories.empty() && mapped.themes.empty() && mapped.kind.IsNULLOrEmpty() ) )
            {
                after.m_categories.insert( mapped.categories.begin(), mapped.categories.end() );
                after.m_themes.insert( mapped.themes.begin(), mapped.themes.end() );
            }
            else
                after.m_unmappedCategories.insert( before.m_sourceCategories[ c ] );
        }
        CORE::CString::StringSet keywords;
        for ( size_t k=0; k<before.m_keywords.size(); ++k )
            if ( before.m_keywords[ k ].field != "description" )
                keywords.insert( before.m_keywords[ k ].keyword );
        CORE::CString::StringVector names;
        names.push_back( before.m_title );
        CAssetClassification ruled;
        if ( vocabulary.ApplyRules( keywords, names, before.m_seller, ruled ) )
        {
            if ( after.m_categories.empty() )
                after.m_categories.insert( ruled.categories.begin(), ruled.categories.end() );
            after.m_themes.insert( ruled.themes.begin(), ruled.themes.end() );
            after.m_artStyles.insert( ruled.artStyles.begin(), ruled.artStyles.end() );
        }
    }
    changed = after.m_categories != before.m_categories || after.m_unmappedCategories != before.m_unmappedCategories ||
              after.m_themes != before.m_themes || after.m_artStyles != before.m_artStyles;

    CAssetCatalogue& catalogue = m_store.GetCatalogue();
    MT::CScopeMutex indexLock( m_store.GetIndexLock() );
    COMCORE::CDatabaseTransaction* transaction = BeginTransaction( catalogue );
    if ( changed )
    {
        CORE::CDataTableQuery query;
        query.WhereEquals( "pack_id", CORE::CVariant( packId ) );
        CAssetCatalogue::TRowVector rows;
        status = catalogue.Select( "packs", query, rows );
        if ( ASSETSTORE_STATUS_OK == status && rows.empty() )
            status = ASSETSTORE_STATUS_NOT_FOUND;
        if ( ASSETSTORE_STATUS_OK == status )
            status = WritePackClassification( rows[ 0 ], before, after );
    }

    // the assets: the rules on their names, the category of the pack otherwise
    if ( ASSETSTORE_STATUS_OK == status )
    {
        const CAssetKeywordNormalizer& normalizer = vocabulary.GetKeywordNormalizer();
        const CORE::CString packCategory = FirstOf( after.m_categories );
        CORE::CDataTableQuery query;
        query.WhereEquals( "pack_id", CORE::CVariant( packId ) );
        CAssetCatalogue::TRowVector assets;
        status = catalogue.Select( "assets", query, assets );
        CAssetCatalogue::TRowVector rewritten;
        for ( size_t a=0; ASSETSTORE_STATUS_OK == status && a<assets.size(); ++a )
        {
            const CORE::CString assetId = CAssetCatalogue::GetText( assets[ a ], "asset_id" );
            const CORE::CString name = CAssetCatalogue::GetText( assets[ a ], "name" );
            if ( IsClassified( assetId ) )
                continue;
            TAssetKeywordVector nameKeywords;
            normalizer.Normalize( name, "name", CIAssetMetadataNormalizer::NameWeight, nameKeywords );
            CORE::CString::StringSet words;
            for ( size_t k=0; k<nameKeywords.size(); ++k )
                words.insert( nameKeywords[ k ].keyword );
            CORE::CString::StringVector names;
            names.push_back( name );
            CAssetClassification ruled;
            vocabulary.ApplyRules( words, names, CORE::CString::Empty, ruled );
            const CORE::CString category = ruled.categories.empty() ? packCategory : FirstOf( ruled.categories );
            if ( category == CAssetCatalogue::GetText( assets[ a ], "category_id" ) )
                continue;
            assets[ a ][ "category_id" ] = CORE::CVariant( category );
            rewritten.push_back( assets[ a ] );
        }
        if ( ASSETSTORE_STATUS_OK == status && !rewritten.empty() )
            status = catalogue.Write( "assets", rewritten );
        if ( ASSETSTORE_STATUS_OK == status )
            assetsChanged = (UInt32) rewritten.size();
    }
    status = EndTransaction( transaction, status );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        message = "The classification of the pack " + packId + " cannot be written: " + catalogue.GetLastErrorMessage();
        changed = false;
        assetsChanged = 0;
    }
    return status;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetCatalogueCuration::FindAssetPack( const CORE::CString& assetId, bool& isAsset, CORE::CString& packId ) const
{GUCEF_TRACE;

    isAsset = false;
    packId.Clear();
    CORE::CDataTableQuery query;
    query.WhereEquals( "asset_id", CORE::CVariant( assetId ) );
    CAssetCatalogue::TRowVector rows;
    const TAssetStoreStatus status = m_store.GetCatalogue().Select( "assets", query, rows );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    if ( !rows.empty() )
    {
        isAsset = true;
        packId = CAssetCatalogue::GetText( rows[ 0 ], "pack_id" );
        return ASSETSTORE_STATUS_OK;
    }
    // an animation clip of a pack index is an asset of its kind
    CAssetRecord clip;
    const TAssetStoreStatus clipStatus = CAssetClipRecords::GetRecord( m_store.GetCatalogue(), assetId, clip );
    if ( ASSETSTORE_STATUS_OK != clipStatus )
        return clipStatus;
    packId = clip.m_packId;
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetCatalogueCuration::GetAssetTags( const CORE::CString& assetId, CORE::CString::StringSet& tags ) const
{GUCEF_TRACE;

    tags.clear();
    CORE::CDataTableQuery query;
    query.WhereEquals( "object_id", CORE::CVariant( assetId ) );
    query.WhereEquals( "facet", CORE::CVariant( TagFacet ) );
    CAssetCatalogue::TRowVector rows;
    const TAssetStoreStatus status = m_store.GetCatalogue().Select( "facets", query, rows );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    for ( size_t r=0; r<rows.size(); ++r )
        tags.insert( CAssetCatalogue::GetText( rows[ r ], "value" ) );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetCatalogueCuration::SetAssetTags( const CORE::CString& assetId, const CORE::CString::StringSet& add, const CORE::CString::StringSet& remove,
                                       CORE::CString::StringSet& tags, CORE::CString& packId, CORE::CString& message )
{GUCEF_TRACE;

    tags.clear();
    message.Clear();
    if ( assetId.IsNULLOrEmpty() )
    {
        message = "No asset is given";
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    CORE::CString::StringSet added;
    CORE::CString::StringSet removed;
    for ( CORE::CString::StringSet::const_iterator i=add.begin(); i!=add.end(); ++i )
    {
        CORE::CString tag;
        if ( !NormalizeTag( (*i), tag, message ) )
            return ASSETSTORE_STATUS_INVALID_ARGUMENT;
        added.insert( tag );
    }
    for ( CORE::CString::StringSet::const_iterator i=remove.begin(); i!=remove.end(); ++i )
    {
        CORE::CString tag;
        if ( !NormalizeTag( (*i), tag, message ) )
            return ASSETSTORE_STATUS_INVALID_ARGUMENT;
        if ( added.end() != added.find( tag ) )
        {
            message = "The tag " + tag + " is both added and removed";
            return ASSETSTORE_STATUS_INVALID_ARGUMENT;
        }
        removed.insert( tag );
    }

    bool isAsset = false;
    TAssetStoreStatus status = FindAssetPack( assetId, isAsset, packId );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        message = ASSETSTORE_STATUS_NOT_FOUND == status ? "There is no asset " + assetId : CORE::CString( "The catalogue cannot be read" );
        return status;
    }

    CAssetCatalogue& catalogue = m_store.GetCatalogue();
    MT::CScopeMutex indexLock( m_store.GetIndexLock() );
    CORE::CString::StringSet current;
    status = GetAssetTags( assetId, current );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        message = "The tags of the asset cannot be read";
        return status;
    }
    tags = current;
    for ( CORE::CString::StringSet::const_iterator r=removed.begin(); r!=removed.end(); ++r )
        tags.erase( (*r) );
    tags.insert( added.begin(), added.end() );
    if ( tags.size() > MaxTagsPerAsset )
    {
        message = "An asset has at most " + CORE::ToString( MaxTagsPerAsset ) + " tags";
        tags = current;
        return ASSETSTORE_STATUS_INVALID_ARGUMENT;
    }
    if ( tags == current )
        return ASSETSTORE_STATUS_OK;

    // the keywords of the tags, made again from all of them; a word the asset has from another field keeps that row
    const CAssetKeywordNormalizer& normalizer = m_store.GetVocabulary().GetKeywordNormalizer();
    TAssetKeywordVector keywords;
    for ( CORE::CString::StringSet::const_iterator t=tags.begin(); t!=tags.end(); ++t )
        normalizer.Normalize( (*t), TagField, CIAssetMetadataNormalizer::TagWeight, keywords );
    GUCEF::map< CORE::CString, CAssetCatalogue::TRow > byKeyword;
    AddKeywordRows( keywords, assetId, "asset", packId, byKeyword );

    COMCORE::CDatabaseTransaction* transaction = BeginTransaction( catalogue );
    status = RewriteFacets( assetId, "asset", packId, TagFacet, tags );
    CORE::CDataTableQuery ownQuery;
    ownQuery.WhereEquals( "object_id", CORE::CVariant( assetId ) );
    CAssetCatalogue::TRowVector existing;
    if ( ASSETSTORE_STATUS_OK == status )
        status = catalogue.Select( "keywords", ownQuery, existing );
    if ( ASSETSTORE_STATUS_OK == status )
    {
        CORE::CDataTableQuery tagQuery;
        tagQuery.WhereEquals( "object_id", CORE::CVariant( assetId ) );
        tagQuery.WhereEquals( "field", CORE::CVariant( TagField ) );
        status = catalogue.Delete( "keywords", tagQuery );
    }
    if ( ASSETSTORE_STATUS_OK == status )
    {
        for ( size_t e=0; e<existing.size(); ++e )
            if ( TagField != CAssetCatalogue::GetText( existing[ e ], "field" ) )
                byKeyword.erase( CAssetCatalogue::GetText( existing[ e ], "keyword" ) );
        CAssetCatalogue::TRowVector rows;
        for ( GUCEF::map< CORE::CString, CAssetCatalogue::TRow >::const_iterator k=byKeyword.begin(); k!=byKeyword.end(); ++k )
            rows.push_back( (*k).second );
        if ( !rows.empty() )
            status = catalogue.Write( "keywords", rows );
    }
    status = EndTransaction( transaction, status );
    if ( ASSETSTORE_STATUS_OK != status )
    {
        message = "The tags of the asset cannot be written: " + catalogue.GetLastErrorMessage();
        tags = current;
    }
    return status;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
