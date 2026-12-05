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

#ifndef GUCEF_ASSETSTORE_CASSETCATALOGUECURATION_H
#define GUCEF_ASSETSTORE_CASSETCATALOGUECURATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETCLASSIFICATION_H
#include "gucefASSETSTORE_CAssetClassification.h"
#define GUCEF_ASSETSTORE_CASSETCLASSIFICATION_H
#endif /* GUCEF_ASSETSTORE_CASSETCLASSIFICATION_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKRECORD_H
#include "gucefASSETSTORE_CAssetPackRecord.h"
#define GUCEF_ASSETSTORE_CASSETPACKRECORD_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKRECORD_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCATALOGUE_H
#include "gucefASSETSTORE_CAssetCatalogue.h"
#define GUCEF_ASSETSTORE_CASSETCATALOGUE_H
#endif /* GUCEF_ASSETSTORE_CASSETCATALOGUE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPrimaryAssetStore;

/**
 *  The curation of the catalogue of a primary store: what a person or an agent changes of the metadata of packs and
 *  assets after an ingest, written to the rows of the catalogue so that a search finds it at once.
 *
 *  - the metadata of a pack (title, description, tags of the source, categories, themes, art styles): the row of the
 *    pack, its facets and its keywords (made again from its fields, as an ingest makes them);
 *  - the classification of a pack or an asset, with its source ("person", "llm-assisted"): a classified object keeps it
 *    when the rules are applied again (facet "classifiedBy"); assets that had the category of their pack follow it;
 *  - the rules and maps applied again to a pack (ReclassifyPack());
 *  - the tags of an asset: facets "tag" of the asset with the text as given, and keywords of the field "tag" made of
 *    them (a word the asset has as a keyword of another field keeps that one).
 *
 *  The writes hold the index lock of the store and run in a transaction when the backend has them. The caller (the
 *  service) records the change of the catalogue.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetCatalogueCuration
{
    public:

    static const CORE::CString TagFacet;                /**< "tag" */
    static const CORE::CString TagField;                /**< "tag": the field of the keywords made of the tags */
    static const CORE::CString ClassifiedByFacet;       /**< "classifiedBy": who classified the object; ReclassifyPack() leaves it */
    static const UInt32 MaxTagChars = 64;
    static const UInt32 MaxTagsPerAsset = 64;
    static const UInt32 MaxTitleChars = 200;
    static const UInt32 MaxDescriptionChars = 20000;
    static const UInt32 MaxSourceTags = 64;

    explicit CAssetCatalogueCuration( CPrimaryAssetStore& store );

    /**
     *  Replaces what may change of a pack with the members of 'pack': title (required), description, sourceTags,
     *  categories, themes and artStyles. A licence class or restriction flags other than those of the pack are refused
     *  (REFUSED): the licence of a pack follows its licence record
     */
    TAssetStoreStatus UpdatePackMetadata( const CAssetPackRecord& pack, CORE::CString& message );

    /**
     *  The classification of a pack (categories, themes, art styles; an empty set leaves that axis) or an asset (its
     *  category; a kind is refused). 'packId' is the pack of the object
     */
    TAssetStoreStatus SetClassification( const CORE::CString& objectId, const CAssetClassification& classification, const CORE::CString& source,
                                         CORE::CString& packId, CORE::CString& message );

    /**
     *  Applies the category map and the category rules again to a pack and its assets, as an ingest does; a pack or an
     *  asset that was classified (SetClassification()) keeps its classification. 'changed' says whether the pack row
     *  changed, 'assetsChanged' how many assets got another category, 'kept' whether the pack kept a classification
     */
    TAssetStoreStatus ReclassifyPack( const CORE::CString& packId, bool& changed, UInt32& assetsChanged, bool& kept, CORE::CString& message );

    /** The tags of an asset as they were given (blanks at either end taken off) */
    TAssetStoreStatus GetAssetTags( const CORE::CString& assetId, CORE::CString::StringSet& tags ) const;

    /** Adds and removes tags of an asset (a store asset or an animation clip); 'tags' the tags afterwards, 'packId' the pack of the asset */
    TAssetStoreStatus SetAssetTags( const CORE::CString& assetId, const CORE::CString::StringSet& add, const CORE::CString::StringSet& remove,
                                    CORE::CString::StringSet& tags, CORE::CString& packId, CORE::CString& message );

    /** A tag with the blanks at either end taken off; false with the problem when it is empty, too long or holds a control character */
    static bool NormalizeTag( const CORE::CString& tag, CORE::CString& normalized, CORE::CString& problem );

    private:

    TAssetStoreStatus FindAssetPack( const CORE::CString& assetId, bool& isAsset, CORE::CString& packId ) const;
    TAssetStoreStatus WritePackClassification( CAssetCatalogue::TRow& row, const CAssetPackRecord& before, const CAssetPackRecord& after );
    TAssetStoreStatus RewritePackKeywords( const CAssetPackRecord& pack );
    TAssetStoreStatus RewriteFacets( const CORE::CString& objectId, const CORE::CString& objectType, const CORE::CString& packId,
                                     const CORE::CString& facet, const CORE::CString::StringSet& values );
    bool IsClassified( const CORE::CString& objectId ) const;
    bool CheckTerms( const CAssetClassification& classification, CORE::CString& message ) const;

    CAssetCatalogueCuration( const CAssetCatalogueCuration& src );              /**< not implemented */
    CAssetCatalogueCuration& operator=( const CAssetCatalogueCuration& src );   /**< not implemented */

    CPrimaryAssetStore& m_store;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETCATALOGUECURATION_H ? */
