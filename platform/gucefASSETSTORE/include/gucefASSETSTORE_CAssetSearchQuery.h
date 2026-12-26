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

#ifndef GUCEF_ASSETSTORE_CASSETSEARCHQUERY_H
#define GUCEF_ASSETSTORE_CASSETSEARCHQUERY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETFILEFILTER_H
#include "gucefASSETSTORE_CAssetFileFilter.h"
#define GUCEF_ASSETSTORE_CASSETFILEFILTER_H
#endif /* GUCEF_ASSETSTORE_CASSETFILEFILTER_H ? */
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

/**
 *  A search of the primary store: keywords and typed filters, combined. The text is normalised as
 *  keywords are; every word must match (an EQUALS on the keyword index, a prefix RANGE for the last word when
 *  prefixLastWord is set). Filters on sets match any of their values; the categories include their sub categories.
 *  Bounds of -1 are not set; flags of -1 do not filter, 0 asks for false and 1 for true.
 *
 *  Typed property filters work per family: the model filters (triangles, vertices, rigged, animated, LODs,
 *  collision), the texture filter (resolution: the larger side), the animation filter (length) and the PBR roles (of
 *  the textures of a pack). An asset passes when it passes the filters of its own family; with filters of several
 *  families the asset sets of the families are joined, so "triangles <= 2000 and textures <= 1024" gives the light
 *  models and the small textures.
 *
 *  The licence restriction filters work on the restriction flags of the licences of the packs: required flags must
 *  all be there, excluded flags must all be absent ("licence allows machine learning use: no" requires
 *  noMachineLearning; leaving such packs out excludes it). resultKind "assets" gives assets, "packs" gives packs and
 *  "files" gives the files of the assets; a search for another kind is refused.
 *  Sorts: "relevance" (the default; without text the name), "name", "size", "triangles", "newest".
 *  A search for files takes every filter above on the asset and the pack of a file, and the file filters on the file
 *  itself (CAssetFileFilter has their rules); they are refused for the other kinds. It sorts by "relevance", "name",
 *  "path" or "size", gives at most MaxFilePageSize files a page and no page that ends past MaxFileResultWindow.
 *  The filters groups and subGroups work on the pack index (schema version 4): an asset passes when the pack index has it
 *  as a resource of one of the groups (and of one of the sub-groups); a catalogue without the pack index tables finds
 *  nothing for them. packIds narrows them to the resources of these packs.
 *  The filters adjusted (-1 any, 1 only assets whose current revision adjusts them, 0 only assets that are not adjusted) and
 *  needsReview (only assets whose current revision has entries withheld) work on the asset revisions (schema version 9); for
 *  packs they ask whether the pack has such assets. A catalogue without those tables finds no adjusted asset.
 *  Serialized as a DataNode object with the members by their names: the form of the saved searches.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetSearchQuery : public CORE::CIDataNodeSerializable
{
    public:

    CORE::CString m_text;
    bool m_prefixLastWord;
    CORE::CString::StringSet m_kinds;
    CORE::CString::StringSet m_categories;         /**< with their sub categories */
    CORE::CString::StringSet m_themes;
    CORE::CString::StringSet m_artStyles;
    CORE::CString::StringSet m_sources;            /**< store ids, "disk" */
    CORE::CString::StringSet m_sellers;
    CORE::CString::StringSet m_licenceClasses;
    CORE::CString::StringSet m_requireLicenceRestrictions;
    CORE::CString::StringSet m_excludeLicenceRestrictions;
    CORE::CString::StringSet m_formats;            /**< any format held, of the asset or its pack */
    CORE::CString::StringSet m_packFormatsOnly;    /**< packs whose formats are all among these */
    Int64 m_minAssetBytes;
    Int64 m_maxAssetBytes;
    Int64 m_minPackBytes;
    Int64 m_maxPackBytes;
    Int64 m_minTriangles;
    Int64 m_maxTriangles;
    Int64 m_minVertices;
    Int64 m_maxVertices;
    Int64 m_minTextureResolution;
    Int64 m_maxTextureResolution;
    Float64 m_minAnimationSeconds;
    Float64 m_maxAnimationSeconds;
    Int64 m_rigged;
    Int64 m_animated;
    Int64 m_hasLods;
    Int64 m_hasCollision;
    CORE::CString::StringSet m_pbrRoles;           /**< texture roles a pack has */
    CORE::CString::StringSet m_packStates;
    bool m_unclassified;                           /**< packs and assets without a category */
    CORE::CString::StringSet m_packIds;            /**< only these packs */
    CORE::CString::StringSet m_sourceItemIds;      /**< only the packs of these items of their stores (with sources: of those stores): the packs an item of a store became */
    CORE::CString::StringSet m_groups;             /**< function groups of the pack index (scenes, characters, static-models, ...): only assets that are resources of these groups */
    CORE::CString::StringSet m_subGroups;          /**< sub-groups (paths with / for nesting) of the pack index; with groups they narrow a group */
    Int64 m_adjusted;
    bool m_needsReview;
    CORE::CString::StringSet m_filePatterns;       /**< name patterns, any of them */
    bool m_filePatternsOnPath;                     /**< the patterns apply to the whole path relative to the root of the pack */
    CORE::CString::StringSet m_fileExtensions;
    Int64 m_minFileBytes;
    Int64 m_maxFileBytes;
    CORE::CString::StringSet m_fileRoles;          /**< "main", "texture", "sidecar", ... */
    CORE::CString::StringSet m_fileDigests;        /**< SHA-256 in hexadecimal */
    CORE::CString m_resultKind;
    CORE::CString m_sort;
    Int64 m_pageIndex;
    Int64 m_pageSize;
    bool m_withFacets;

    static const Int64 MaxFilePageSize;
    static const Int64 MaxFileResultWindow;

    CAssetSearchQuery( void );
    virtual ~CAssetSearchQuery() GUCEF_VIRTUAL_OVERRIDE;

    /** Every member back to its default */
    void Clear( void );

    /** Whether the query asks for files */
    bool IsFileSearch( void ) const;

    /** The file filters of the query; the packs and assets to look in are not set */
    void GetFileFilter( CAssetFileFilter& filter ) const;

    /** Whether the search can carry the query out; the message says why not */
    bool Validate( CORE::CString& message ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETSEARCHQUERY_H ? */
