/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_PATCHER_CTRANSFERSTAGE_H
#define GUCEF_PATCHER_CTRANSFERSTAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTSOURCE_H
#include "gucefCORE_CFutureResultSource.h"
#define GUCEF_CORE_CFUTURERESULTSOURCE_H
#endif /* GUCEF_CORE_CFUTURERESULTSOURCE_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_CORE_CJOBRETRYPOLICY_H
#include "gucefCORE_CJobRetryPolicy.h"
#define GUCEF_CORE_CJOBRETRYPOLICY_H
#endif /* GUCEF_CORE_CJOBRETRYPOLICY_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPLANNER_H
#include "gucefPATCHER_CReleasePlanner.h"
#define GUCEF_PATCHER_CRELEASEPLANNER_H
#endif /* GUCEF_PATCHER_CRELEASEPLANNER_H ? */

#ifndef GUCEF_PATCHER_CAPPLYJOURNAL_H
#include "gucefPATCHER_CApplyJournal.h"
#define GUCEF_PATCHER_CAPPLYJOURNAL_H
#endif /* GUCEF_PATCHER_CAPPLYJOURNAL_H ? */

#ifndef GUCEF_PATCHER_IUPDATESTAGELISTENER_H
#include "gucefPATCHER_IUpdateStageListener.h"
#define GUCEF_PATCHER_IUPDATESTAGELISTENER_H
#endif /* GUCEF_PATCHER_IUPDATESTAGELISTENER_H ? */

#ifndef GUCEF_PATCHER_ITRANSFERREADHOOK_H
#include "gucefPATCHER_ITransferReadHook.h"
#define GUCEF_PATCHER_ITRANSFERREADHOOK_H
#endif /* GUCEF_PATCHER_ITRANSFERREADHOOK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE { class CRateLimiter; }
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The transfer stage (design section 6.4): brings a verified copy of every file a plan needs into the stage that
 *  CApplyTransaction::Begin() expects, <install root>/.patch/stage/<sequence>/<path>. In place those are the files of
 *  the FETCH and LOCAL_COPY operations; side by side the stage is the whole target tree, so the files the plan keeps,
 *  moves or gives other attributes are copied from <root>/current as well.
 *
 *  Sources: the release is read from a list of VFS path prefixes in order of preference, each of which holds the
 *  files of the release by their install-relative path (the release view of vfspluginPATCHER, a mirror, a plain
 *  directory). The stage never sees blobs, URLs or transports. A LOCAL_COPY reads the installed file, a known local
 *  copy or the staged result of the FETCH of the same content; when that copy does not verify the file is fetched
 *  from the sources instead.
 *
 *  Per file the pipeline is: read in chunks -> write <path>.part in the stage -> verify size and SHA-256 against
 *  the manifest entry -> rename atomically to the final name. A file that is in the stage already with the size and
 *  digest of the entry is not read again: an interrupted transfer converges after a crash or restart. A source that
 *  serves bytes that do not verify is demoted (tried after the others for the demotion period) and the next source
 *  is tried before the first is tried again; read errors are retried in rounds with the backoff and jitter of the
 *  retry policy. Nothing that did not verify is ever given its final name, and partial files are removed on every
 *  failure and on cancellation. Content that several paths need is fetched once: the planner makes the other paths
 *  LOCAL_COPY operations from the staged FETCH, which this stage carries out after the fetches.
 *
 *  Limits: at most maxParallelFiles files at once on the I/O pool ('patcher.io'), one chunk buffer of at most the
 *  chunk size per file, an optional bandwidth cap (CORE::CRateLimiter, over all reads from sources), and a check of
 *  the free space of the install volume before anything is written (the plan's bytes plus a safety margin; when the
 *  volume cannot tell, the stage goes on and says so in the progress). Pause() stops the admission of new files,
 *  Resume() lets it go on.
 *
 *  Threading: Run() runs on the calling thread, which waits for the tasks (never from a thread of the I/O pool
 *  itself); it returns only when no task of it runs any more. Pause(), Resume(), RequestCancellation(),
 *  GetProgress() and GetSourceHealth() are safe from any thread. The listener is called on the thread of Run(). One
 *  run at a time per object.
 */
class GUCEF_PATCHER_EXPORT_CPP CTransferStage
{
    public:

    typedef CApplyJournal::TMode TApplyMode;

    static const CORE::CString DefaultThreadPoolName;       /**< "patcher.io" */
    static const UInt32 DefaultMaxParallelFiles;            /**< 4 */
    static const UInt32 DefaultChunkSize;                   /**< 1 MiB */
    static const UInt64 DefaultFreeSpaceMarginBytes;        /**< 64 MiB */
    static const UInt64 DefaultSourceDemotionMs;            /**< 5 minutes */
    static const CORE::CString PartSuffix;                  /**< ".part" */

