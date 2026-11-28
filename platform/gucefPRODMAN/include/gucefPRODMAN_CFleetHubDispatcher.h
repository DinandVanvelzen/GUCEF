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

#ifndef GUCEF_PRODMAN_CFLEETHUBDISPATCHER_H
#define GUCEF_PRODMAN_CFLEETHUBDISPATCHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_COMCORE_CRPCHOST_H
#include "gucefCOMCORE_CRpcHost.h"
#define GUCEF_COMCORE_CRPCHOST_H
#endif /* GUCEF_COMCORE_CRPCHOST_H ? */

#ifndef GUCEF_COMCORE_CRPCMETHODREF_H
#include "gucefCOMCORE_CRpcMethodRef.h"
#define GUCEF_COMCORE_CRPCMETHODREF_H
#endif /* GUCEF_COMCORE_CRPCMETHODREF_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCOORDINATOR_H
#include "gucefPRODMAN_CFleetCoordinator.h"
#define GUCEF_PRODMAN_CFLEETCOORDINATOR_H
#endif /* GUCEF_PRODMAN_CFLEETCOORDINATOR_H ? */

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
 *  The hub side of the push path: turns the commands of a fleet coordinator into calls of gucef.patch.Node on the
 *  sessions the nodes opened to the hub, and feeds the answers back into the coordinator.
 *
 *  Sessions: the dispatcher follows the endpoints of the RPC host (EndpointCreatedEvent, EndpointClosedEvent, and the
 *  endpoints the host has when the dispatcher is made). An endpoint whose peer the access policy verifies as an approved
 *  machine belongs to that machine. Once its session is established the dispatcher asks to bind gucef.patch on it: a
 *  node that offers the contract (it hosts the Node service) is reachable over it; one that does not bind it within the
 *  bind wait (an older node) only pulls. A machine may have several sessions: commands go over the newest established one that offers the
 *  service. When the last session of a machine closes, the coordinator is told the node disconnected.
 *
 *  Pump( nowMs ), from the application's pulse: collects the answers of calls made earlier, ticks the coordinator,
 *  takes its commands and sends them, asynchronously (CallAsync): Pump never waits for a node. Answers:
 *  - ACCEPTED: nothing; the node reports its progress through the Fleet service.
 *  - REFUSED, ALREADY_DONE: the state CFleetContract::GetReportedStateOfDecision() gives is recorded for the node; for ALREADY_DONE to a prepare it is CFleetCoordinator::OnNodeAlreadyAtSequence() that decides (DONE for a node the hub told to prepare).
 *  - BUSY: the command is sent again after the busy retry time, unless a newer command for the node and order replaced it.
 *  - UNIMPLEMENTED, NOT_FOUND, PERMISSION_DENIED, FAILED_PRECONDITION: the session does not take commands (an older
 *    node, or one that does not take this hub's): the node is left to its pull path over it.
 *  - any other failure: logged; the coordinator sends the command again after its retry interval.
 *  A command for a machine without a session that can take it is held for the park time (its session may not be known
 *  yet: the announcement can be quicker than the session's event) and then left to the pull path; one for a machine
 *  whose sessions do not take commands is left to the pull path at once.
 *
 *  Threading: Pump may be called from any thread, also from several; it holds the coordinator lock only for the calls of
 *  the coordinator and waits at most the lock wait time for it (what it could not hand over then waits for the next
 *  Pump). Never call Pump while holding the coordinator lock. The host events arrive on the host's notification thread.
 *
 *  Neither the host, nor the coordinator, nor its lock, nor the policy is owned; all outlive the dispatcher.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetHubDispatcher : public CORE::CObserver
{
    public:

    static const UInt32 DefaultCallTimeoutMs = 30000;
    static const UInt32 DefaultBusyRetryMs = 5000;
    static const UInt32 DefaultParkTimeoutMs = 10000;
    static const UInt32 DefaultMaxCallsInFlight = 1024;
    static const UInt32 DefaultLockWaitTimeoutMs = 2000;
    static const UInt32 DefaultBindWaitMs = 5000;

    CFleetHubDispatcher( COMCORE::CRpcHost& host            ,
                         CFleetCoordinator& coordinator     ,
                         MT::CMutex& coordinatorLock        ,
                         const CIFleetAccessPolicy& policy  );

    virtual ~CFleetHubDispatcher() GUCEF_VIRTUAL_OVERRIDE;

    /** The deadline of a call to a node; an unanswered call ends after it */
    void SetCallTimeoutMs( UInt32 timeoutMs );

    /** How long after a BUSY answer the command is sent again */
    void SetBusyRetryMs( UInt32 retryMs );

    /** How long a command waits for a session of its machine that can take it */
    void SetParkTimeoutMs( UInt32 timeoutMs );

    /** At most this many calls are outstanding; the rest waits for the next Pump */
    void SetMaxCallsInFlight( UInt32 maxCalls );

    /** How long Pump waits for the coordinator lock */
    void SetLockWaitTimeoutMs( UInt32 timeoutMs );

    /** How long an established session may take to bind gucef.patch before it counts as one that does not take commands */
    void SetBindWaitMs( UInt32 waitMs );

    /** See the class description */
    void Pump( UInt64 nowMs );

    /** The machines that have a session with the hub now */
    UInt32 GetMachineCount( void ) const;

    /** Whether the machine has an established session that takes commands */
    bool HasPushPath( const CORE::CString& machineId ) const;

    /** Whether the machine has a session with the hub (taking commands or not) */
    bool HasSession( const CORE::CString& machineId ) const;

    UInt32 GetCallsInFlight( void ) const;

    /** Commands waiting: for a session, for a retry after BUSY, or for room among the calls */
    UInt32 GetQueuedCommandCount( void ) const;

    /** Diagnostics */
    UInt64 GetCommandsSent( void ) const;
    UInt64 GetAnswersReceived( void ) const;      /**< calls the node answered with a decision */
    UInt64 GetCallFailures( void ) const;         /**< calls that ended without a decision */
    UInt64 GetCommandsLeftToPull( void ) const;   /**< commands not sent: the node gets them by its pull path */

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum EPushState
    {
        PUSH_UNKNOWN = 0,       /**< the session is not established yet, or not looked at */
        PUSH_AVAILABLE,         /**< gucef.patch is bound: the session takes commands */
        PUSH_NONE               /**< the node does not offer the Node service on it */
    };

    struct SSession
    {
        COMCORE::CRpcEndpointPtr endpoint;
        CORE::CString machineId;
        UInt64 serial;                          /**< the order the sessions came in: newer is higher */
        EPushState push;
        UInt64 establishedSeenMs;               /**< when Pump first saw the session established, 0 before */
        COMCORE::CRpcMethodRef refs[ 3 ];       /**< Prepare, Apply, Abort; resolved once */
    };
    typedef GUCEF::vector< SSession > TSessionVector;

    struct SCall
    {
        CFleetCommand command;
        CORE::CFutureResult* future;
        UInt64 sentMs;
        UInt64 sessionSerial;
    };
    typedef GUCEF::vector< SCall > TCallVector;

    struct SQueued
    {
        CFleetCommand command;
        UInt64 dueMs;               /**< not sent before */
        UInt64 queuedMs;            /**< when it began waiting for a session */
        bool waitsForSession;
    };
    typedef GUCEF::map< CORE::CString, SQueued > TQueueMap;

    struct SOutcome
    {
        CORE::CString machineId;
        CORE::CString orderId;
        TFleetNodeState state;
        CORE::CString detail;
        bool alreadyAtSequence;     /**< the node answered a prepare with ALREADY_DONE: the coordinator decides DONE or SKIPPED */
    };
    typedef GUCEF::vector< SOutcome > TOutcomeVector;

    void OnEndpointCreated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnEndpointClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void AddSession( const COMCORE::CRpcEndpointPtr& endpoint );
    void RemoveSession( const COMCORE::CRpcEndpoint* endpoint );
    void ClassifySessions( UInt64 nowMs );
    void CollectAnswers( UInt64 nowMs );
    void HandleAnswer( const SCall& call, const COMCORE::CRpcCallResult& result, UInt64 nowMs );
    void UpdateCoordinator( UInt64 nowMs, TFleetCommandVector& commands );
    void QueueCommands( const TFleetCommandVector& commands, UInt64 nowMs );
    void SendQueued( UInt64 nowMs );
    void SetSessionPush( UInt64 serial, EPushState push );
    bool FindPushSession( const CORE::CString& machineId, COMCORE::CRpcEndpointPtr& endpoint, COMCORE::CRpcMethodRef& ref,
                          TFleetCommandType type, UInt64& serial, bool& mayAppear ) const;

    static CORE::CString QueueKey( const CFleetCommand& command );

    CFleetHubDispatcher( const CFleetHubDispatcher& src );              /**< not implemented */
    CFleetHubDispatcher& operator=( const CFleetHubDispatcher& src );   /**< not implemented */

    COMCORE::CRpcHost& m_host;
    CFleetCoordinator& m_coordinator;
    MT::CMutex& m_coordinatorLock;
    const CIFleetAccessPolicy& m_policy;
    MT::CMutex m_pumpLock;                      /**< one Pump at a time; taken before the coordinator lock */
    mutable MT::CMutex m_lock;                  /**< a leaf: the members below */
    TSessionVector m_sessions;
    UInt64 m_nextSerial;
    CORE::CString::StringVector m_disconnected; /**< machines whose last session closed, for the coordinator */
    TCallVector m_calls;
    TQueueMap m_queue;
    TOutcomeVector m_outcomes;                  /**< answers for the coordinator, kept while its lock is taken */
    UInt32 m_callTimeoutMs;
    UInt32 m_busyRetryMs;
    UInt32 m_parkTimeoutMs;
    UInt32 m_maxCallsInFlight;
    UInt32 m_lockWaitTimeoutMs;
    UInt32 m_bindWaitMs;
    UInt64 m_commandsSent;
    UInt64 m_answers;
    UInt64 m_callFailures;
    UInt64 m_leftToPull;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETHUBDISPATCHER_H ? */
