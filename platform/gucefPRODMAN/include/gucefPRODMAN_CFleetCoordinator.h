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

#ifndef GUCEF_PRODMAN_CFLEETCOORDINATOR_H
#define GUCEF_PRODMAN_CFLEETCOORDINATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODEINFO_H
#include "gucefPRODMAN_CFleetNodeInfo.h"
#define GUCEF_PRODMAN_CFLEETNODEINFO_H
#endif /* GUCEF_PRODMAN_CFLEETNODEINFO_H ? */

#ifndef GUCEF_PRODMAN_CFLEETORDER_H
#include "gucefPRODMAN_CFleetOrder.h"
#define GUCEF_PRODMAN_CFLEETORDER_H
#endif /* GUCEF_PRODMAN_CFLEETORDER_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCOMMAND_H
#include "gucefPRODMAN_CFleetCommand.h"
#define GUCEF_PRODMAN_CFLEETCOMMAND_H
#endif /* GUCEF_PRODMAN_CFLEETCOMMAND_H ? */

#ifndef GUCEF_PRODMAN_CFLEETORDERSTATE_H
#include "gucefPRODMAN_CFleetOrderState.h"
#define GUCEF_PRODMAN_CFLEETORDERSTATE_H
#endif /* GUCEF_PRODMAN_CFLEETORDERSTATE_H ? */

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
 *  The hub side of force push: the order book and the state machine that decides which node is told what, and when.
 *  Pure logic: no links, no threads, no files and no clock. Every event carries the time (milliseconds since
 *  1970-01-01 UTC) and the commands it produces are collected for the transport with TakeCommands().
 *
 *  The rules:
 *  - A node is addressed by an order when it is approved, the selector of the order matches it and it has a target
 *    for the product on the channel of the order. A target that refuses force push is recorded REFUSED, one that is
 *    already at or above the sequence SKIPPED; neither is told anything.
 *  - An order has a kind (CFleetOrder::kind). UPDATE is what the rules here describe. For a VERIFY or REPAIR the
 *    target needs no release to be staged: a node that carries the kind out is addressed when it has the release the
 *    order names (any installed one for sequence 0), the others are SKIPPED, a target that refuses force push is
 *    REFUSED, and a node that did not announce the kind (an older node) is REFUSED with that reason in its detail. The
 *    work of the kind is the apply step: PREPARE goes out as for an update and the node answers it at once with
 *    PREPARED, then APPLY (verify or repair, with the kind in the command) follows by the strategy of the order,
 *    so waves, canary, the failure threshold, halt, resume, cancel and the deadline work as they do for an update.
 *    A node reports DONE when its install is intact or repaired, FAILED when a verify found damage or the work failed.
 *  - PREPARE goes to every addressed connected node at once. A node that is not connected stays PENDING (shown as
 *    UNREACHABLE) until it announces itself.
 *  - Prepare-and-apply orders: all at once tells a node to APPLY as soon as it is PREPARED. Waves: wave 0 holds the
 *    canary nodes (name patterns) when there are any, the other nodes follow sorted by name in waves of the count or
 *    the percentage of the nodes the order acts on (rounded up). Only nodes of the current wave and earlier ones are
 *    told to apply. The next wave starts when every node of the current wave is in a terminal state and the pause
 *    between waves has passed since then.
 *  - FAILED and ROLLED_BACK nodes count against the abort policy (a count, or a percentage of the nodes that are not
 *    REFUSED or SKIPPED). Reaching it halts the order for good (HALTED_BY_THRESHOLD); the deadline passing expires it
 *    (EXPIRED); the operator can cancel it (CANCELLED). All three tell every node that was not told to apply to ABORT
 *    and record it ABORTED; a node that was told to apply is never aborted, it reports how its apply ended.
 *  - The operator can halt an order (no new apply commands, prepared nodes stay staged, prepare continues) and resume
 *    it.
 *  - A prepare-only order completes when every node is PREPARED or terminal, a prepare-and-apply order when every node
 *    is terminal. An order that addresses no node at all stays active until a node joins it, it expires or it is
 *    cancelled.
 *  - A node that connects while an order is open (active or halted by the operator) and is addressed by it joins it;
 *    late joiners apply in the current wave or the last one. Every announcement of a connected node re-issues the
 *    command that matches its state (idempotent on the node). An announcement of an installed sequence at or above
 *    the one of the order records the node DONE when it was applying, or was told to prepare and announces exactly the sequence of the order
 *    (it was below it when the order took it on, so the order brought it there), SKIPPED otherwise. A report DONE is taken in every
 *    non-terminal state: a node that finished while the hub was away reports it that way.
 *  - A node that is no longer approved is told nothing; in an open order it is recorded ABORTED unless it was told to
 *    apply.
 *  - Reports for unknown orders or nodes, reports of states a node cannot report, impossible transitions and reports
 *    after a terminal state are ignored and counted. Terminal states never change.
 *  - Commands to nodes that were told to prepare or apply but did not report since are sent again by Tick() after the
 *    retry interval.
 *
 *  Serialize() stores the nodes and the orders with the state of every node in them, so a hub that restarts loses
 *  nothing. The command queue is not stored: after Deserialize() every node is not connected, and the commands follow
 *  again from its announcement or from GetPendingActions().
 *
 *  Not thread safe: the caller serialises all access.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetCoordinator : public CORE::CIDataNodeSerializable
{
    public:

    static const UInt32 CurrentVersion = 1;
    static const UInt32 DefaultCommandRetryIntervalMs = 60000;

    CFleetCoordinator( void );

    CFleetCoordinator( const CFleetCoordinator& src );

    virtual ~CFleetCoordinator();

    CFleetCoordinator& operator=( const CFleetCoordinator& src );

    /** How long after a prepare or apply command without a report it is sent again; 0 never sends again */
    void SetCommandRetryIntervalMs( UInt64 intervalMs );

    UInt64 GetCommandRetryIntervalMs( void ) const;

    /**
     *  Takes on an order. The nodes it addresses become part of it and the connected ones are told to prepare.
     *
     *  @param reason receives why the order was refused, may be GUCEF_NULL
     */
    TFleetAddOrderResult AddOrder( const CFleetOrder& order    ,
                                   UInt64 nowMs                ,
                                   CORE::CString* reason = GUCEF_NULL );

    /**
     *  The dry run of an order: the nodes it would address with their initial states and waves, without taking it on.
     *  False with the reason when the order is not valid.
     */
    bool PreviewOrder( const CFleetOrder& order    ,
                       UInt64 nowMs                ,
                       CFleetOrderState& preview   ,
                       CORE::CString* reason = GUCEF_NULL ) const;

    /** Active orders only: no new apply commands until it is resumed */
    TFleetControlResult HaltOrder( const CORE::CString& orderId, UInt64 nowMs );

    /** Orders halted by the operator only: apply continues where it stopped */
    TFleetControlResult ResumeOrder( const CORE::CString& orderId, UInt64 nowMs );

    /** Open orders only: nodes that were not told to apply are told to abort; final */
    TFleetControlResult CancelOrder( const CORE::CString& orderId, UInt64 nowMs );

    /** Forgets an order that is no longer open (completed, halted by threshold, expired or cancelled) */
    TFleetControlResult RemoveOrder( const CORE::CString& orderId );

    /** A node connected or its information changed; the flag connected of the node is taken as given */
    void OnNodeAnnounced( const CFleetNodeInfo& node, UInt64 nowMs );

    void OnNodeDisconnected( const CORE::CString& machineId, UInt64 nowMs );

    /**
     *  A node reports its state in an order.
     *
     *  @return whether the report was taken: a change of the recorded state, or the first PREPARING after the node was
     *          told to prepare (the coordinator records PREPARING itself when it does); false for duplicates and for
     *          ignored reports
     */
    bool OnNodeStatus( const CORE::CString& machineId   ,
                       const CORE::CString& orderId     ,
                       TFleetNodeState state            ,
                       const CORE::CString& detail      ,
                       UInt64 nowMs                     );

    /**
     *  A node answered a PREPARE with ALREADY_DONE: it is at the sequence of the order. A node the coordinator told to
     *  prepare was below the sequence when the order took it on, so it is recorded DONE (the node finished the order
     *  while the hub was away); a node that was not told anything is recorded SKIPPED.
     *
     *  @return as OnNodeStatus()
     */
    bool OnNodeAlreadyAtSequence( const CORE::CString& machineId   ,
                                  const CORE::CString& orderId     ,
                                  const CORE::CString& detail      ,
                                  UInt64 nowMs                     );

    /** Deadlines, the pauses between waves and the sending again of unanswered commands */
    void Tick( UInt64 nowMs );

    /**
     *  Hands over the commands produced since the last call, sorted by order (oldest first) and machine id; the commands
     *  for one node in one order keep the sequence they were produced in.
     *
     *  @return the number of commands
     */
    UInt32 TakeCommands( TFleetCommandVector& commands );

    /**
     *  What the node should do now in every order, oldest order first: the pull path for a node that connects or
     *  missed a push. Asking again gives the same answer. Handing out a prepare or apply command is recorded as if it
     *  were sent, so a node that pulled an apply is never told to abort.
     *
     *  @return the number of commands
     */
    UInt32 GetPendingActions( const CORE::CString& machineId ,
                              UInt64 nowMs                   ,
                              TFleetCommandVector& actions   );

    /** The state of the order, with whether each node is connected now; false for an unknown order */
    bool GetOrderState( const CORE::CString& orderId, CFleetOrderState& state ) const;

    /** The ids of the orders held, oldest first */
    void GetOrderIds( CORE::CString::StringVector& orderIds ) const;

    bool GetNodeInfo( const CORE::CString& machineId, CFleetNodeInfo& node ) const;

    /** The machine ids of the nodes that announced themselves, sorted: what a status page lists without asking for each node */
    void GetNodeIds( CORE::CString::StringVector& machineIds ) const;

    UInt32 GetNodeCount( void ) const;

    UInt32 GetOrderCount( void ) const;

    /** Commands produced and not taken yet */
    UInt32 GetQueuedCommandCount( void ) const;

    /** Diagnostics: reports for an order that is not held */
    UInt64 GetUnknownOrderReportCount( void ) const;

    /** Diagnostics: reports of a node the order does not address */
    UInt64 GetUnknownNodeReportCount( void ) const;

    /** Diagnostics: reports of a state a node cannot report, of a transition that is not possible, or after a terminal state */
    UInt64 GetImpossibleTransitionCount( void ) const;

    /** Diagnostics: reports of the state that was recorded already */
    UInt64 GetDuplicateReportCount( void ) const;

    /** Diagnostics: announcements without a machine id */
    UInt64 GetInvalidAnnouncementCount( void ) const;

    /** All ignored reports: unknown order, unknown node and impossible transitions */
    UInt64 GetIgnoredReportCount( void ) const;

    /** Stores the nodes and the orders with the state of every node in them; not the command queue, not the diagnostics */
    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Replaces the state with the stored one. Every node is not connected afterwards and the command queue is empty.
     *  Parts that cannot be read are left out and make it return false; the rest is restored.
     */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** A node in an order, with what is only kept in memory */
    class CMember
    {
        public:

        CFleetNodeOrderState state;
        bool awaitingReport;            /**< told to prepare or apply and no report since */

        CMember( void );
    };

    typedef GUCEF::map< CORE::CString, CMember > TMemberMap;

    /** An order with the state of its nodes and the indexes that follow from them */
    class COrderRecord
    {
        public:

        UInt64 index;                   /**< the position of the order among all orders ever taken on */
        CFleetOrder order;
        TFleetOrderStatus status;
        CORE::CString statusReason;
        UInt64 statusChangedMs;
        UInt32 currentWave;
        UInt32 waveCount;
        bool currentWaveEnded;
        UInt64 currentWaveEndedMs;
        bool hasCanaryWave;
        TMemberMap members;

        // follow from the members, see RebuildIndexes()
        GUCEF::vector< CORE::CString::StringVector > waveMembers;
        GUCEF::vector< UInt32 > waveOpenCounts;     /**< nodes per wave that are not in a terminal state */
        UInt32 stateCounts[ FLEETNODESTATE_COUNT ];  /**< of the recorded states */

        COrderRecord( void );
    };

    typedef GUCEF::map< UInt64, COrderRecord > TOrderMap;
    typedef GUCEF::map< CORE::CString, UInt64 > TOrderIndexMap;
    typedef GUCEF::map< CORE::CString, CFleetNodeInfo > TNodeMap;

    /** A command with what TakeCommands() sorts by */
    class CQueuedCommand
    {
        public:

        UInt64 orderIndex;
        UInt64 emission;
        CFleetCommand command;

        CQueuedCommand( void );

        bool operator<( const CQueuedCommand& other ) const;
    };

    typedef GUCEF::vector< CQueuedCommand > TQueuedCommandVector;

    bool IsAddressed( const CFleetOrder& order, const CFleetNodeInfo& node ) const;

    static TFleetNodeState GetInitialState( const CFleetOrder& order, const CFleetNodeInfo& node, CORE::CString* detail = GUCEF_NULL );

    void BuildRecord( const CFleetOrder& order, UInt64 nowMs, COrderRecord& record ) const;

    static void BuildWaves( COrderRecord& record );

    static void RebuildIndexes( COrderRecord& record );

    static void BuildState( const COrderRecord& record, const TNodeMap& nodes, CFleetOrderState& state );

    static bool IsTransitionPossible( const CFleetNodeOrderState& member, TFleetNodeState to );

    static bool IsApplying( const CFleetNodeOrderState& member );

    UInt32 AssignLateWave( COrderRecord& record, const CFleetNodeInfo& node, TFleetNodeState initialState ) const;

    void SetMemberState( COrderRecord& record, CMember& member, TFleetNodeState state, UInt64 nowMs );

    void SetStatus( COrderRecord& record, TFleetOrderStatus status, const CORE::CString& reason, UInt64 nowMs );

    /** The command the node needs now in the order, false for none */
    bool DeriveAction( const COrderRecord& record, const CMember& member, TFleetCommandType& type ) const;

    /** Records that the command is given to the node and, when queue is set, queues it for the transport */
    void IssueCommand( COrderRecord& record, CMember& member, TFleetCommandType type, UInt64 nowMs, bool queue, TFleetCommandVector* handedOut );

    void TryApplyMember( COrderRecord& record, CMember& member, UInt64 nowMs );

    void TryApplyWave( COrderRecord& record, UInt32 wave, UInt64 nowMs );

    void StopOrder( COrderRecord& record, TFleetOrderStatus status, const CORE::CString& reason, UInt64 nowMs );

    bool IsThresholdReached( const COrderRecord& record ) const;

    void UpdateProgress( COrderRecord& record, UInt64 nowMs );

    void ExpireDue( UInt64 nowMs );

    void SyncMember( COrderRecord& record, CMember& member, const CFleetNodeInfo& node, UInt64 nowMs );

    const CFleetNodeInfo* FindNode( const CORE::CString& machineId ) const;

    COrderRecord* FindOrder( const CORE::CString& orderId );

    const COrderRecord* FindOrder( const CORE::CString& orderId ) const;

    UInt64 m_retryIntervalMs;
    UInt64 m_nextOrderIndex;
    UInt64 m_nextEmission;
    TNodeMap m_nodes;
    TOrderMap m_orders;
    TOrderIndexMap m_orderIndexById;
    TQueuedCommandVector m_commands;
    UInt64 m_unknownOrderReports;
    UInt64 m_unknownNodeReports;
    UInt64 m_impossibleTransitions;
    UInt64 m_duplicateReports;
    UInt64 m_invalidAnnouncements;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETCOORDINATOR_H ? */
