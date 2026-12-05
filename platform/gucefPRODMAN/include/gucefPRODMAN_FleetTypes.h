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

#ifndef GUCEF_PRODMAN_FLEETTYPES_H
#define GUCEF_PRODMAN_FLEETTYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Whether a target of a node lets a hub decide when it updates (force push); the default is refusal */
enum EFleetForcePushPolicy
{
    FLEETFORCEPUSH_REFUSE = 0,
    FLEETFORCEPUSH_ACCEPT
};
typedef enum EFleetForcePushPolicy TFleetForcePushPolicy;

/**
 *  What kind of work an order is (contract gucef.patch 1.1): UPDATE brings the nodes to a release, the only kind of
 *  contract 1.0 and the default; VERIFY checks the install of a node against the release it has installed and reports
 *  whether it is intact; REPAIR does the same and restores what differs, stopping and starting the target around it.
 *  A node that does not know a kind refuses an order of it.
 */
enum EFleetOrderKind
{
    FLEETORDERKIND_UPDATE = 0,
    FLEETORDERKIND_VERIFY,
    FLEETORDERKIND_REPAIR,

    FLEETORDERKIND_COUNT
};
typedef enum EFleetOrderKind TFleetOrderKind;

/** What an order asks of the nodes: only download and stage, or stage and then switch to the release */
enum EFleetOrderMode
{
    FLEETORDERMODE_PREPARE_ONLY = 0,
    FLEETORDERMODE_PREPARE_AND_APPLY
};
typedef enum EFleetOrderMode TFleetOrderMode;

/** How the apply step of an order spreads over the nodes */
enum EFleetOrderStrategy
{
    FLEETORDERSTRATEGY_ALL_AT_ONCE = 0,  /**< every node applies as soon as it is prepared */
    FLEETORDERSTRATEGY_WAVES             /**< canary nodes first, then waves of a count or percentage of the nodes */
};
typedef enum EFleetOrderStrategy TFleetOrderStrategy;

/** The state of an order as a whole */
enum EFleetOrderStatus
{
    FLEETORDERSTATUS_ACTIVE = 0,
    FLEETORDERSTATUS_HALTED_BY_OPERATOR,    /**< no new apply commands until it is resumed; prepare continues */
    FLEETORDERSTATUS_HALTED_BY_THRESHOLD,   /**< the failure threshold was reached: final, no further prepare or apply */
    FLEETORDERSTATUS_COMPLETED,             /**< every node reached the end the order asked for */
    FLEETORDERSTATUS_EXPIRED,               /**< the deadline passed first: final, treated as a threshold halt */
    FLEETORDERSTATUS_CANCELLED              /**< cancelled by the operator: final */
};
typedef enum EFleetOrderStatus TFleetOrderStatus;

/**
 *  The state of one node within one order. The node reports PREPARING up to ROLLED_BACK; PENDING and ABORTED are the
 *  coordinator's own, and UNREACHABLE is only shown in queries: a PENDING node that is not connected.
 */
enum EFleetNodeState
{
    FLEETNODESTATE_PENDING = 0,     /**< addressed, nothing reported yet */
    FLEETNODESTATE_PREPARING,       /**< told to prepare, or reported it is downloading and staging */
    FLEETNODESTATE_PREPARED,        /**< the release is staged and verified */
    FLEETNODESTATE_APPLYING,
    FLEETNODESTATE_VERIFYING,       /**< applied, health check running */
    FLEETNODESTATE_DONE,
    FLEETNODESTATE_REFUSED,         /**< the target does not accept force push */
    FLEETNODESTATE_SKIPPED,         /**< already at or above the sequence of the order */
    FLEETNODESTATE_FAILED,
    FLEETNODESTATE_ROLLED_BACK,     /**< applied, failed its health check, and went back to the previous release */
    FLEETNODESTATE_ABORTED,         /**< told to abort because the order was halted, expired or cancelled */
    FLEETNODESTATE_UNREACHABLE,     /**< display only: PENDING and not connected */

    FLEETNODESTATE_COUNT
};
typedef enum EFleetNodeState TFleetNodeState;

/** What the coordinator asks the transport to tell a node */
enum EFleetCommandType
{
    FLEETCOMMAND_PREPARE = 0,
    FLEETCOMMAND_APPLY,
    FLEETCOMMAND_ABORT
};
typedef enum EFleetCommandType TFleetCommandType;

/*-------------------------------------------------------------------------*/

/**
 *  What a node answers a command with, at once: the work itself runs later and its progress follows as reports.
 *  ALREADY_DONE: the installed release is at or above the sequence of the order (prepare: the node skips the order,
 *  apply: it is done), or for an abort, there is nothing to abort. BUSY: try again later.
 */
enum EFleetNodeDecision
{
    FLEETDECISION_ACCEPTED = 0,
    FLEETDECISION_REFUSED,
    FLEETDECISION_ALREADY_DONE,
    FLEETDECISION_BUSY
};
typedef enum EFleetNodeDecision TFleetNodeDecision;

