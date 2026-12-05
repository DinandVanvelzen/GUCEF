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

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONPLAN_H
#define GUCEF_ASSETSTORE_CASSETREVISIONPLAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONREQUEST_H
#include "gucefASSETSTORE_CAssetRevisionRequest.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#include "gucefASSETSTORE_CAssetRevisionSet.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONSET_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETLICENCE_H
#include "gucefASSETSTORE_CAssetLicence.h"
#define GUCEF_ASSETSTORE_CASSETLICENCE_H
#endif /* GUCEF_ASSETSTORE_CASSETLICENCE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#include "gucefASSETSTORE_CAssetAdjustmentKindTable.h"
#define GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#include "gucefASSETSTORE_CAssetTargetTable.h"
#define GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGETTABLE_H ? */

#ifndef GUCEF_ASSETSTORE_ETYPES_H
#include "gucefASSETSTORE_ETypes.h"
#define GUCEF_ASSETSTORE_ETYPES_H
#endif /* GUCEF_ASSETSTORE_ETYPES_H ? */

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
 *  What a publication or a make-current request would do to the assets of its pack, worked out without changing anything:
 *  the new revision of every asset with its files, the difference of each file with the current revision ("added",
 *  "changed", "removed", "unchanged"), the content the store does not hold yet (the missing objects, by SHA-256), the job the
 *  change needs (the strongest effect of the kinds of the files that change) and the licence the revisions inherit from
 *  their pack.
 *
 *  The plan is stateless: its digest is the SHA-256 of a canonical text of the base revisions, the files, the missing objects,
 *  the job and the licence. An apply works the plan out again and compares the digest with that of its preview.
 *
 *  A request is refused as a whole: notes that are empty or too long, an asset of another pack, a file that breaks the rules
 *  of its kind or a path rule (CAssetRevisionWriter), a machine caller on a pack with noMachineLearning, a revision to make
 *  current that the store does not have, or a publication that changes no file. A base revision that is not current
 *  any more is a conflict (REVISION_CONFLICT) with the current revision of each such asset.
 */
class GUCEF_ASSETSTORE_PRIVATE_CPP CAssetRevisionPlan
{
    public:

    typedef GUCEF::vector< CAssetRevision > TRevisionVector;
    typedef GUCEF::map< CORE::CString, UInt64 > TObjectMap;

    static const CORE::CString ProblemRevisionConflict;     /**< "REVISION_CONFLICT" */
    static const CORE::CString ProblemPreviewStale;         /**< "PREVIEW_STALE" */
    static const CORE::CString ProblemLicenceRestricted;    /**< "LICENCE_RESTRICTED" */
    static const CORE::CString ProblemInvalidNotes;         /**< "INVALID_NOTES" */
    static const CORE::CString ProblemNoChange;             /**< "NO_CHANGE" */
    static const CORE::CString ProblemNotInPack;            /**< "NOT_IN_PACK" */
    static const CORE::CString ProblemUnknownRevision;      /**< "UNKNOWN_REVISION" */

    static const CORE::CString JobIntermediate;     /**< "intermediate": the intermediate of the assets is made again, and cooked */
    static const CORE::CString JobTarget;           /**< "target": the assets are cooked again from their intermediate */
    static const CORE::CString JobOverlay;          /**< "overlay": only target files change; their bases are checked and the assets cooked again */
    static const CORE::CString JobNone;             /**< "none": no file changes (a make-current of the same files) */

    CAssetRevisionPlan( CPrimaryAssetStore& store, const CAssetAdjustmentKindTable& kinds, const CAssetTargetTable& targets );

    /**
     *  Works the plan of the request out; 'makeCurrent' for SetCurrentRevision(). 'licence' is that of the pack. 'document'
     *  gets the preview (see the class); on a refusal it holds what was found so far with "problemCode" and "problem"
     */
    TAssetStoreStatus Build( const CAssetRevisionRequest& request, bool makeCurrent, const CAssetLicence& licence, CORE::CDataNode& document );

    const CORE::CString& GetProblemCode( void ) const;
    const CORE::CString& GetProblem( void ) const;
    const CORE::CString& GetDigest( void ) const;
    const CORE::CString& GetJobMode( void ) const;

    /** The set the request makes: pack, kind, notes, group, base revisions and asset paths; no id, author or state */
    const CAssetRevisionSet& GetSet( void ) const;

    /** The new revisions with their numbers, parents, paths and files */
    const TRevisionVector& GetRevisions( void ) const;

    /** The content the store does not hold: SHA-256 to size */
    const TObjectMap& GetMissingObjects( void ) const;

    /** The paths of the assets in the pack, the scope of the job */
    void GetAssetGlobs( CORE::CString::StringVector& globs ) const;

    /** The storage of the pack */
    const CORE::CString& GetRootPath( void ) const;
    const CORE::CString& GetLocationRoot( void ) const;

    private:

    TAssetStoreStatus Refuse( TAssetStoreStatus status, const CORE::CString& code, const CORE::CString& text, CORE::CDataNode& document );

    CAssetRevisionPlan( const CAssetRevisionPlan& src );              /**< not implemented */
    CAssetRevisionPlan& operator=( const CAssetRevisionPlan& src );   /**< not implemented */

    CPrimaryAssetStore& m_store;
    const CAssetAdjustmentKindTable& m_kinds;
    const CAssetTargetTable& m_targets;
    CAssetRevisionSet m_set;
    TRevisionVector m_revisions;
    TObjectMap m_missing;
    CORE::CString m_jobMode;
    CORE::CString m_digest;
    CORE::CString m_problemCode;
    CORE::CString m_problem;
    CORE::CString m_rootPath;
    CORE::CString m_locationRoot;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETREVISIONPLAN_H ? */
