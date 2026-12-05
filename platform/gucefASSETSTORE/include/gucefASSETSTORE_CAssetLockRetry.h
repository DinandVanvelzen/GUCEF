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

#ifndef GUCEF_ASSETSTORE_CASSETLOCKRETRY_H
#define GUCEF_ASSETSTORE_CASSETLOCKRETRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCANSETTINGS_H
#include "gucefASSETSTORE_CAssetStorageScanSettings.h"
#define GUCEF_ASSETSTORE_CASSETSTORAGESCANSETTINGS_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCANSETTINGS_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H
#include "gucefASSETSTORE_CIAssetConversionObserver.h"
#define GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H
#endif /* GUCEF_ASSETSTORE_CIASSETCONVERSIONOBSERVER_H ? */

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

/**
 *  The runs again of work that a busy lock ended: a lock that another thread holds for longer than the work waits for it
 *  (a main thread that stalls, a long write of the catalogue) throws timeout_exception, which is a delay and no failure.
 *  The work runs again after a pause that doubles per run, a bounded number of times, so a lock that is never let go of
 *  (a deadlock) still ends it, with a message that says so. The numbers are "lockRetries" and "lockRetryDelayMs" of the
 *  section "scan" of the settings (CAssetStorageScanSettings).
 *
 *  Only for work that may run again after a run that stopped at any of its lock waits: that is for the caller to know.
 *
 *      for ( ;; )
 *      {
 *          try { status = Work(); retry.NoteCompleted(); break; }
 *          catch ( const timeout_exception& )
 *          {
 *              status = retry.NoteTimeout();
 *              if ( ASSETSTORE_STATUS_OK == status )
 *              {
 *                  Say( retry.GetMessage() );
 *                  status = retry.Pause();
 *                  if ( ASSETSTORE_STATUS_OK == status )
 *                      continue;
 *              }
 *              message = retry.GetMessage(); break;
 *          }
 *      }
 */
class GUCEF_ASSETSTORE_PRIVATE_CPP CAssetLockRetry
{
    public:

    /**
     *  'logSubject' names the work in the log, 'noun' in the messages ("the <noun> runs again"). A lockWaitMs of 0 in the
     *  settings: the waits of the work are not the one of the settings, the messages name no time. 'cancel' (not owned, may
     *  be GUCEF_NULL) is asked whether the work was asked to stop
     */
    CAssetLockRetry( const CAssetStorageScanSettings& settings, const CORE::CString& logSubject, const CORE::CString& noun, const CIAssetConversionObserver* cancel );

    ~CAssetLockRetry();

    /** After a run that ended in a timeout_exception. OK: another run follows, after Pause(). CANCELLED or FAILED: none does; GetMessage() says why */
    TAssetStoreStatus NoteTimeout( void );

    /** Waits before the next run. OK, or CANCELLED as soon as the work is asked to stop */
    TAssetStoreStatus Pause( void );

    /** A run came to its end: said in the log when it was not the first */
    void NoteCompleted( void ) const;

    /** What the last NoteTimeout() or Pause() decided, in words */
    const CORE::CString& GetMessage( void ) const;

    private:

    bool IsCancelRequested( void ) const;

    CAssetLockRetry( const CAssetLockRetry& src );              /**< not implemented */
    CAssetLockRetry& operator=( const CAssetLockRetry& src );   /**< not implemented */

    CAssetStorageScanSettings m_settings;
    CORE::CString m_logSubject;
    CORE::CString m_noun;
    CORE::CString m_message;
    const CIAssetConversionObserver* m_cancel;
    UInt32 m_retry;
    UInt32 m_delayMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETLOCKRETRY_H ? */