/** The answer to an order that is offered to the coordinator */
enum EFleetAddOrderResult
{
    FLEETADDORDER_ACCEPTED = 0,
    FLEETADDORDER_REFUSED_INVALID,          /**< the order does not validate */
    FLEETADDORDER_REFUSED_DUPLICATE_ID,     /**< an order with this id is already held */
    FLEETADDORDER_REFUSED_ACTIVE_DUPLICATE, /**< an active or operator-halted order for the same product, channel and sequence exists */
    FLEETADDORDER_REFUSED_EXPIRED           /**< the deadline has already passed */
};
typedef enum EFleetAddOrderResult TFleetAddOrderResult;

/** The answer to an operator command on an order */
enum EFleetControlResult
{
    FLEETCONTROL_DONE = 0,
    FLEETCONTROL_UNKNOWN_ORDER,
    FLEETCONTROL_NOT_ALLOWED                /**< not in the status the command needs */
};
typedef enum EFleetControlResult TFleetControlResult;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The names used in documents: "refuse", "accept" */
GUCEF_PRODMAN_PUBLIC_CPP CORE::CString FleetForcePushPolicyToString( TFleetForcePushPolicy policy );
GUCEF_PRODMAN_PUBLIC_CPP bool TryParseFleetForcePushPolicy( const CORE::CString& text, TFleetForcePushPolicy& policy );

/** "update", "verify", "repair" */
GUCEF_PRODMAN_PUBLIC_CPP CORE::CString FleetOrderKindToString( TFleetOrderKind kind );
GUCEF_PRODMAN_PUBLIC_CPP bool TryParseFleetOrderKind( const CORE::CString& text, TFleetOrderKind& kind );

/** The bit of the kind in a mask of kinds, as CFleetNodeInfo::orderKindMask holds them */
GUCEF_PRODMAN_PUBLIC_CPP UInt32 FleetOrderKindBit( TFleetOrderKind kind );

/** The mask of every kind this code carries out: what a node of this build announces */
GUCEF_PRODMAN_PUBLIC_CPP UInt32 GetAllFleetOrderKindsMask( void );

/** "prepareOnly", "prepareAndApply" */
GUCEF_PRODMAN_PUBLIC_CPP CORE::CString FleetOrderModeToString( TFleetOrderMode mode );
GUCEF_PRODMAN_PUBLIC_CPP bool TryParseFleetOrderMode( const CORE::CString& text, TFleetOrderMode& mode );

/** "allAtOnce", "waves" */
GUCEF_PRODMAN_PUBLIC_CPP CORE::CString FleetOrderStrategyToString( TFleetOrderStrategy strategy );
GUCEF_PRODMAN_PUBLIC_CPP bool TryParseFleetOrderStrategy( const CORE::CString& text, TFleetOrderStrategy& strategy );

/** "active", "haltedByOperator", "haltedByThreshold", "completed", "expired", "cancelled" */
GUCEF_PRODMAN_PUBLIC_CPP CORE::CString FleetOrderStatusToString( TFleetOrderStatus status );
GUCEF_PRODMAN_PUBLIC_CPP bool TryParseFleetOrderStatus( const CORE::CString& text, TFleetOrderStatus& status );

/** "pending", "preparing", "prepared", "applying", "verifying", "done", "refused", "skipped", "failed", "rolledBack", "aborted", "unreachable" */
GUCEF_PRODMAN_PUBLIC_CPP CORE::CString FleetNodeStateToString( TFleetNodeState state );
GUCEF_PRODMAN_PUBLIC_CPP bool TryParseFleetNodeState( const CORE::CString& text, TFleetNodeState& state );

/** "prepare", "apply", "abort" */
GUCEF_PRODMAN_PUBLIC_CPP CORE::CString FleetCommandTypeToString( TFleetCommandType type );
GUCEF_PRODMAN_PUBLIC_CPP bool TryParseFleetCommandType( const CORE::CString& text, TFleetCommandType& type );

/** DONE, REFUSED, SKIPPED, FAILED, ROLLED_BACK and ABORTED: a node in one of these never changes state in that order */
GUCEF_PRODMAN_PUBLIC_CPP bool IsFleetNodeStateTerminal( TFleetNodeState state );

/** The states a node may report: PREPARING up to and including ROLLED_BACK */
GUCEF_PRODMAN_PUBLIC_CPP bool IsFleetNodeStateReportable( TFleetNodeState state );

/** FAILED and ROLLED_BACK: what the abort policy of an order counts */
GUCEF_PRODMAN_PUBLIC_CPP bool IsFleetNodeStateFailure( TFleetNodeState state );

/** ACTIVE and HALTED_BY_OPERATOR: an order that can still make progress */
GUCEF_PRODMAN_PUBLIC_CPP bool IsFleetOrderStatusOpen( TFleetOrderStatus status );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_FLEETTYPES_H ? */
