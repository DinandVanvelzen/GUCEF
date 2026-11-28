/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CFLEETHUBSERVICE_H
#define GUCEF_PRODMAN_CFLEETHUBSERVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_COMCORE_CRPCSERVICEIMPL_H
#include "gucefCOMCORE_CRpcServiceImpl.h"
#define GUCEF_COMCORE_CRPCSERVICEIMPL_H
#endif /* GUCEF_COMCORE_CRPCSERVICEIMPL_H ? */

#ifndef GUCEF_COMCORE_CTRPCMETHODHANDLER_H
#include "gucefCOMCORE_CTRpcMethodHandler.h"
#define GUCEF_COMCORE_CTRPCMETHODHANDLER_H
#endif /* GUCEF_COMCORE_CTRPCMETHODHANDLER_H ? */

#ifndef GUCEF_COMCORE_CRPCHOST_H
#include "gucefCOMCORE_CRpcHost.h"
#define GUCEF_COMCORE_CRPCHOST_H
#endif /* GUCEF_COMCORE_CRPCHOST_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCOORDINATOR_H
#include "gucefPRODMAN_CFleetCoordinator.h"
#define GUCEF_PRODMAN_CFLEETCOORDINATOR_H
#endif /* GUCEF_PRODMAN_CFLEETCOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODEORDERSTATUS_H
#include "gucefPRODMAN_CFleetNodeOrderStatus.h"
#define GUCEF_PRODMAN_CFLEETNODEORDERSTATUS_H
#endif /* GUCEF_PRODMAN_CFLEETNODEORDERSTATUS_H ? */