    struct GUCEF_PATCHER_EXPORT_CPP SSettings
    {
        CORE::CString threadPoolName;
        UInt32 threads;                         /**< workers of the pool; 0 leaves the pool as it is (a new pool: as many as maxParallelFiles) */
        UInt32 maxParallelFiles;                /**< files in flight, at least 1 */
        UInt32 chunkSize;                       /**< bytes read at once per file, at least 4 KiB */
        UInt64 bandwidthLimitBytesPerSecond;    /**< over all reads from sources; 0 is unlimited */
        CORE::CJobRetryPolicy retryPolicy;      /**< rounds over the sources per file, backoff and jitter between them */
        UInt64 sourceDemotionMs;                /**< how long a source that served bad data is tried last */
        UInt64 freeSpaceMarginBytes;            /**< what must stay free on the volume besides what the stage writes */
        bool checkFreeSpace;

        SSettings( void );
    };

    /** What is known about a source: kept across runs by the owner (CProductUpdater) */
    struct GUCEF_PATCHER_EXPORT_CPP SSourceHealth
    {
        CORE::CString prefix;
        UInt32 consecutiveFailures;             /**< since the last file it served */
        UInt32 transientFailures;               /**< read errors */
        UInt32 verificationFailures;            /**< files whose bytes did not match the manifest */
        UInt32 missingFiles;                    /**< files it does not have */
        UInt32 filesServed;
        UInt64 bytesServed;
        UInt64 demotedUntilMs;                  /**< monotonic time; 0 for not demoted */
        UInt64 lastFailureMs;
        UInt64 lastVerificationFailureMs;
        CORE::CString lastError;

        SSourceHealth( void );
        explicit SSourceHealth( const CORE::CString& prefix );
        bool IsDemoted( UInt64 nowMs ) const;
    };
    typedef GUCEF::vector< SSourceHealth > TSourceHealthVector;

    enum TFailure
    {
        FAILURE_NONE = 0        ,
        FAILURE_CANCELLED       ,
        FAILURE_BAD_INPUT       ,   /**< no install root, a path of the plan that is not safe, no stage directory */
        FAILURE_NO_SPACE        ,   /**< the volume has too little free space for the plan */
        FAILURE_FILES_FAILED        /**< a file could not be brought into the stage from any source */
    };

    struct GUCEF_PATCHER_EXPORT_CPP SProgress
    {
        UInt32 filesTotal;
        UInt32 filesDone;                       /**< in the stage, verified */
        UInt32 filesFetched;                    /**< read from a source */
        UInt32 filesCopiedLocally;              /**< copied from the install, a known copy or the stage */
        UInt32 filesAlreadyStaged;              /**< found verified in the stage: nothing read */
        UInt32 filesFailed;
        UInt32 filesInFlight;
        UInt64 bytesTotal;                      /**< the content of every file of the run */
        UInt64 bytesDone;                       /**< of files in the stage or on their way there */
        UInt64 bytesFromSources;                /**< read from sources, every attempt counted */
        UInt64 bytesCopiedLocally;
        UInt32 retries;                         /**< rounds over the sources after the first */
        UInt32 transientFailures;
        UInt32 verificationFailures;
        UInt64 peakChunkBufferBytes;            /**< the largest buffer one task held for file content */
        Float64 bytesPerSecond;                 /**< bytes from sources and local copies per second since the start */
        UInt64 elapsedMs;
        bool freeSpaceKnown;
        UInt64 freeSpaceBytes;
        UInt64 requiredBytes;                   /**< what the run writes: the files not staged yet */
        bool running;
        bool paused;
        bool cancelled;

        SProgress( void );
    };

    struct GUCEF_PATCHER_EXPORT_CPP SFileFailure
    {
        CORE::CString path;
        CORE::CString detail;

        SFileFailure( void );
        SFileFailure( const CORE::CString& path, const CORE::CString& detail );
    };
    typedef GUCEF::vector< SFileFailure > TFileFailureVector;

    CTransferStage( void );

    virtual ~CTransferStage();

    void SetSettings( const SSettings& settings );

    const SSettings& GetSettings( void ) const;

    /** The sources in order of preference; the health of a prefix that was known already is kept */
    void SetSources( const CORE::CString::StringVector& sourcePrefixes );

    /** The sources with what is known of them, in order of preference */
    void SetSourceHealth( const TSourceHealthVector& sources );

    TSourceHealthVector GetSourceHealth( void ) const;

    /** The listener of the runs, not owned; GUCEF_NULL for none */
    void SetListener( IUpdateStageListener* listener );

    /** A hook before every read from a source, not owned; GUCEF_NULL for none */
    void SetReadHook( ITransferReadHook* readHook );

    /** A future whose cancellation also cancels the run: the future of the job that runs it */
    void SetCancellationSource( const CORE::CFutureResultSource& source );

    void ClearCancellationSource( void );

    /**
     *  Brings the files of the plan into the stage of the sequence
     *
     *  @param plan         from CReleasePlanner::Plan(); its conflicts are the apply's to refuse
     *  @param installRoot  the VFS path of the install (a writeable mount)
     *  @param sequence     the target sequence: the stage is <root>/.patch/stage/<sequence>
     *  @param mode         in place: the FETCH and LOCAL_COPY files; side by side: every file of the target
     *  @return true when every file is in the stage, verified; see GetFailure() otherwise
     */
    bool Run( const CReleasePlanner::SPlan& plan    ,
              const CORE::CString& installRoot      ,
              UInt64 sequence                       ,
              TApplyMode mode                       );

