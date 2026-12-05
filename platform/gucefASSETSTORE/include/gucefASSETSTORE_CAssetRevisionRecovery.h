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

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONRECOVERY_H
#define GUCEF_ASSETSTORE_CASSETREVISIONRECOVERY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONSTORE_H
#include "gucefASSETSTORE_CAssetRevisionStore.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONSTORE_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONSTORE_H ? */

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
 *  Finishes the change sets of a pack that a crash or a failure left with a journal marker in its revision store:
 *
 *  - "storing": the revision documents the set wrote are removed; the set document is kept as a failed set ("interrupted
 *    while storing") when the catalogue has the set, and removed otherwise;
 *  - "stored": a swap of the generations of the pack that did not finish is undone first (CAssetPackGenerations::Recover());
 *    the set is failed ("interrupted");
 *  - "swapped": the outputs of the set are in place: the swap is committed and the set is applied.
 *
 *  Then the marker goes, the revision rows of the pack are rewritten from the documents and an entry of ingest_history with
 *  the origin "revision:recover" is added per recovered set. Called before a job of the pack and by the reindex from the
 *  storage; the caller holds the job slot of the pack and the index lock of the store.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetRevisionRecovery
{
    public:

    static const CORE::CString ProblemInterruptedStoring;   /**< "interrupted while storing" */
    static const CORE::CString ProblemInterrupted;          /**< "interrupted" */

    CAssetRevisionRecovery( const CPackStorageLayout& layout, const CORE::CString& locationRoot );

    /**
     *  Recovers every set with a marker; 'catalogue' may be GUCEF_NULL (the files only). 'recovered' gets the number of sets,
     *  'note' what was done. OK when there was nothing to do. The marker "stored" of the set 'resumeSetId' is left alone: its job
     *  runs again from its cook
     */
    TAssetStoreStatus Recover( CAssetCatalogue* catalogue, const CORE::CString& packId, UInt32& recovered, CORE::CString& note,
                               const CORE::CString& resumeSetId = CORE::CString::Empty );

    private:

    CPackStorageLayout m_layout;
    CORE::CString m_locationRoot;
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

#endif /* GUCEF_ASSETSTORE_CASSETREVISIONRECOVERY_H ? */
