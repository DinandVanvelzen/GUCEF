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

#ifndef GUCEF_PATCHER_CINSTALLSCANNER_H
#define GUCEF_PATCHER_CINSTALLSCANNER_H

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

#ifndef GUCEF_PATCHER_CRELEASEPLANNER_H
#include "gucefPATCHER_CReleasePlanner.h"
#define GUCEF_PATCHER_CRELEASEPLANNER_H
#endif /* GUCEF_PATCHER_CRELEASEPLANNER_H ? */

#ifndef GUCEF_PATCHER_IUPDATESTAGELISTENER_H
#include "gucefPATCHER_IUpdateStageListener.h"
#define GUCEF_PATCHER_IUPDATESTAGELISTENER_H
#endif /* GUCEF_PATCHER_IUPDATESTAGELISTENER_H ? */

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
 *  Scans an install (design section 6.2) into the scan results that CReleasePlanner::Plan() takes: the files below the
 *  content root, recursively, without the engine's own directory .patch at the top, with their size, modification
 *  time and SHA-256. Everything goes through the VFS.
 *
 *  A file whose record in the install state has its size and modification time (and a verified digest) is trusted:
 *  the recorded digest stands and the file is not read. Every other file is hashed, unless a set of paths of interest
 *  is given and the file is neither in it nor recorded: then its content stays unknown (UnknownDigest), which the
 *  planner never uses as a source and never touches, as the file is not the product's. In verify mode every file of
 *  interest is hashed, whatever its record says: the repair and verify use case.
 *
 *  Hashing runs on the CPU pool (settings, 'patcher.cpu'), one task per file, with a bounded number of files in
 *  flight (CORE::CFutureResultGroup). A task reads its file in chunks of the chunk size, whatever the size of the
 *  file, so the memory of a scan is bounded by the files in flight times the chunk size. A file that goes away while
 *  the scan runs is reported and given as not existing; a file that changes while it is hashed, or cannot be read,
 *  is reported and given with unknown content. None of these ends the scan. A file that is recorded and not there
 *  is given as not existing.
 *
 *  Threading: Scan() runs on the calling thread, which waits for the tasks (never from a thread of the CPU pool
 *  itself: a pool of one thread works); it returns only when no task of it runs any more. RequestCancellation() and
 *  GetProgress() are safe from any thread. The listener is called on the thread that called Scan(). One scan at a
 *  time per object.
 */
class GUCEF_PATCHER_EXPORT_CPP CInstallScanner
{
    public:

    static const CORE::CString DefaultThreadPoolName;   /**< "patcher.cpu" */
    static const UInt32 DefaultChunkSize;               /**< 1 MiB */
    static const UInt32 DefaultMaxFilesInFlight;        /**< 64 */

    struct GUCEF_PATCHER_EXPORT_CPP SSettings
    {
        CORE::CString threadPoolName;
        UInt32 threads;                     /**< workers of the pool; 0 leaves the pool as it is (a new pool: the logical cores) */
        UInt32 maxFilesInFlight;            /**< files hashed at once, at least 1 */
        UInt32 chunkSize;                   /**< bytes read at once per file, at least 4 KiB */
        bool verifyMode;                    /**< hash every file of interest, records or not */

        SSettings( void );
    };

    enum TIssueKind
    {
        ISSUE_VANISHED = 0      ,   /**< the file went away while the scan ran */
        ISSUE_CHANGED           ,   /**< the file changed while it was hashed */
        ISSUE_UNREADABLE            /**< the file is there but cannot be read */
    };

    struct GUCEF_PATCHER_EXPORT_CPP SIssue
    {
        TIssueKind kind;
        CORE::CString path;
        CORE::CString detail;

        SIssue( void );
        SIssue( TIssueKind kind, const CORE::CString& path, const CORE::CString& detail );
    };
    typedef GUCEF::vector< SIssue > TIssueVector;