#ifndef GUCEF_PRODMAN_CIFLEETACCESSPOLICY_H
#include "gucefPRODMAN_CIFleetAccessPolicy.h"
#define GUCEF_PRODMAN_CIFLEETACCESSPOLICY_H
#endif /* GUCEF_PRODMAN_CIFLEETACCESSPOLICY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The hub side of the calls of nodes: the service gucef.patch.Fleet over a fleet coordinator.
 *
 *  - Announce: the node joins (or updates) the coordinator as an approved, connected node; the coordinator queues the
 *    commands that follow from it, which CFleetHubDispatcher sends.
 *  - ReportStatus: the state of the node in an order, as the coordinator takes it. ok is false only when the
 *    coordinator ignored the report (an unknown order, an order that does not address the node, an impossible
 *    transition); a report of the state recorded already is ok (a progress update). The progress in bytes is kept per
 *    node and order until the node reaches a terminal state (GetNodeProgress()).
 *  - GetPendingOrders: the pull path, CFleetCoordinator::GetPendingActions(): the same answer every time.
 *
 *  Every call is checked against the access policy first: the principal must be a verified machine, the machine id of
 *  the request must be that machine (PERMISSION_DENIED otherwise, so a node cannot speak for another), and the machine
 *  must be approved. A machine the coordinator knows that is no longer approved is recorded so, which aborts its part
 *  of open orders that did not apply yet.
 *
 *  Threading: the handlers run on RPC handler threads (the thread pool is recommended) while the application pumps the
 *  coordinator. Every access to the coordinator holds the coordinator lock the application gives, which the application
 *  and CFleetHubDispatcher hold for theirs too. A handler waits at most the lock wait time for it and answers
 *  UNAVAILABLE when it did not get it (the node tries again), so a call is answered within a bound however long the
 *  coordinator is busy. Handler work under the lock is the coordinator call only.
 *
 *  Neither the coordinator, nor its lock, nor the policy is owned: the application owns them and they outlive the
 *  service.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetHubService : public COMCORE::CRpcServiceImpl
{
    public:

    typedef COMCORE::CTRpcMethodHandler< CFleetHubService > THandler;

    static const UInt32 DefaultLockWaitTimeoutMs = 2000;
    static const UInt32 DefaultPollIntervalSecs = 60;
    static const UInt32 MaxProgressEntries = 65536;

    CFleetHubService( CFleetCoordinator& coordinator        ,
                      MT::CMutex& coordinatorLock           ,
                      const CIFleetAccessPolicy& policy     );

    virtual ~CFleetHubService() GUCEF_VIRTUAL_OVERRIDE;

    /** Registers this service as the Fleet service of the contract with the host, before it starts */
    bool RegisterWith( COMCORE::CRpcHost& host                                              ,
                       const COMCORE::CRpcContractPtr& contract                             ,
                       COMCORE::TRpcExecutionMode mode = COMCORE::RPC_EXECUTION_THREAD_POOL );

    /** What Announce tells nodes as the interval of their pull; 0 lets each node keep its own */
    void SetPollIntervalSecs( UInt32 pollIntervalSecs );
    UInt32 GetPollIntervalSecs( void ) const;

    /** How long a handler waits for the coordinator lock before it answers UNAVAILABLE */
    void SetLockWaitTimeoutMs( UInt32 timeoutMs );
    UInt32 GetLockWaitTimeoutMs( void ) const;

    /** The progress the node reported last in the order; false when there is none (not reported, or the node is done) */
    bool GetNodeProgress( const CORE::CString& machineId, const CORE::CString& orderId, UInt64& bytesDone, UInt64& bytesTotal ) const;

    /** Diagnostics */
    UInt64 GetAnnounceCount( void ) const;         /**< announcements taken */
    UInt64 GetReportCount( void ) const;           /**< reports taken (ok answers) */
    UInt64 GetIgnoredReportCount( void ) const;    /**< reports the coordinator ignored */
    UInt64 GetPendingOrderQueryCount( void ) const;
    UInt64 GetRefusedCallCount( void ) const;      /**< refused by the access check or as invalid */
    UInt64 GetBusyAnswerCount( void ) const;       /**< UNAVAILABLE: the coordinator lock was not free in time */
    UInt64 GetFailedCallCount( void ) const;       /**< INTERNAL: an exception of the policy or the coordinator */

    protected:

    /** Milliseconds since 1970-01-01 UTC, the clock of the coordinator; a test may give another */
    virtual UInt64 GetUtcNowMs( void ) const;

    private:

    COMCORE::TRpcHandlerResult OnAnnounce( COMCORE::CRpcServerCall& call );
    COMCORE::TRpcHandlerResult OnReportStatus( COMCORE::CRpcServerCall& call );
    COMCORE::TRpcHandlerResult OnGetPendingOrders( COMCORE::CRpcServerCall& call );

    /** The access check of 8.6: false when the call was answered with the refusal */
    bool Admit( COMCORE::CRpcServerCall& call, const CORE::CString& requestMachineId );
    void RecordNotApproved( const CORE::CString& machineId );
    void Count( UInt64& counter );
    void AnswerBusy( COMCORE::CRpcServerCall& call );
    void AnswerFailure( COMCORE::CRpcServerCall& call, const char* what );
    void KeepProgress( const CORE::CString& machineId, const CFleetNodeOrderStatus& status );

    CFleetHubService( const CFleetHubService& src );                /**< not implemented */
    CFleetHubService& operator=( const CFleetHubService& src );     /**< not implemented */

    struct SProgress
    {
        UInt64 bytesDone;
        UInt64 bytesTotal;
    };
    typedef GUCEF::map< CORE::CString, SProgress > TProgressMap;

    CFleetCoordinator& m_coordinator;
    MT::CMutex& m_coordinatorLock;
    const CIFleetAccessPolicy& m_policy;
    mutable MT::CMutex m_lock;                  /**< a leaf: settings, counters and progress */
    UInt32 m_pollIntervalSecs;
    UInt32 m_lockWaitTimeoutMs;
    TProgressMap m_progress;
    UInt64 m_announces;
    UInt64 m_reports;
    UInt64 m_ignoredReports;
    UInt64 m_pendingQueries;
    UInt64 m_refusals;
    UInt64 m_busyAnswers;
    UInt64 m_failures;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETHUBSERVICE_H ? */
