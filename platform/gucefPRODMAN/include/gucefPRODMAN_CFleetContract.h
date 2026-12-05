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

#ifndef GUCEF_PRODMAN_CFLEETCONTRACT_H
#define GUCEF_PRODMAN_CFLEETCONTRACT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COMCORE_CRPCCONTRACT_H
#include "gucefCOMCORE_CRpcContract.h"
#define GUCEF_COMCORE_CRPCCONTRACT_H
#endif /* GUCEF_COMCORE_CRPCCONTRACT_H ? */

#ifndef GUCEF_COMCORE_CRPCMESSAGE_H
#include "gucefCOMCORE_CRpcMessage.h"
#define GUCEF_COMCORE_CRPCMESSAGE_H
#endif /* GUCEF_COMCORE_CRPCMESSAGE_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODEINFO_H
#include "gucefPRODMAN_CFleetNodeInfo.h"
#define GUCEF_PRODMAN_CFLEETNODEINFO_H
#endif /* GUCEF_PRODMAN_CFLEETNODEINFO_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCOMMAND_H
#include "gucefPRODMAN_CFleetCommand.h"
#define GUCEF_PRODMAN_CFLEETCOMMAND_H
#endif /* GUCEF_PRODMAN_CFLEETCOMMAND_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODEORDERSTATUS_H
#include "gucefPRODMAN_CFleetNodeOrderStatus.h"
#define GUCEF_PRODMAN_CFLEETNODEORDERSTATUS_H
#endif /* GUCEF_PRODMAN_CFLEETNODEORDERSTATUS_H ? */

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
 *  The wire contract of force push, gucef.patch 1.1, and the conversion between its messages and the fleet value
 *  types. A contract of its own beside gucef.lab, so its minors move independently: a hub or node without it simply
 *  does not bind, and a caller of a method its peer does not have gets UNIMPLEMENTED.
 *
 *  Service Fleet, hosted by the hub and called by the nodes:
 *    Announce( AnnounceRequest{ 1 machineId, 2 name, 3 os, 4 arch, 5 capabilities (repeated), 6 agentVersion,
 *              7 targets (repeated FleetTarget) } ) -> AnnounceResponse{ 1 accepted, 2 hubTimeUtcMs, 3 pollIntervalSecs }
 *    ReportStatus( ReportStatusRequest{ 1 machineId, 2 orderId, 3 state, 4 detail, 5 bytesDone, 6 bytesTotal } )
 *              -> ReportStatusResponse{ 1 ok }
 *    GetPendingOrders( GetPendingOrdersRequest{ 1 machineId } ) -> GetPendingOrdersResponse{ 1 actions (repeated PendingAction) }
 *  Service Node, hosted by the node and called by the hub over the session the node opened:
 *    Prepare( OrderRequest ) -> DecisionResponse{ 1 result, 2 reason }
 *    Apply( OrderRequest ) -> DecisionResponse
 *    Abort( AbortRequest{ 1 orderId } ) -> DecisionResponse
 *    GetStatus( GetStatusRequest{} ) -> GetStatusResponse{ 1 orders (repeated NodeOrderStatus), 2 targets (repeated FleetTarget) }
 *  with
 *    FleetTarget{ 1 product, 2 channel, 3 installedSequence, 4 installedVersion, 5 forcePush ("accept" or "refuse") }
 *    PendingAction{ 1 type, 2 orderId, 3 product, 4 channel, 5 sequence, 6 manifestSha256, 7 deadlineUtcMs, 8 kind (minor 1) }
 *    OrderRequest{ 1 orderId, 2 product, 3 channel, 4 sequence, 5 manifestSha256, 6 deadlineUtcMs, 7 kind (minor 1) }
 *    NodeOrderStatus{ 1 orderId, 2 state, 3 detail }
 *
 *  Minor 1 adds the kind of an order, in the field kind of OrderRequest and PendingAction and as the announced list
 *  orderKinds (field 8, repeated, of AnnounceRequest). The kind is the text UPDATE, VERIFY or REPAIR; a message without
 *  it is an UPDATE, and a writer leaves it out for an UPDATE, so what an update looks like on the wire is what it was in
 *  minor 0. A reader that does not know the minor ignores fields it does not know, which would turn a VERIFY into an
 *  UPDATE: the rule that prevents it is on the hub. A node announces the kinds it carries out in orderKinds; a node that
 *  announces none (minor 0) is taken to know UPDATE only, and the hub records it REFUSED for an order of another kind
 *  and tells it nothing. A node of minor 1 that reads a kind it does not know (a later minor) answers REFUSED with that
 *  reason, over the push path and, as a report, over the pull path.
 *
 *  Enumerations travel as upper case text: a type PREPARE, APPLY, ABORT; a state PREPARING, PREPARED, APPLYING,
 *  VERIFYING, DONE, REFUSED, SKIPPED, FAILED, ROLLED_BACK; a result ACCEPTED, REFUSED, ALREADY_DONE, BUSY. Times are
 *  milliseconds since 1970-01-01 UTC. Field numbers are never used again for another meaning.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetContract
{
    public:

    static const char* ContractName;            /**< "gucef.patch" */
    static const UInt32 ContractMajor = 1;
    static const UInt32 ContractMinor = 1;      /**< the newest minor this code knows */

    static const char* FleetServiceName;        /**< "Fleet", within the contract */
    static const char* NodeServiceName;         /**< "Node", within the contract */

    static const char* AnnouncePath;            /**< "gucef.patch.Fleet/Announce" */
    static const char* ReportStatusPath;
    static const char* GetPendingOrdersPath;
    static const char* PreparePath;             /**< "gucef.patch.Node/Prepare" */
    static const char* ApplyPath;
    static const char* AbortPath;
    static const char* GetStatusPath;

    /** The contract of the newest minor */
    static COMCORE::CRpcContractPtr BuildFleetContract( CORE::CString& error );

    /**
     *  The contract as a peer of that minor offers it: the methods and types of that minor only. NULL with the error for
     *  a minor above ContractMinor
     */
    static COMCORE::CRpcContractPtr BuildFleetContract( UInt32 minor, CORE::CString& error );

    /** The method of the Node service that carries the command */
    static const char* GetMethodPathOfCommand( TFleetCommandType type );

    /** Wire texts of the enumerations, see the class description */
    static CORE::CString NodeStateToWire( TFleetNodeState state );
    static bool TryParseWireNodeState( const CORE::CString& text, TFleetNodeState& state );
    static CORE::CString CommandTypeToWire( TFleetCommandType type );
    static bool TryParseWireCommandType( const CORE::CString& text, TFleetCommandType& type );
    static CORE::CString DecisionToWire( TFleetNodeDecision decision );
    static bool TryParseWireDecision( const CORE::CString& text, TFleetNodeDecision& decision );
    static CORE::CString OrderKindToWire( TFleetOrderKind kind );

    /**
     *  The kind of the wire text: an empty text is an UPDATE (a minor 0 peer), a known text its kind, anything else
     *  FLEETORDERKIND_COUNT, which no code carries out: the node refuses it
     */
    static TFleetOrderKind ParseWireOrderKind( const CORE::CString& text );

    /**
     *  The state the coordinator records for an answer of a node to a command, the same whether the command was pushed
     *  or pulled: a refused prepare REFUSED, a refused apply FAILED (a node told to apply cannot refuse any more), an
     *  already done prepare SKIPPED, an already done apply DONE. False when the answer changes nothing: ACCEPTED (the
     *  reports follow), BUSY (asked again later) and every answer to an abort.
     */
    static bool GetReportedStateOfDecision( TFleetCommandType type, TFleetNodeDecision decision, TFleetNodeState& state );

    /** FleetTarget */
    static void WriteTarget( const CFleetNodeTarget& target, COMCORE::CRpcMessage& message );
    static bool ReadTarget( const COMCORE::CRpcMessage& message, CFleetNodeTarget& target );

    /**
     *  AnnounceRequest from the node: its identity, platform, capabilities and targets. The flags approved and connected
     *  are the hub's: Read leaves them false. Read fails without a machine id or with a target that cannot be read.
     */
    static void WriteAnnounceRequest( const CFleetNodeInfo& node, const CORE::CString& agentVersion, COMCORE::CRpcMessage& request );
    static bool ReadAnnounceRequest( const COMCORE::CRpcMessage& request, CFleetNodeInfo& node, CORE::CString& agentVersion );

    static void WriteAnnounceResponse( bool accepted, UInt64 hubTimeUtcMs, UInt32 pollIntervalSecs, COMCORE::CRpcMessage& response );
    static void ReadAnnounceResponse( const COMCORE::CRpcMessage& response, bool& accepted, UInt64& hubTimeUtcMs, UInt32& pollIntervalSecs );

    /** ReportStatusRequest; Read fails without an order id or with a state text that is not known */
    static void WriteReportStatusRequest( const CORE::CString& machineId, const CFleetNodeOrderStatus& status, COMCORE::CRpcMessage& request );
    static bool ReadReportStatusRequest( const COMCORE::CRpcMessage& request, CORE::CString& machineId, CFleetNodeOrderStatus& status );

    static void WriteReportStatusResponse( bool ok, COMCORE::CRpcMessage& response );
    static bool ReadReportStatusResponse( const COMCORE::CRpcMessage& response );

    static void WriteGetPendingOrdersRequest( const CORE::CString& machineId, COMCORE::CRpcMessage& request );
    static CORE::CString ReadGetPendingOrdersRequest( const COMCORE::CRpcMessage& request );

    /**
     *  GetPendingOrdersResponse. Read gives the actions it could read with the machine id given; false when one could
     *  not be read (an unknown type, no order id): such an action is left out
     */
    static void WriteGetPendingOrdersResponse( const TFleetCommandVector& actions, COMCORE::CRpcMessage& response );
    static bool ReadGetPendingOrdersResponse( const COMCORE::CRpcMessage& response, const CORE::CString& machineId, TFleetCommandVector& actions );

    /** OrderRequest of Prepare and Apply; Read sets the type and machine id given and fails without an order id */
    static void WriteOrderRequest( const CFleetCommand& command, COMCORE::CRpcMessage& request );
    static bool ReadOrderRequest( const COMCORE::CRpcMessage& request, TFleetCommandType type, const CORE::CString& machineId, CFleetCommand& command );

    static void WriteAbortRequest( const CORE::CString& orderId, COMCORE::CRpcMessage& request );
    static CORE::CString ReadAbortRequest( const COMCORE::CRpcMessage& request );

    /** DecisionResponse; Read fails for a result text that is not known */
    static void WriteDecisionResponse( TFleetNodeDecision decision, const CORE::CString& reason, COMCORE::CRpcMessage& response );
    static bool ReadDecisionResponse( const COMCORE::CRpcMessage& response, TFleetNodeDecision& decision, CORE::CString& reason );

    /** GetStatusResponse; Read gives what it could read, false when an entry could not be read */
    static void WriteGetStatusResponse( const TFleetNodeOrderStatusVector& orders, const TFleetNodeTargetVector& targets, COMCORE::CRpcMessage& response );
    static bool ReadGetStatusResponse( const COMCORE::CRpcMessage& response, TFleetNodeOrderStatusVector& orders, TFleetNodeTargetVector& targets );

    private:

    CFleetContract( void );                                 /**< not implemented: a holder of static members */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETCONTRACT_H ? */
