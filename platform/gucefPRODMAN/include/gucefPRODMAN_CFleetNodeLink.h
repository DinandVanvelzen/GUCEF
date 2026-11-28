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

#ifndef GUCEF_PRODMAN_CFLEETNODELINK_H
#define GUCEF_PRODMAN_CFLEETNODELINK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_COMCORE_CRPCENDPOINT_H
#include "gucefCOMCORE_CRpcEndpoint.h"
#define GUCEF_COMCORE_CRPCENDPOINT_H
#endif /* GUCEF_COMCORE_CRPCENDPOINT_H ? */

#ifndef GUCEF_COMCORE_CRPCCALLRESULT_H
#include "gucefCOMCORE_CRpcCallResult.h"
#define GUCEF_COMCORE_CRPCCALLRESULT_H
#endif /* GUCEF_COMCORE_CRPCCALLRESULT_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODEINFO_H
#include "gucefPRODMAN_CFleetNodeInfo.h"
#define GUCEF_PRODMAN_CFLEETNODEINFO_H
#endif /* GUCEF_PRODMAN_CFLEETNODEINFO_H ? */

#ifndef GUCEF_PRODMAN_CIFLEETNODEHANDLER_H
#include "gucefPRODMAN_CIFleetNodeHandler.h"
#define GUCEF_PRODMAN_CIFLEETNODEHANDLER_H
#endif /* GUCEF_PRODMAN_CIFLEETNODEHANDLER_H ? */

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
 *  The node side of the calls to the hub: the client of gucef.patch.Fleet on the endpoint the application gives (the
 *  persistent session of the node to the hub; the application makes it, connects it, and makes a new one after it
 *  closed). Driven by Update( nowMs ) from the application's pulse; every call is asynchronous, Update never waits.
 *
 *  - Announce at every start of a session (also after a resume) and whenever the node information or the targets
 *    change; nothing else is sent before the hub took the announcement.
 *  - ReportStatus(): reports are queued (from any thread) and sent one at a time, in order. A report that fails for a
 *    reason that may pass (no session, a busy hub, a time out) is sent again after a pause that doubles up to the
 *    maximum; after the maximum number of attempts, or when the hub refuses it, it is dropped and logged. The hub sends
 *    commands again for which it heard nothing, and the pull path hands out the current command, so a dropped report
 *    heals.
 *  - The end state of an order (done, failed, ...) is reported again at the start of every session until the hub has
 *    answered a report of it, so a node that finished an order while the hub was away is shown as done once the hub is
 *    back, also when the reports of that time were dropped.
 *  - The pull path: right after the announcement and then at the poll interval the link asks the hub for the pending
 *    orders and hands every action to the handler exactly as a pushed command would be. The answer of the handler that
 *    a pushed call would have carried goes to the hub as a report: REFUSED for a refused prepare, for ALREADY_DONE the end
 *    state the handler holds for the order (DONE, SKIPPED), or what CFleetContract::GetReportedStateOfDecision() gives
 *    when the handler holds none; BUSY waits for the next poll. The interval the hub
 *    gives in its answer to Announce takes precedence over the one of PollPendingOrders(), unless the hub gives 0.
 *  - A hub without fleet support (it does not offer gucef.patch, or it answers UNIMPLEMENTED) is no fault: the link
 *    stops for the unsupported back off (one hour, as LabLink does for its reports), reports "the hub has no fleet
 *    support" as its outcome, and then tries again.
 *
 *  The handler is not owned and outlives the link.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetNodeLink
{
    public:

    static const UInt32 DefaultCallTimeoutMs = 30000;
    static const UInt32 DefaultBindTimeoutMs = 10000;
    static const UInt32 DefaultFirstRetryMs = 1000;
    static const UInt32 DefaultMaxRetryMs = 60000;
    static const UInt32 DefaultMaxReportAttempts = 20;
    static const UInt32 DefaultMaxQueuedReports = 1024;
    static const UInt32 DefaultPollIntervalMs = 60000;
    static const UInt32 DefaultUnsupportedBackoffMs = 3600000;
    static const UInt32 MinHubPollIntervalSecs = 1;
    static const UInt32 MaxHubPollIntervalSecs = 3600;

    enum EState
    {
        STATE_NO_SESSION = 0,   /**< no endpoint, or its session is not established */
        STATE_BINDING,          /**< the session is up, gucef.patch is being bound */
        STATE_ANNOUNCING,       /**< the announcement is on its way, or waits for a retry */
        STATE_LINKED,           /**< announced: reports and polls go out */
        STATE_UNSUPPORTED       /**< the hub has no fleet support: nothing goes out until the back off passed */
    };
    typedef enum EState TState;

    explicit CFleetNodeLink( CIFleetNodeHandler& handler );

    ~CFleetNodeLink();

    /** What the node announces: identity, platform, capabilities, targets; and the version of its updater */
    void SetNodeInfo( const CFleetNodeInfo& node, const CORE::CString& agentVersion );

    /** The targets changed: announced again when they differ */
    void SetTargets( const TFleetNodeTargetVector& targets );

    /** The session to the hub; the link wants gucef.patch on it. GUCEF_NULL (an empty pointer) to let go of it */
    void SetEndpoint( const COMCORE::CRpcEndpointPtr& endpoint );
    COMCORE::CRpcEndpointPtr GetEndpoint( void ) const;

    /** Queues a report for the hub; false when the queue is full (the report is dropped). Any thread */
    bool ReportStatus( const CFleetNodeOrderStatus& status );

    /** The interval of the pull path; 0 pulls only when the session starts */
    void PollPendingOrders( UInt32 intervalMs );

    /** See the class description */
    void Update( UInt64 nowMs );

    void SetCallTimeoutMs( UInt32 timeoutMs );
    void SetBindTimeoutMs( UInt32 timeoutMs );
    void SetRetryDelays( UInt32 firstRetryMs, UInt32 maxRetryMs );
    void SetMaxReportAttempts( UInt32 attempts );
    void SetMaxQueuedReports( UInt32 maxReports );
    void SetUnsupportedBackoffMs( UInt64 backoffMs );

    TState GetState( void ) const;

    /** What happened last, for the log and tests */
    CORE::CString GetLastOutcome( void ) const;

    /** Whether the link is in the back off for a hub without fleet support */
    bool IsHubWithoutFleetSupport( void ) const;

    /** Milliseconds the clock of the hub is ahead of the node's, as of the last announcement */
    Int64 GetHubClockOffsetMs( void ) const;

    /** Diagnostics */
    UInt32 GetQueuedReportCount( void ) const;
    UInt64 GetAnnouncementsAccepted( void ) const;
    UInt64 GetReportsSent( void ) const;            /**< reports the hub answered */
    UInt64 GetReportsDropped( void ) const;
    UInt64 GetPollsAnswered( void ) const;
    UInt64 GetActionsPulled( void ) const;

    private:

    enum ECallKind
    {
        CALL_ANNOUNCE = 0,
        CALL_REPORT,
        CALL_POLL,
        CALL_KIND_COUNT
    };

    struct SPendingCall
    {
        CORE::CFutureResult* future;
        UInt64 deadlineMs;
    };

    void ResetSession( void );
    void ReleaseCalls( void );
    void EnterUnsupported( UInt64 nowMs, const CORE::CString& why );
    UInt64 NextRetryDelay( UInt32 failures ) const;
    bool PrepareCall( const char* path, COMCORE::CRpcMethodRef& ref, COMCORE::CRpcMessage& request );
    void StartCall( ECallKind kind, const COMCORE::CRpcMethodRef& ref, const COMCORE::CRpcMessage& request, UInt64 nowMs );
    bool TakeResult( ECallKind kind, UInt64 nowMs, COMCORE::CRpcCallResult& result, bool& done );
    void SendAnnounce( UInt64 nowMs );
    void SendReport( UInt64 nowMs );
    void SendPoll( UInt64 nowMs );
    void OnAnnounceAnswer( const COMCORE::CRpcCallResult& result, UInt64 nowMs );
    void OnReportAnswer( const COMCORE::CRpcCallResult& result, UInt64 nowMs );
    void OnPollAnswer( const COMCORE::CRpcCallResult& result, UInt64 nowMs, TFleetCommandVector& actions );
    UInt64 GetPollIntervalMs( void ) const;
    void HandActions( const TFleetCommandVector& actions );
    bool GetHandlerState( const CORE::CString& orderId, CFleetNodeOrderStatus& status );
    void ReportUndeliveredOutcomes( void );

    CFleetNodeLink( const CFleetNodeLink& src );                /**< not implemented */
    CFleetNodeLink& operator=( const CFleetNodeLink& src );     /**< not implemented */

    mutable MT::CMutex m_lock;
    MT::CMutex m_updateLock;                    /**< one Update at a time */
    CIFleetNodeHandler& m_handler;
    COMCORE::CRpcEndpointPtr m_endpoint;
    CFleetNodeInfo m_node;
    CORE::CString m_agentVersion;
    TState m_state;
    bool m_announceWanted;
    UInt64 m_bindingSinceMs;
    bool m_bindingTimed;
    SPendingCall m_calls[ CALL_KIND_COUNT ];
    UInt32 m_announceFailures;
    UInt64 m_nextAnnounceMs;
    TFleetNodeOrderStatusVector m_reports;
    UInt32 m_reportAttempts;
    UInt64 m_nextReportMs;
    UInt32 m_localPollIntervalMs;
    UInt32 m_hubPollIntervalSecs;
    UInt64 m_nextPollMs;
    UInt64 m_unsupportedUntilMs;
    UInt32 m_callTimeoutMs;
    UInt32 m_bindTimeoutMs;
    UInt32 m_firstRetryMs;
    UInt32 m_maxRetryMs;
    UInt32 m_maxReportAttempts;
    UInt32 m_maxQueuedReports;
    UInt64 m_unsupportedBackoffMs;
    Int64 m_hubClockOffsetMs;
    CORE::CString m_lastOutcome;
    UInt64 m_announcesAccepted;
    UInt64 m_reportsSent;
    UInt64 m_reportsDropped;
    UInt64 m_pollsAnswered;
    UInt64 m_actionsPulled;
    bool m_resyncWanted;                        /**< a session started: the end states the hub may not have are reported again */
    CORE::CString::StringSet m_deliveredOutcomes;   /**< orders whose end state the hub answered a report of */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETNODELINK_H ? */