    struct GUCEF_PATCHER_EXPORT_CPP SProgress
    {
        UInt32 filesListed;                 /**< files found below the content root, .patch left out */
        UInt32 filesDone;                   /**< listed files that have their result */
        UInt32 filesHashed;                 /**< files read and hashed */
        UInt32 filesTrusted;                /**< files whose record stands: not read */
        UInt32 filesNotOfInterest;          /**< files neither recorded nor of interest: not read */
        UInt32 filesMissing;                /**< recorded files that are not there */
        UInt32 issueCount;
        UInt64 bytesToHash;                 /**< the sizes of the files to hash, as listed */
        UInt64 bytesHashed;                 /**< bytes read for hashing */
        UInt64 peakChunkBufferBytes;        /**< the largest buffer one task held for file content */
        UInt64 elapsedMs;
        bool running;
        bool cancelled;

        SProgress( void );
    };

    CInstallScanner( void );

    virtual ~CInstallScanner();

    void SetSettings( const SSettings& settings );

    const SSettings& GetSettings( void ) const;

    /** The listener of the scans, not owned; GUCEF_NULL for none */
    void SetListener( IUpdateStageListener* listener );

    /** The files worth reading besides the recorded ones: the paths of the target. Empty: every file */
    void SetPathsOfInterest( const CReleaseDocumentRules::TPathSet& paths );

    /** A future whose cancellation also cancels the scan: the future of the job that runs it */
    void SetCancellationSource( const CORE::CFutureResultSource& source );

    void ClearCancellationSource( void );

    /**
     *  Scans the install
     *
     *  @param contentRoot  the VFS path of the files of the release: the install root in place, <root>/current side by side
     *  @param state        what is installed: the records whose stamps are trusted
     *  @param results      the scan, sorted by path
     *  @return false when the scan was cancelled or the root cannot be listed; the issues of single files are no failure
     */
    bool Scan( const CORE::CString& contentRoot                 ,
               const CInstallState& state                       ,
               CReleasePlanner::TScanResultVector& results      );

    /** Asks a running scan to stop: no new file is started, a file in flight stops at its next chunk */
    void RequestCancellation( void );

    bool IsCancellationRequested( void ) const;

    SProgress GetProgress( void ) const;

    /** The issues of the latest scan; read it on the thread of Scan() once it returned */
    const TIssueVector& GetIssues( void ) const;

    const CORE::CString& GetLastError( void ) const;

    static const char* IssueKindToString( TIssueKind kind );

    private:

    /** One file to hash: the task fills in the outcome, nothing else touches it while the task runs */
    struct SItem
    {
        CORE::CString path;
        CORE::CString vfsPath;
        UInt64 size;
        UInt64 modifiedUtc;
        bool ok;
        bool exists;
        bool hasIssue;
        TIssueKind issue;
        CORE::CString detail;
        CORE::CString sha256;

        SItem( void );
    };
    typedef GUCEF::vector< SItem* > TItemVector;

    CInstallScanner( const CInstallScanner& src );              /**< not implemented */
    CInstallScanner& operator=( const CInstallScanner& src );   /**< not implemented */

    bool HashItem( SItem* item );
    bool PollCancellation( void );
    void AddBytesHashed( UInt64 bytes );
    void NoteChunkBuffer( UInt64 bytes );
    void FinishItem( SItem& item, CReleasePlanner::TScanResultVector& results );
    void Notify( IUpdateStageListener::TFileEventKind kind, const CORE::CString& path, const CORE::CString& digest, const CORE::CString& detail );
    void Tick( bool force );

    SSettings m_settings;
    IUpdateStageListener* m_listener;
    CReleaseDocumentRules::TPathSet m_pathsOfInterest;
    CORE::CFutureResultSource m_cancellationSource;
    bool m_hasCancellationSource;
    bool m_cancel;
    SProgress m_progress;
    UInt64 m_startMs;
    UInt64 m_lastTickMs;
    TIssueVector m_issues;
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

#endif /* GUCEF_PATCHER_CINSTALLSCANNER_H ? */
