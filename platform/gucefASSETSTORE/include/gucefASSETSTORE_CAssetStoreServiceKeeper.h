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

#ifndef GUCEF_ASSETSTORE_CASSETSTORESERVICEKEEPER_H
#define GUCEF_ASSETSTORE_CASSETSTORESERVICEKEEPER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTIMER_H
#include "CTimer.h"
#define GUCEF_CORE_CTIMER_H
#endif /* GUCEF_CORE_CTIMER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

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
 *  Keeps a service usable for an unattended process: opens it again while it is not open (not paired yet, no credential
 *  store, a settings or contract fault that a new file may cure) and opens it anew when its connection failed for good
 *  (ConnectionStateChangedEvent with the code FAILED: a refused link or Hello, the credentials may have been renewed by a
 *  pairing since). The attempts back off from retryBaseMs, doubling up to retryMaxMs, and start again from retryBaseMs once
 *  the service is usable. Drops the connection recovers from by itself (RECONNECTING) are left to it.
 *  A problem is logged when it is new, a repeat of the same problem only at a low level.
 *  Threading: the timer and the connection events on the pulse generator; an attempt (Close() and Open(), which block for
 *  up to the connect timeout of a remote service) runs as a task of the thread pool of the task manager, one at a time, so
 *  the pulse thread keeps serving meanwhile. Stop() waits for an attempt that runs.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetStoreServiceKeeper : public CORE::CObserver
{
    public:

    CAssetStoreServiceKeeper( const TAssetStoreServicePtr& service, const CORE::PulseGeneratorPtr& pulseGenerator, UInt32 retryBaseMs, UInt32 retryMaxMs );

    virtual ~CAssetStoreServiceKeeper() GUCEF_VIRTUAL_OVERRIDE;

    /** Watches the service from now on; when it is not usable the first attempt is made on the next tick */
    void Start( void );

    void Stop( void );

    /** Open, and its connection (if any) did not fail for good */
    bool IsUsable( void ) const;

    /** The attempts made to open the service */
    UInt32 GetAttemptCount( void ) const;

    /** The wait before the next attempt when the service is not usable */
    UInt32 GetRetryDelayMs( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CAssetStoreServiceKeeper > TEventCallback;

    CAssetStoreServiceKeeper( const CAssetStoreServiceKeeper& src );                /**< not implemented */
    CAssetStoreServiceKeeper& operator=( const CAssetStoreServiceKeeper& src );     /**< not implemented */

    void Attempt( void );
    void FinishAttempt( void );
    bool RunAttempt( void );
    void ScheduleRetry( void );
    void Report( const CORE::CString& problem );
    void OnTimer( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnConnectionState( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    static UInt64 NowMs( void );

    TAssetStoreServicePtr m_service;
    CORE::CTimer m_timer;
    UInt32 m_retryBaseMs;
    UInt32 m_retryMaxMs;
    UInt32 m_delayMs;
    UInt64 m_nextAttemptMs;
    UInt32 m_attempts;
    bool m_failed;
    bool m_attempting;
    bool m_closeFirst;                  /**< set before an attempt is queued, read by it */
    TAssetStoreStatus m_attemptStatus;  /**< written by the attempt, read once its future is ready */
    CORE::CFutureResult m_attemptFuture;
    bool m_started;
    CORE::CString m_lastProblem;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETSTORESERVICEKEEPER_H ? */
