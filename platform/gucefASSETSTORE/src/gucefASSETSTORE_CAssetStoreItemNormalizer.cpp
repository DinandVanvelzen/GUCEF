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

#ifndef GUCEF_ASSETSTORE_CASSETVOCABULARY_H
#include "gucefASSETSTORE_CAssetVocabulary.h"
#define GUCEF_ASSETSTORE_CASSETVOCABULARY_H
#endif /* GUCEF_ASSETSTORE_CASSETVOCABULARY_H ? */

#ifndef GUCEF_WEB_CHTMLTEXTEXTRACTOR_H
#include "gucefWEB_CHtmlTextExtractor.h"
#define GUCEF_WEB_CHTMLTEXTEXTRACTOR_H
#endif /* GUCEF_WEB_CHTMLTEXTEXTRACTOR_H ? */

#include "gucefASSETSTORE_CAssetStoreItemNormalizer.h"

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

CAssetStoreItemNormalizer::CAssetStoreItemNormalizer( void )
    : CIAssetMetadataNormalizer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetStoreItemNormalizer::~CAssetStoreItemNormalizer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetStoreItemNormalizer::GetName( void ) const
{GUCEF_TRACE;

    return "storeItem";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetStoreItemNormalizer::GetVersion( void ) const
{GUCEF_TRACE;

    return "1";
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreItemNormalizer::MapFields( const CAssetStoreItem& item, CAssetPackRecord& pack )
{GUCEF_TRACE;

    pack.m_sourceItemId = item.itemId;
    pack.m_sourceVersion = item.version;
    pack.m_sourceUrl = item.url;
    pack.m_title = item.title.Trim( true ).Trim( false );
    pack.m_seller = item.seller.Trim( true ).Trim( false );
    // stores give their descriptions as HTML: the catalogue keeps, shows and searches the readable text of it
    pack.m_description = WEB::CHtmlTextExtractor::ToPlainTextIfHtml( item.description );
    pack.m_sourceCategories = item.categories;
    pack.m_sourceTags = item.tags;
}

/*-------------------------------------------------------------------------*/

bool
CAssetStoreItemNormalizer::MapCategories( const CORE::CString& sourceId, const CAssetVocabulary& vocabulary, CAssetPackRecord& pack )
{GUCEF_TRACE;

    bool mapped = false;
    for ( size_t c=0; c<pack.m_sourceCategories.size(); ++c )
    {
        CAssetClassification classification;
        if ( vocabulary.MapStoreCategory( sourceId, pack.m_sourceCategories[ c ], classification ) )
        {
            pack.m_categories.insert( classification.categories.begin(), classification.categories.end() );
            pack.m_themes.insert( classification.themes.begin(), classification.themes.end() );
            if ( !classification.kind.IsNULLOrEmpty() )
                pack.m_kinds.insert( classification.kind );
            mapped = mapped || !classification.categories.empty();
            if ( classification.categories.empty() && classification.themes.empty() && classification.kind.IsNULLOrEmpty() )
                pack.m_unmappedCategories.insert( pack.m_sourceCategories[ c ] );
        }
        else
        {
            pack.m_unmappedCategories.insert( pack.m_sourceCategories[ c ] );
        }
    }
    return mapped;
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreItemNormalizer::MapLicence( const CAssetStoreItem& item, const CAssetVocabulary& vocabulary, CAssetPackRecord& pack )
{GUCEF_TRACE;

    pack.m_licence.m_name = item.licenceName;
    pack.m_licence.m_url = item.licenceUrl;
    pack.m_licence.m_text = item.licenceText;
    pack.m_licence.m_restrictions.insert( item.licenceRestrictions.begin(), item.licenceRestrictions.end() );
    vocabulary.ClassifyLicence( pack.m_licence );
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreItemNormalizer::ClassifyItemLicence( const CAssetStoreItem& item, const CAssetVocabulary& vocabulary, CAssetLicence& licence )
{GUCEF_TRACE;

    CAssetPackRecord pack;
    MapLicence( item, vocabulary, pack );
    licence = pack.m_licence;
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreItemNormalizer::MakeKeywords( const CAssetVocabulary& vocabulary, CAssetPackRecord& pack )
{GUCEF_TRACE;

    const CAssetKeywordNormalizer& normalizer = vocabulary.GetKeywordNormalizer();
    normalizer.Normalize( pack.m_title, "title", TitleWeight, pack.m_keywords );
    for ( size_t t=0; t<pack.m_sourceTags.size(); ++t )
        normalizer.Normalize( pack.m_sourceTags[ t ], "tag", TagWeight, pack.m_keywords );
    for ( size_t c=0; c<pack.m_sourceCategories.size(); ++c )
        normalizer.Normalize( pack.m_sourceCategories[ c ], "category", CategoryWeight, pack.m_keywords );
    normalizer.Normalize( pack.m_seller, "seller", SellerWeight, pack.m_keywords );
    normalizer.Normalize( pack.m_description, "description", DescriptionWeight, pack.m_keywords );
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreItemNormalizer::ApplyRules( const CAssetNormalizationInput& input, const CAssetVocabulary& vocabulary, CAssetPackRecord& pack )
{GUCEF_TRACE;

    // the rules look at what the pack is called and what it describes, not at its description
    CORE::CString::StringSet keywords;
    for ( size_t k=0; k<pack.m_keywords.size(); ++k )
        if ( pack.m_keywords[ k ].field != "description" )
            keywords.insert( pack.m_keywords[ k ].keyword );
    CORE::CString::StringVector names;
    names.push_back( pack.m_title );
    if ( !input.packName.IsNULLOrEmpty() )
        names.push_back( input.packName );
    CAssetClassification classification;
    if ( !vocabulary.ApplyRules( keywords, names, pack.m_seller, classification ) )
        return;
    if ( pack.m_categories.empty() )
        pack.m_categories.insert( classification.categories.begin(), classification.categories.end() );
    pack.m_themes.insert( classification.themes.begin(), classification.themes.end() );
    pack.m_artStyles.insert( classification.artStyles.begin(), classification.artStyles.end() );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetStoreItemNormalizer::Normalize( const CAssetNormalizationInput& input, const CAssetVocabulary& vocabulary, CAssetPackRecord& pack )
{GUCEF_TRACE;

    MapFields( input.item, pack );
    MapCategories( input.sourceId, vocabulary, pack );
    MapLicence( input.item, vocabulary, pack );
    MakeKeywords( vocabulary, pack );
    ApplyRules( input, vocabulary, pack );
    pack.m_normalizer = GetName() + "/" + GetVersion();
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
