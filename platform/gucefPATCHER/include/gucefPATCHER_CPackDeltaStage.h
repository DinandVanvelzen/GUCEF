/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_PATCHER_CPACKDELTASTAGE_H
#define GUCEF_PATCHER_CPACKDELTASTAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PATCHER_CRELEASEMANIFEST_H
#include "gucefPATCHER_CReleaseManifest.h"
#define GUCEF_PATCHER_CRELEASEMANIFEST_H
#endif /* GUCEF_PATCHER_CRELEASEMANIFEST_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPLANNER_H
#include "gucefPATCHER_CReleasePlanner.h"
#define GUCEF_PATCHER_CRELEASEPLANNER_H
#endif /* GUCEF_PATCHER_CRELEASEPLANNER_H ? */

#ifndef GUCEF_PATCHER_CTRANSFERSTAGE_H
#include "gucefPATCHER_CTransferStage.h"
#define GUCEF_PATCHER_CTRANSFERSTAGE_H
#endif /* GUCEF_PATCHER_CTRANSFERSTAGE_H ? */

#ifndef GUCEF_PATCHER_CPACKDELTAPLANNER_H
#include "gucefPATCHER_CPackDeltaPlanner.h"
#define GUCEF_PATCHER_CPACKDELTAPLANNER_H
#endif /* GUCEF_PATCHER_CPACKDELTAPLANNER_H ? */

#ifndef GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#include "gucefPATCHER_CContentUpdateRegistry.h"
#define GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#endif /* GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The step of the engine that brings packs to the version of a release by deltas (notes of the delta packs, section
 *  12.5). It runs between the plan and the transfer of a job. For every pack of the release whose file the plan fetches
 *  it asks the strategy of the kind for the version of the installed pack, lets CPackDeltaPlanner decide, and when the
 *  decision is a chain: fetches the delta files through a CTransferStage of their own (so they are verified against the
 *  digests of the signed manifest, from the sources in order of preference, with retry and failover), has the strategy
 *  apply the links in order, verifies the result against the size and SHA-256 of the file entry of the pack, and puts
 *  it in the stage of the release where the main transfer finds it verified and does not read it again.
 *
 *  It never fails an update: whatever goes wrong with a delta (a link that cannot be fetched, a strategy that refuses,
 *  a result that does not have the digest, no room) leaves nothing in the stage for that pack, remembers the blobs that
 *  failed so that they are not routed over again by this object, and the main transfer fetches the base. Only a
 *  cancellation, and a required pack for which there is no strategy, stop the job.
 *
 *  The installed pack is never changed: the strategy writes beside it, in the stage. The delta files and the work files
 *  are in an auxiliary stage of their own, <root>/.patch/stage/<GetAuxiliarySequence()>, which Cleanup() removes.
 *
 *  Run() runs on the calling thread, which waits for the tasks of the transfer; it is not for a thread of the pools.
 *  RequestCancellation() and GetResults() are safe from any thread.
 */
class GUCEF_PATCHER_EXPORT_CPP CPackDeltaStage
{
    public:

    typedef CApplyJournal::TMode TApplyMode;

    /** What happened to one pack */
    class GUCEF_PATCHER_EXPORT_CPP CPackResult
    {
        public:

        CORE::CString component;
        CORE::CString target;
        CORE::CString kind;
        CPackDeltaPlanner::TAction action;
        CPackDeltaPlanner::TReason reason;
        CORE::CString installedVersion;         /**< empty when none or unknown */
        CORE::CString targetVersion;
        UInt32 linksPlanned;
        UInt32 linksApplied;
        UInt64 chainBytes;                      /**< what the chain fetches */
        UInt64 baseBytes;                       /**< what the base fetches */
        bool applied;                           /**< the pack is in the stage, made by the chain */
        bool fellBack;                          /**< a chain was decided on and failed: the base is fetched */
        CORE::CString detail;                   /**< why it fell back */

        CPackResult( void );
        CPackResult( const CPackResult& src );
        ~CPackResult();
        CPackResult& operator=( const CPackResult& src );

        /** Bytes the chain saved against the base: zero unless applied */
        UInt64 GetSavedBytes( void ) const;
    };

