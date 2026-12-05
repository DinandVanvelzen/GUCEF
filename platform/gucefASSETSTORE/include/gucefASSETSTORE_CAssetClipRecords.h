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

#ifndef GUCEF_ASSETSTORE_CASSETCLIPRECORDS_H
#define GUCEF_ASSETSTORE_CASSETCLIPRECORDS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETCATALOGUE_H
#include "gucefASSETSTORE_CAssetCatalogue.h"
#define GUCEF_ASSETSTORE_CASSETCATALOGUE_H
#endif /* GUCEF_ASSETSTORE_CASSETCATALOGUE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETRECORD_H
#include "gucefASSETSTORE_CAssetRecord.h"
#define GUCEF_ASSETSTORE_CASSETRECORD_H
#endif /* GUCEF_ASSETSTORE_CASSETRECORD_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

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
 *  The animation clips of the catalogue: the resources of the kind "animation-clip" of a pack index. A clip is no file
 *  of the pack but one that a conversion wrote into the intermediate: the path of its record is relative to the folder
 *  of the pack index document. It therefore has no row in the table assets; it is a row of pack_resources with its
 *  properties in asset_clip_props (schema version 8), both rewritten by the loader of the pack index. The store hands a
 *  clip out as a read only asset record under the id of its resource.
 *
 *  The store reads no clip file and knows nothing of their content beyond what the pack index says.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetClipRecords
{
    public:

    static const CORE::CString Kind;                /**< "animation-clip": the kind of the resource, of the asset record and of the vocabulary */
    static const CORE::CString TableName;           /**< "asset_clip_props" */
    static const CORE::CString SourceRelation;      /**< "dependsOn": the relation of a clip to the asset it was converted from */
    static const UInt32 SchemaVersion = 8;          /**< the schema version of the catalogue that has the table */

    static bool IsClipKind( const CORE::CString& kind );

    /**
     *  The path of a clip file as a logical path of the layout of its pack ("intermediate/a.clips/run.gucanim"; of a pack
     *  of the earlier layout "converted/<profile>/..."), so CPackStorageLayout::Resolve() gives its VFS path. The folder
     *  of the earlier layout is taken from where the pack index document is. Empty when the path of the record is not a
     *  safe relative path: a path of a document is never allowed to lead out of the folder of its pack.
     */
    static CORE::CString MakeLogicalPath( const CPackStorageLayout& layout          ,
                                          const CORE::CString& indexDocumentPath    ,
                                          const CORE::CString& resourcePath         );

    /**
     *  The row of the table asset_clip_props from the statistics and tags of a clip record of a pack index. 'sourceAssetId'
     *  is the id in the catalogue of the asset the clip came from, may be empty
     */
    static void MakePropsRow( const CORE::CString& clipId                   ,
                              const CORE::CString& packId                   ,
                              const CAssetCatalogue::TRow& stats            ,
                              const CORE::CString::StringVector& tags       ,
                              const CORE::CString& sourceAssetId            ,
                              CAssetCatalogue::TRow& row                    );

    /** The properties of an animation from a row of asset_clip_props */
    static void ApplyProps( const CAssetCatalogue::TRow& row, CAssetAnimationProps& props );

    /** The rows of pack_resources that are clips; with pack ids only those of these packs. No rows without the pack index tables */
    static TAssetStoreStatus SelectResources( const CAssetCatalogue& catalogue          ,
                                              const CORE::CString::StringSet& packIds   ,
                                              CAssetCatalogue::TRowVector& rows         );

    /**
     *  The clip with the id as an asset record: kind "animation-clip", originalPath the logical path of the clip file
     *  (which is also its only file), the animation properties set. NOT_FOUND when there is no such clip
     */
    static TAssetStoreStatus GetRecord( const CAssetCatalogue& catalogue, const CORE::CString& clipId, CAssetRecord& record );

    private:

    CAssetClipRecords( void );      /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETCLIPRECORDS_H ? */
