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

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONJOB_H
#define GUCEF_ASSETSTORE_CASSETREVISIONJOB_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#include "gucefASSETSTORE_CAssetRevisionSet.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONSET_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONSET_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREVISION_H
#include "gucefASSETSTORE_CAssetRevision.h"
#define GUCEF_ASSETSTORE_CASSETREVISION_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISION_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#include "gucefASSETSTORE_CAssetPipelineRequest.h"
#define GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H
#include "gucefASSETSTORE_CAssetServiceDocument.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEDOCUMENT_H ? */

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

class CLocalAssetStoreService;
class CIAssetConversionObserver;

/**
 *  The job of a change set of asset revisions (the pipeline job CAssetPipelineOperations::RevisionApply), run by the queue of
 *  the reprocessing in the slot of its pack. The content of its files is in the revision store already; the request carries
 *  the set ("set"), its new revisions ("revisions") and the job its files need ("jobMode", CAssetRevisionPlan).
 *
 *  The steps: the journal markers of the pack that a crash left are recovered; the base revisions are checked again (a base
 *  that is no longer current fails the set with REVISION_CONFLICT and nothing written but the failed set); the revisions get
 *  their numbers, the revision and set documents are stored with the journal marker and the catalogue rows ("stored"); the
 *  assets are regenerated with the new revisions as current (CAssetPackRegeneration::SetRevisionSet()), which puts the outputs
 *  in place and finishes the set as applied. A failure leaves the current revisions, the outputs and the previous generation
 *  as they were and finishes the set as failed with the problem. A job that the close of the service stops leaves its set
 *  stored with its journal marker: the job of the restored queue goes on with its cook. A job that runs again for a set that
 *  is stored goes on with its cook; one whose set is finished answers how it ended. While it runs the journal of the pack is
 *  held (CPrimaryAssetStore::HoldRevisionJournal()). An overlay-only set cooks nothing (CAssetPackRegeneration::SetOverlayOnly()).
 *  The result reports the room the revision store of the pack takes, and a warning is logged above
 *  CLocalAssetStoreService::GetRevisionStoreWarningBytes().
 */
class GUCEF_ASSETSTORE_PRIVATE_CPP CAssetRevisionJob
{
    public:

    static const CORE::CString ProblemTargetBaseChanged;     /**< "TARGET_BASE_CHANGED" */

    CAssetRevisionJob( CLocalAssetStoreService& service, const CORE::CString& jobId, const CAssetPipelineRequest& request,
                       CIAssetConversionObserver* observer );

    /** Runs the steps; the status of the job and its result document (with the node "revisions") */
    TAssetStoreStatus Run( CAssetServiceDocument& result );

    /** The share of the converter threads of the job and its own thread pool */
    void SetThreadShare( UInt32 threads, const CORE::CString& threadPoolName );

    /** The request of the job of a set: the set, its revisions and the job mode in the arguments */
    static void MakeRequest( const CAssetRevisionSet& set, const GUCEF::vector< CAssetRevision >& revisions, const CORE::CString& jobMode,
                             const CORE::CString& caller, bool machine, CAssetPipelineRequest& request );

    private:

    TAssetStoreStatus Fail( const CORE::CString& code, const CORE::CString& problem, bool stored, CAssetServiceDocument& result );
    TAssetStoreStatus Finish( TAssetStoreStatus status, CAssetServiceDocument& result );
    TAssetStoreStatus Interrupted( CAssetServiceDocument& result );
    void ReportStorage( CORE::CDataNode& revisionsNode );
    void Progress( const CORE::CString& text );
    void ReloadIndex( void );

    CAssetRevisionJob( const CAssetRevisionJob& src );              /**< not implemented */
    CAssetRevisionJob& operator=( const CAssetRevisionJob& src );   /**< not implemented */

    CLocalAssetStoreService& m_service;
    CORE::CString m_jobId;
    CAssetPipelineRequest m_request;
    CIAssetConversionObserver* m_observer;
    UInt32 m_threads;
    CORE::CString m_threadPoolName;
    CAssetRevisionSet m_set;
    GUCEF::vector< CAssetRevision > m_revisions;
    CORE::CString m_jobMode;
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

#endif /* GUCEF_ASSETSTORE_CASSETREVISIONJOB_H ? */