    typedef GUCEF::vector< CPackResult > TPackResultVector;

    CPackDeltaStage( void );
    ~CPackDeltaStage();

    /** The strategies, not owned; GUCEF_NULL for none: no pack is delivered by delta */
    void SetRegistry( const CContentUpdateRegistry* registry );

    void SetSettings( const CPackDeltaSettings& settings );

    /** How the delta files are fetched: the settings of the transfer of the job and its sources in order of preference */
    void SetTransferSettings( const CTransferStage::SSettings& settings );
    void SetSources( const CORE::CString::StringVector& sourcePrefixes );
    void SetListener( IUpdateStageListener* listener );
    void SetReadHook( ITransferReadHook* readHook );
    void SetCancellationSource( const CORE::CFutureResultSource& source );

    /** The blobs of links that failed; the owner keeps them across runs and hands them back with SetExcludedBlobs() */
    CORE::CString::StringSet GetExcludedBlobs( void ) const;
    void SetExcludedBlobs( const CORE::CString::StringSet& blobs );

    /**
     *  Brings the packs of the manifest that the plan fetches into the stage by deltas where it can
     *  @param manifest     the release
     *  @param plan         the plan of the release: only the packs whose target it fetches are looked at
     *  @param root         the VFS path of the install
     *  @param contentRoot  where the installed files are: the root, or its "current" for side by side
     *  @param sequence     the sequence of the release: the stage is <root>/.patch/stage/<sequence>
     *  @return false when the run was cancelled or a required pack has no strategy; GetLastError() says which
     */
    bool Run( const CReleaseManifest& manifest      ,
              const CReleasePlanner::SPlan& plan    ,
              const CORE::CString& root             ,
              const CORE::CString& contentRoot      ,
              UInt64 sequence                       );

    /** Asks the strategy to recover each pack of the manifest at the content root (what an interrupted update of the library left); true when none failed */
    bool RecoverPacks( const CReleaseManifest& installed, const CORE::CString& contentRoot );

    /** Removes the auxiliary stage of the release */
    void Cleanup( const CORE::CString& root, UInt64 sequence );

    void RequestCancellation( void );
    bool IsCancellationRequested( void ) const;

    TPackResultVector GetResults( void ) const;
    const CORE::CString& GetLastError( void ) const;

    /** The sequence that names the auxiliary stage of a release: the sequence with the highest bit set, which no release has */
    static UInt64 GetAuxiliarySequence( UInt64 sequence );

    private:

    CPackDeltaStage( const CPackDeltaStage& src );                  /**< not implemented */
    CPackDeltaStage& operator=( const CPackDeltaStage& src );       /**< not implemented */

    void DeliverPack( VFS::CVFS& vfs, const CReleaseComponent& component, const CReleasePack& pack, const CReleaseFileEntry& base,
                      const CORE::CString& root, const CORE::CString& contentRoot, UInt64 sequence, CPackResult& result );

    bool ApplyChain( VFS::CVFS& vfs, IContentUpdateStrategy& strategy, const CReleaseComponent& component, const CReleaseFileEntry& base,
                     const CPackDeltaPlanner::CDecision& decision, const CORE::CString& installedPath, const CORE::CString& root,
                     UInt64 sequence, CPackResult& result );

    static void RemoveStaleWork( VFS::CVFS& vfs, const CORE::CString& root, UInt64 sequence );
    void Exclude( const CORE::CString& blob );
    void ExcludeChain( const CPackDeltaPlanner::CDecision& decision );
    bool PollCancellation( void );

    const CContentUpdateRegistry* m_registry;
    CPackDeltaSettings m_settings;
    CTransferStage::SSettings m_transferSettings;
    CORE::CString::StringVector m_sources;
    IUpdateStageListener* m_listener;
    ITransferReadHook* m_readHook;
    CORE::CFutureResultSource m_cancellationSource;
    bool m_hasCancellationSource;
    bool m_cancel;
    CTransferStage* m_activeTransfer;
    CORE::CString::StringSet m_excluded;
    TPackResultVector m_results;
    CORE::CString m_lastError;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CPACKDELTASTAGE_H ? */
