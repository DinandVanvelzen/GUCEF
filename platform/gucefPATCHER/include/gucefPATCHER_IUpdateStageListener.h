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

#ifndef GUCEF_PATCHER_IUPDATESTAGELISTENER_H
#define GUCEF_PATCHER_IUPDATESTAGELISTENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  What the stages of an update (CInstallScanner, CTransferStage) tell about their work while they run. A stage calls
 *  its listener only from the thread that runs the stage (the thread that called Scan() or Run()), never from a
 *  thread of a pool, so a listener needs no locks for its own state. A listener does not block: it records, or mails
 *  the news on (CProductUpdater raises events through its CTSGNotifier).
 *
 *  Every function does nothing by default.
 */
class GUCEF_PATCHER_EXPORT_CPP IUpdateStageListener
{
    public:

    enum TFileEventKind
    {
        FILE_SCAN_HASHED = 0            ,   /**< a file of the install was hashed: the digest is in 'digest' */
        FILE_SCAN_TRUSTED               ,   /**< a file matched its record by size and time: the recorded digest stands */
        FILE_SCAN_VANISHED              ,   /**< a file went away while the scan ran */
        FILE_SCAN_CHANGED               ,   /**< a file changed while it was hashed: its content is unknown */
        FILE_SCAN_UNREADABLE            ,   /**< a file is there but cannot be read: its content is unknown */
        FILE_TRANSFER_STARTED           ,   /**< a file of the plan is being brought into the stage */
        FILE_TRANSFER_PROGRESS          ,   /**< bytes of a file in flight: bytesDone of bytesTotal */
        FILE_TRANSFER_VERIFIED          ,   /**< a file is in the stage with the size and digest of the manifest */
        FILE_TRANSFER_ALREADY_STAGED    ,   /**< a file was in the stage, verified, from an earlier run: nothing was read */
        FILE_TRANSFER_RETRY             ,   /**< every source failed for a file in this round: it is tried again after a pause */
        FILE_TRANSFER_FAILED            ,   /**< a file could not be brought into the stage from any source */
        SOURCE_DEMOTED                      /**< a source served data that does not match the manifest: it is tried last for a while */
    };

    struct GUCEF_PATCHER_EXPORT_CPP SFileEvent
    {
        TFileEventKind kind;
        CORE::CString path;                 /**< relative to the install, '/' separated */
        CORE::CString source;               /**< the VFS path prefix of the source, or of the local file a copy came from */
        UInt64 bytesDone;
        UInt64 bytesTotal;
        CORE::CString digest;               /**< FILE_SCAN_HASHED, FILE_SCAN_TRUSTED: the SHA-256 */
        CORE::CString detail;               /**< why, for failures and demotions */

        SFileEvent( void );
    };

    IUpdateStageListener( void );

    virtual ~IUpdateStageListener();

    /** News about one file or source */
    virtual void OnStageFileEvent( const SFileEvent& fileEvent );

    /** A tick while the stage runs, a few times a second at most: the listener may look at the progress of the stage */
    virtual void OnStageProgress( void );

    static const char* FileEventKindToString( TFileEventKind kind );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_IUPDATESTAGELISTENER_H ? */