    /** Stops the admission of new files; files in flight go on */
    void Pause( void );

    void Resume( void );

    bool IsPaused( void ) const;

    /** Asks a running transfer to stop: nothing new starts, a file in flight stops at its next chunk and its partial file goes */
    void RequestCancellation( void );

    bool IsCancellationRequested( void ) const;

    SProgress GetProgress( void ) const;

    TFailure GetFailure( void ) const;

    const CORE::CString& GetLastError( void ) const;

    /** The files that failed in the latest run; read it on the thread of Run() once it returned */
    const TFileFailureVector& GetFailedFiles( void ) const;

    /** Whether an operation of the mode needs a file in the stage */
    static bool NeedsStagedFile( TApplyMode mode, CReleasePlanner::TOperationType type );

    static const char* FailureToString( TFailure failure );

    private:

    enum TItemOutcome
    {
        ITEM_PENDING = 0        ,
        ITEM_ALREADY_STAGED     ,
        ITEM_COPIED_LOCALLY     ,
        ITEM_FETCHED            ,
        ITEM_FAILED             ,
        ITEM_CANCELLED
    };

    enum TAttempt
    {
        ATTEMPT_OK = 0          ,
        ATTEMPT_NOT_FOUND       ,
        ATTEMPT_TRANSIENT       ,
        ATTEMPT_MISMATCH        ,
        ATTEMPT_WRITE_FAILED    ,
        ATTEMPT_CANCELLED
    };

    /** One file to stage: the task fills in the outcome, the job thread reads it once the task is done */
    struct SItem
    {
        CORE::CString path;
        UInt64 size;
        CORE::CString sha256;
        CORE::CString localVfsPath;             /**< where a local copy reads from; empty for none */
        bool afterFetches;                      /**< the local copy reads a staged fetch: it runs in the second wave */
        CORE::CString stagedVfsPath;
        CORE::CString partVfsPath;
        UInt64 bytesDone;                       /**< under the lock of the stage */
        TItemOutcome outcome;
        CORE::CString servedBy;
        CORE::CString detail;

        SItem( void );
    };
    typedef GUCEF::vector< SItem* > TItemVector;

    CTransferStage( const CTransferStage& src );                /**< not implemented */
    CTransferStage& operator=( const CTransferStage& src );     /**< not implemented */

    bool RunItem( SItem* item );
    TAttempt CopyAndVerify( SItem& item, const CORE::CString& fromVfsPath, Int32 sourceIndex, CORE::CString& error );
    bool IsStagedAndVerified( SItem& item );
    bool PlaceStagedFile( SItem& item, CORE::CString& error );
    bool WaitBackoff( UInt32 round );
    bool AcquireBandwidth( UInt32 bytes );
    void SourceOrder( const GUCEF::set< UInt32 >& mismatchedHere, GUCEF::vector< UInt32 >& order ) const;
    void NoteSourceOutcome( UInt32 sourceIndex, TAttempt attempt, UInt64 bytes, const CORE::CString& path, const CORE::CString& error );
    bool RunWave( TItemVector& wave, CORE::ThreadPoolPtr& pool );
    void FinishItem( SItem& item );
    bool CheckFreeSpace( const CORE::CString& installRoot, UInt64 requiredBytes );
    bool PrepareStageDirectory( const CORE::CString& stageDir, const TItemVector& items );
    bool PollCancellation( void );
    void AddItemBytes( SItem& item, UInt64 bytes, bool fromSource );
    void ResetItemBytes( SItem& item );
    void NoteChunkBuffer( UInt64 bytes );
    void QueueEvent( const IUpdateStageListener::SFileEvent& fileEvent );
    void DeliverEvents( void );
    void Notify( IUpdateStageListener::TFileEventKind kind, const SItem& item, const CORE::CString& source, const CORE::CString& detail );
    void Tick( bool force, const TItemVector& running );
    void Fail( TFailure failure, const CORE::CString& error );

    SSettings m_settings;
    TSourceHealthVector m_sources;
    IUpdateStageListener* m_listener;
    ITransferReadHook* m_readHook;
    CORE::CFutureResultSource m_cancellationSource;
    bool m_hasCancellationSource;
    bool m_cancel;
    bool m_paused;
    CORE::CRateLimiter* m_rateLimiter;
    CORE::CString m_partSuffix;
    SProgress m_progress;
    UInt64 m_startMs;
    UInt64 m_lastTickMs;
    TFailure m_failure;
    CORE::CString m_lastError;
    TFileFailureVector m_failedFiles;
    GUCEF::vector< IUpdateStageListener::SFileEvent > m_pendingEvents;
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

#endif /* GUCEF_PATCHER_CTRANSFERSTAGE_H ? */
