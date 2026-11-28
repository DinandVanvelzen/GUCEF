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

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHPROGRESS_H
#define GUCEF_PATCHER_CRELEASEPUBLISHPROGRESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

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
 *  The progress of a publish of CReleasePublisher, and the request to stop it. The tasks of the publish count on it
 *  from their pool threads; any thread may read a snapshot of the counters (GetCounters()) while the publish runs, a
 *  GUI on its pulse for example. All members are safe to call from several threads at once.
 */
class GUCEF_PATCHER_EXPORT_CPP CReleasePublishProgress
{
    public:

    enum TPhase
    {
        PHASE_IDLE = 0          ,
        PHASE_SCANNING          ,   /**< listing the source and reading the meta data of its files */
        PHASE_HASHING           ,   /**< hashing the files and storing the blobs that are new */
        PHASE_WRITING_MANIFEST  ,
        PHASE_WRITING_POINTER   ,
        PHASE_DONE                  /**< the publish ended, successfully or not */
    };

    struct GUCEF_PATCHER_EXPORT_CPP SCounters
    {
        TPhase phase;
        UInt64 filesTotal;              /**< files selected by the scan */
        UInt64 filesDone;               /**< files hashed with their blob stored or found */
        UInt64 bytesTotal;              /**< the size of the files selected */
        UInt64 bytesHashed;             /**< bytes read for hashing, every pass counted */
        UInt64 blobsWritten;            /**< blobs that were new to the repository */
        UInt64 blobsReused;             /**< blobs the repository had, or another file of the release */
        UInt64 blobBytesWritten;        /**< stored bytes of the new blobs */
        UInt64 treesWritten;            /**< leaf hash files written */
        UInt64 peakChunkBufferBytes;    /**< the largest buffer a task of the publish held for file content */

        SCounters( void );
    };

    CReleasePublishProgress( void );

    ~CReleasePublishProgress();

    /** Counters to zero, the phase to idle and no cancellation */
    void Reset( void );

    SCounters GetCounters( void ) const;

    TPhase GetPhase( void ) const;

    static const char* PhaseToString( TPhase phase );

    /** Asks the publish to stop: it ends at the next chunk, writes no pointer and removes its partial files */
    void RequestCancellation( void );

    bool IsCancellationRequested( void ) const;

    void SetPhase( TPhase phase );
    void SetTotals( UInt64 files, UInt64 bytes );
    void AddFileDone( void );
    void AddBytesHashed( UInt64 bytes );
    void AddBlobWritten( UInt64 storedBytes );
    void AddBlobReused( void );
    void AddTreeWritten( void );
    void NoteChunkBuffer( UInt64 bufferBytes );

    private:

    CReleasePublishProgress( const CReleasePublishProgress& src );              /**< not implemented: shared by the tasks of a publish */
    CReleasePublishProgress& operator=( const CReleasePublishProgress& src );   /**< not implemented */

    mutable MT::CMutex m_lock;
    SCounters m_counters;
    bool m_cancellationRequested;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CRELEASEPUBLISHPROGRESS_H ? */
