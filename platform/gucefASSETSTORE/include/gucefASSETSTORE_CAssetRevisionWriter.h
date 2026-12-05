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

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H
#define GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONSTORE_H
#include "gucefASSETSTORE_CAssetRevisionStore.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONSTORE_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#include "gucefASSETSTORE_CAssetAdjustmentKindTable.h"
#define GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#include "gucefASSETSTORE_CAssetTargetTable.h"
#define GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGETTABLE_H ? */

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

/**
 *  Stores the change sets of a pack in its revision store (CAssetRevisionStore) and decides where an adjustment file is
 *  materialised, under the path rules:
 *
 *  - an entry has a kind of the kind table, the tier and target of that kind, a target that is enabled, a path that is a
 *    safe relative name, matches the placement of the kind for its asset and one of its file name patterns, a size within
 *    the limit of the kind, a SHA-256 (none for an entry that removes) and, for a target entry, the cooker of its target;
 *  - the place of an entry is the folder of the asset in the intermediate area ("<intermediate>/<folder of the asset path>")
 *    or the cooked folder of the asset in the area of its target ("<target area>/<asset path without extension>"). The path
 *    is resolved through CPackStorageLayout::SplitAreaPath() and refused (problem code UNSAFE_PATH, logged) unless its area
 *    is the intermediate area or the area of an enabled target, of this pack, below the place of the asset. Nothing is ever
 *    written to the original, staging, generations or another area.
 *
 *  StoreSet() writes the journal marker "storing", places the objects, writes the revision documents and the set document.
 *  RecordStored() rewrites the revision rows of the pack in the catalogue and moves the marker to "stored"; FinishSet() ends a
 *  set (applied or failed), rewrites the rows, adds the entry of ingest_history and removes the marker. A failure leaves the
 *  marker for CAssetRevisionRecovery. The caller holds the job slot of the pack and, for the catalogue, the index lock.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetRevisionWriter
{
    public:

    static const CORE::CString ProblemUnsafePath;       /**< "UNSAFE_PATH" */
    static const CORE::CString ProblemUnknownKind;      /**< "UNKNOWN_KIND" */
    static const CORE::CString ProblemKindMismatch;     /**< "KIND_MISMATCH": the tier, target or cooker of the entry is not that of its kind */
    static const CORE::CString ProblemPathPattern;      /**< "PATH_PATTERN": the path does not fit the placement or the file names of the kind */
    static const CORE::CString ProblemTooLarge;         /**< "TOO_LARGE" */
    static const CORE::CString ProblemInvalidDigest;    /**< "INVALID_DIGEST" */
    static const CORE::CString ProblemInvalidRevision;  /**< "INVALID_REVISION": the asset, the revision number or the entries of a revision */
    static const CORE::CString ProblemMissingObject;    /**< "MISSING_OBJECT": the content of an entry is neither in the store nor in the source folder */

    CAssetRevisionWriter( const CPackStorageLayout& layout                  ,
                          const CORE::CString& locationRoot                 ,
                          const CAssetAdjustmentKindTable& kinds            ,
                          const CAssetTargetTable& targets                  );

    CAssetRevisionStore& GetStore( void );

    /** The file name of the asset without its extension: what "{stem}" of a placement stands for */
    static CORE::CString GetAssetStem( const CORE::CString& assetPath );

    /**
     *  The folder of the cooked files of the asset below the folder of the pack in the area of a target, as the cookers name
     *  it: the asset path without its extension, every part a safe file name (the characters " \ : * ? < > | & ' and control
     *  characters become '_', blanks at both ends and dots at the end go, an empty part is "_")
     */
    static CORE::CString GetTargetPlace( const CORE::CString& assetPath );

    /** The VFS path the entry of the asset is materialised at, after the path rules */
    TAssetStoreStatus ResolveEntryPath( const CORE::CString& assetPath      ,
                                        const CAssetRevisionEntry& entry    ,
                                        CORE::CString& vfsPath              ,
                                        CORE::CString& problemCode          ,
                                        CORE::CString& problem              ) const;

    /** Whether the entry of the asset follows the rules of its kind and resolves to a place it may be written to */
    TAssetStoreStatus ValidateEntry( const CORE::CString& assetPath     ,
                                     const CAssetRevisionEntry& entry   ,
                                     CORE::CString& problemCode         ,
                                     CORE::CString& problem             ) const;

    /** Whether the revision has an asset id, a safe asset path, a number above 0, entries with distinct keys that all validate */
    TAssetStoreStatus ValidateRevision( const CAssetRevision& revision, CORE::CString& problemCode, CORE::CString& problem ) const;

    /**
     *  Stores the set with its revisions: validates them, gives the set its asset paths and new revisions, writes the journal
     *  marker "storing", places the content of the entries that the store does not have from "<sourceVfsFolder>/<sha256>"
     *  (moved with 'moveSources', copied otherwise), writes the revision documents and the set document. The revisions get
     *  the pack and set id of the set and their documentDigest.
     */
    TAssetStoreStatus StoreSet( CAssetRevisionSet& set                          ,
                                CAssetRevisionStore::TRevisionVector& revisions ,
                                const CORE::CString& sourceVfsFolder            ,
                                bool moveSources                                ,
                                CORE::CString& problemCode                      ,
                                CORE::CString& problem                          );

    /** Rewrites the revision rows of the pack from its documents and moves the marker of the set to "stored" */
    TAssetStoreStatus RecordStored( CAssetCatalogue& catalogue, const CAssetRevisionSet& set, CORE::CString& problem );

    /** Moves the marker of the set to another state (CAssetRevisionStore::JournalSwapped) */
    TAssetStoreStatus MarkJournal( const CAssetRevisionSet& set, const CORE::CString& state, CORE::CString& problem );

    /**
     *  Ends the set in its state (applied or failed, with the problem): writes the set document, rewrites the revision rows of
     *  the pack, adds an entry of ingest_history with the origin, and removes the marker
     */
    TAssetStoreStatus FinishSet( CAssetCatalogue& catalogue, const CAssetRevisionSet& set, const CORE::CString& origin, CORE::CString& problem );

    /**
     *  Records whether the current revisions of assets need review after a cook applied their target entries: the assets
     *  in 'needsReview' had an entry withheld, those in 'reviewed' had none. The document of the applied set that made the
     *  current revision of each asset gets the asset in or out of its needsReviewAssets; when a document changed the revision
     *  rows of the pack are rewritten, and the assets that start to need review get an entry of ingest_history with the origin
     *  "revision:needs-review" and the job. 'changed' tells whether a document changed. The caller holds the index lock
     */
    TAssetStoreStatus RecordReviewState( CAssetCatalogue& catalogue                      ,
                                         const CORE::CString& packId                     ,
                                         const CORE::CString::StringSet& needsReview     ,
                                         const CORE::CString::StringSet& reviewed        ,
                                         const CORE::CString& jobId                      ,
                                         bool& changed                                   ,
                                         CORE::CString& problem                          );

    /** Rewrites the revision rows of the pack in the catalogue from the documents of its revision store */
    static TAssetStoreStatus RewriteCatalogue( CAssetCatalogue& catalogue, const CAssetRevisionStore& store, const CORE::CString& packId, CORE::CString& problem );

    private:

    TAssetStoreStatus Refuse( const CORE::CString& code, const CORE::CString& text, CORE::CString& problemCode, CORE::CString& problem, TAssetStoreStatus status = ASSETSTORE_STATUS_INVALID_ARGUMENT ) const;

    CPackStorageLayout m_layout;
    CORE::CString m_locationRoot;
    const CAssetAdjustmentKindTable& m_kinds;
    const CAssetTargetTable& m_targets;
    CAssetRevisionStore m_store;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETREVISIONWRITER_H ? */
