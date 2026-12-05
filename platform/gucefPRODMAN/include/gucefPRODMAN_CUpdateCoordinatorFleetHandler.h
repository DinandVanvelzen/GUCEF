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

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H
#define GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PRODMAN_CIFLEETNODEHANDLER_H
#include "gucefPRODMAN_CIFleetNodeHandler.h"
#define GUCEF_PRODMAN_CIFLEETNODEHANDLER_H
#endif /* GUCEF_PRODMAN_CIFLEETNODEHANDLER_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODELINK_H
#include "gucefPRODMAN_CFleetNodeLink.h"
#define GUCEF_PRODMAN_CFLEETNODELINK_H
#endif /* GUCEF_PRODMAN_CFLEETNODELINK_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CIUPDATESOURCEAVAILABILITY_H
#include "gucefPRODMAN_CIUpdateSourceAvailability.h"
#define GUCEF_PRODMAN_CIUPDATESOURCEAVAILABILITY_H
#endif /* GUCEF_PRODMAN_CIUPDATESOURCEAVAILABILITY_H ? */

#ifndef GUCEF_PRODMAN_CUPDATEORDERRECORD_H
#include "gucefPRODMAN_CUpdateOrderRecord.h"
#define GUCEF_PRODMAN_CUPDATEORDERRECORD_H
#endif /* GUCEF_PRODMAN_CUPDATEORDERRECORD_H ? */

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
 *  The node side of force push (GUPPatchingService design section 8) on top of an update coordinator: what the node
 *  does with the commands of the hub, whether they were pushed (CFleetNodeService) or pulled (CFleetNodeLink).
 *
 *  An order is a trigger, never a payload: it names product, channel, sequence and the digest of the manifest. The
 *  node finds its target for the product and channel and prepares from its own sources, which verify the release as
 *  always; the order is carried out only when the manifest the sources verified has a sequence at least the one of
 *  the order and, when the order names a digest, exactly that digest. Otherwise the order FAILED with the reason and
 *  nothing of it is applied.
 *
 *  - Prepare: REFUSED for an unknown target or one whose forcePush is REFUSE; ALREADY_DONE (SKIPPED) when the
 *    installed sequence is at or above the one of the order; BUSY while the target runs a job, has a request queued,
 *    or prepares or applies for another order (an older order that only waits for its apply is superseded); else
 *    ACCEPTED, and the prepare is queued with the coordinator under the order id.
 *  - Apply: ACCEPTED for an order whose release this node verified and staged: the coordinator applies it forced
 *    (the order decides when, not the policy or the maintenance window), still never at the same time as a related
 *    target. BUSY while the order prepares; REFUSED with the reason for an order that was not prepared here or ended.
 *  - Orders of the kinds VERIFY and REPAIR (gucef.patch 1.1) work on what the target has installed and stage nothing:
 *    Prepare checks that the target accepts force push, that something is installed, that it is the release the order
 *    names (sequence, and manifest digest when the order has one; sequence 0 and no digest name any release) and
 *    answers ACCEPTED, with the state PREPARED recorded and reported at once (REFUSED with the reason otherwise).
 *    Apply queues the verify or repair with the coordinator under the order id, forced and never beside a related
 *    target; the repair of a target that has no source now is BUSY until one is there. The end is DONE when the
 *    install is intact (verify) or repaired (repair), FAILED when a verify found damage (the detail names the files),
 *    when the work failed or when it was cancelled. A node that restarts during the work reports FAILED for it. An
 *    order of a kind this node does not know is REFUSED.
 *  - Abort: an order that prepares is cancelled, one that waits for its apply is dropped (the stage stays), both are
 *    recorded ABORTED; an apply under way is not stopped (REFUSED with that reason, its outcome is reported);
 *    ALREADY_DONE when there is nothing to stop.
 *  - A command for an order the node knows is answered as before, without starting the work again.
 *
 *  Progress and outcomes go to the hub through the link given (CFleetNodeLink::ReportStatus()) as the states of
 *  CFleetCoordinator: PREPARING with bytes, PREPARED, APPLYING, VERIFYING, DONE, SKIPPED, FAILED and ROLLED_BACK. The
 *  records of the orders (CUpdateOrderRecord) are kept per target in <install root>/.patch/fleet-orders.json through
 *  the VFS, replaced atomically; LoadOrders() at the start reads them back: an order that was preparing or prepared
 *  is prepared again (the stage of the release is still there, so only what is missing is fetched) and reported
 *  PREPARED once verified again; an order that was applying is DONE when the recovery of the coordinator left its
 *  sequence installed and FAILED otherwise.
 *
 *  Sources that are away (SetSourceAvailability(), for instance the share of the hub while the hub is away) are a
 *  transient fault, not the end of an order: a prepare whose target has no source now is held back (PREPARING,
 *  "waiting for a source") and queued once a source is there; a prepare that fails while a source of its target went
 *  away (or is still away) is made again the same way, at most MaxSourceRetries times per order. Without the
 *  availability every failed prepare ends the order FAILED.
 *
 *  Threading: OnPrepare(), OnApply(), OnAbort() and GetStatus() are safe from any thread (the RPC thread of the node
 *  service and the thread that pumps the link). LoadOrders() and Update() are for the owner's thread, Update() on its
 *  pulse after the coordinator's Update(). The coordinator and the link are not owned and outlive the handler.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CUpdateCoordinatorFleetHandler : public CIFleetNodeHandler
{
    public:

    static const CORE::CString OrdersFileName;          /**< "fleet-orders.json" in the .patch directory of the install */
    static const UInt32 CurrentVersion = 1;
    static const UInt32 MaxRecordsPerTarget = 32;       /**< the oldest ended orders go first */
    static const UInt32 DefaultProgressIntervalMs = 1000;
    static const UInt32 MaxSourceRetries = 16;          /**< prepares made again per order after a source went away */
    static const UInt32 MaxFilesInDetail = 8;           /**< the damaged files a verify or repair names in the detail of its report; the count is complete */

    explicit CUpdateCoordinatorFleetHandler( CUpdateCoordinator& coordinator, CFleetNodeLink* link = GUCEF_NULL );

    virtual ~CUpdateCoordinatorFleetHandler();

    /** Where the reports go; GUCEF_NULL for nowhere (the states stay readable with GetStatus()) */
    void SetLink( CFleetNodeLink* link );

    /** The shortest time between two progress reports of one prepare */
    void SetProgressIntervalMs( UInt32 intervalMs );

    /** Whether the sources of the targets are there (see the class description); not owned, GUCEF_NULL for not known. Before LoadOrders() */
    void SetSourceAvailability( const CIUpdateSourceAvailability* sources );

    /** Reads the order records of every target and resumes the orders that were under way; see the class description */
    bool LoadOrders( CORE::CString::StringVector* errors = GUCEF_NULL );

    /** Follows the jobs of the orders, reports progress and outcomes, keeps the records and the announced targets */
    void Update( UInt64 nowUtcMs );

    /** The record of an order; false when the node does not know it */
    bool GetOrder( const CORE::CString& orderId, CUpdateOrderRecord& record ) const;

    void GetOrders( TUpdateOrderRecordVector& records ) const;

    /** <install root>/.patch/fleet-orders.json of a target */
    static CORE::CString GetOrdersPath( const CUpdateTargetSettings& target );

    virtual TFleetNodeDecision OnPrepare( const CFleetCommand& command, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual TFleetNodeDecision OnApply( const CFleetCommand& command, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual TFleetNodeDecision OnAbort( const CORE::CString& orderId, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetStatus( TFleetNodeOrderStatusVector& orders, TFleetNodeTargetVector& targets ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    struct SOrder
    {
        CUpdateOrderRecord record;
        UInt64 number;                  /**< the order in which orders were taken on */
        bool reverifying;               /**< prepared again after a restart: not applied until verified again */
        UInt64 lastProgressMs;
        UInt64 lastProgressBytes;
        bool waitingForSource;          /**< the prepare is held back until a source of the target is there */
        UInt64 sourceLossesAtPrepare;   /**< the losses of the sources of the target when the prepare was queued */
        UInt32 sourceRetries;

        SOrder( void );
    };
    typedef GUCEF::map< CORE::CString, SOrder > TOrderMap;

    /** The Prepare of a verify or repair: nothing to stage, only the checks; see the class description */
    TFleetNodeDecision PrepareScan( const CFleetCommand& command, CUpdateTarget& target, CORE::CString& reason );

    /** The Apply of a verify or repair of a prepared order */
    TFleetNodeDecision ApplyScan( SOrder& order, CORE::CString& reason );

    SOrder* FindOpenOrderOfTarget( const CORE::CString& targetId, const CORE::CString& exceptOrderId );
    void SetOrderState( SOrder& order, TFleetNodeState state, const CORE::CString& detail, UInt64 bytesDone = 0, UInt64 bytesTotal = 0 );
    void QueueReport( const CFleetNodeOrderStatus& status );
    void FlushReports( void );
    void HandleJobEnd( const CUpdateTarget::SJobEnd& end );
    /** Queues the prepare of the order, or holds it back while the target has no source; false when it cannot be queued */
    bool StartPrepare( SOrder& order, CORE::CString* why );
    void StartWaitingPrepares( void );
    void ReportProgress( UInt64 nowUtcMs );
    void StoreDirty( void );
    bool StoreTarget( const CUpdateTarget& target );
    void Prune( const CORE::CString& targetId );

    CUpdateCoordinatorFleetHandler( const CUpdateCoordinatorFleetHandler& src );              /**< not implemented */
    CUpdateCoordinatorFleetHandler& operator=( const CUpdateCoordinatorFleetHandler& src );   /**< not implemented */

    CUpdateCoordinator& m_coordinator;
    CFleetNodeLink* m_link;
    TOrderMap m_orders;
    UInt64 m_nextNumber;
    CORE::CString::StringSet m_dirtyTargets;
    TFleetNodeOrderStatusVector m_outbox;
    UInt64 m_lastJobEndSerial;
    UInt32 m_progressIntervalMs;
    const CIUpdateSourceAvailability* m_sources;
    mutable MT::CMutex m_lock;
    MT::CMutex m_flushLock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H ? */
