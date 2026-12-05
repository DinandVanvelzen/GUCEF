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

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H
#define GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETCATALOGUE_H
#include "gucefASSETSTORE_CAssetCatalogue.h"
#define GUCEF_ASSETSTORE_CASSETCATALOGUE_H
#endif /* GUCEF_ASSETSTORE_CASSETCATALOGUE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISION_H
#include "gucefASSETSTORE_CAssetRevision.h"
#define GUCEF_ASSETSTORE_CASSETREVISION_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISION_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#include "gucefASSETSTORE_CAssetRevisionSet.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONSET_H ? */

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
 *  The asset revisions in the catalogue (schema version 9): the tables revision_sets, asset_revisions, revision_files,
 *  asset_revision_state and pack_revision_state are a derived copy of the revision store of each pack (CAssetRevisionStore),
 *  rewritten per pack from its documents.
 *
 *  The states follow from the change sets, taken in the order of their creation: the revisions of an applied set become
 *  current, and the revision of an asset that a later applied set replaces is superseded; the revisions of a pending,
 *  cooking or failed set have the state of their set. The current revision of an asset is that of the last applied set that
 *  holds it (0 when there is none); an asset is adjusted when its current revision has content, and needs review when that
 *  set left it in "needs-review". A revision without a set document is failed.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetRevisionRecords
{
    public:

    typedef GUCEF::vector< CAssetRevisionSet > TSetVector;
    typedef GUCEF::vector< CAssetRevision > TRevisionVector;

    static const UInt32 SchemaVersion = 9;              /**< the schema version of the catalogue that has the tables */
    static const CORE::CString SetsTable;               /**< "revision_sets" */
    static const CORE::CString RevisionsTable;          /**< "asset_revisions" */
    static const CORE::CString FilesTable;              /**< "revision_files" */
    static const CORE::CString AssetStateTable;         /**< "asset_revision_state" */
    static const CORE::CString PackStateTable;          /**< "pack_revision_state" */
    static const CORE::CString OriginPublish;           /**< "revision:publish": the origin of an ingest_history entry */
    static const CORE::CString OriginMakeCurrent;       /**< "revision:make-current" */
    static const CORE::CString OriginNeedsReview;       /**< "revision:needs-review" */
    static const CORE::CString OriginRollback;          /**< "revision:rollback" */
    static const CORE::CString OriginRecover;           /**< "revision:recover" */

    /**
     *  Orders the sets by creation, gives every revision its state, and makes the rows of asset_revision_state and of
     *  pack_revision_state (none when the pack has no sets and no revisions)
     */
    static void DeriveStates( const CORE::CString& packId                   ,
                              TSetVector& sets                              ,
                              TRevisionVector& revisions                    ,
                              Int64 nowMs                                   ,
                              CAssetCatalogue::TRowVector& assetStateRows   ,
                              CAssetCatalogue::TRowVector& packStateRows    );

    static void MakeSetRow( const CAssetRevisionSet& set, CAssetCatalogue::TRow& row );
    static void SetFromRow( const CAssetCatalogue::TRow& row, CAssetRevisionSet& set );
    static void MakeRevisionRow( const CAssetRevision& revision, Int64 stateMs, CAssetCatalogue::TRow& row );
    static void MakeFileRows( const CAssetRevision& revision, CAssetCatalogue::TRowVector& rows );

    /** An entry of ingest_history for the set: the origin, the job, and in the policy the set, the author and a digest of the notes */
    static void MakeHistoryRow( const CAssetRevisionSet& set, const CORE::CString& origin, Int64 nowMs, CAssetCatalogue::TRow& row );

    /**
     *  Rewrites the rows of the pack in the five tables from the documents (in one transaction where the backend has them).
     *  The caller holds the index lock of the store. UNSUPPORTED for a catalogue without the tables
     */
    static TAssetStoreStatus RewritePack( CAssetCatalogue& catalogue        ,
                                          const CORE::CString& packId       ,
                                          const TSetVector& sets            ,
                                          const TRevisionVector& revisions  ,
                                          CORE::CString& problem            );

    private:

    CAssetRevisionRecords( void );      /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETREVISIONRECORDS_H ? */
