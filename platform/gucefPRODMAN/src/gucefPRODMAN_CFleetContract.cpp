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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_COMCORE_CRPCCONTRACTBUILDER_H
#include "gucefCOMCORE_CRpcContractBuilder.h"
#define GUCEF_COMCORE_CRPCCONTRACTBUILDER_H
#endif /* GUCEF_COMCORE_CRPCCONTRACTBUILDER_H ? */

#include "gucefPRODMAN_CFleetContract.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CFleetContract::ContractName = "gucef.patch";
const UInt32 CFleetContract::ContractMajor;
const UInt32 CFleetContract::ContractMinor;
const char* CFleetContract::FleetServiceName = "Fleet";
const char* CFleetContract::NodeServiceName = "Node";
const char* CFleetContract::AnnouncePath = "gucef.patch.Fleet/Announce";
const char* CFleetContract::ReportStatusPath = "gucef.patch.Fleet/ReportStatus";
const char* CFleetContract::GetPendingOrdersPath = "gucef.patch.Fleet/GetPendingOrders";
const char* CFleetContract::PreparePath = "gucef.patch.Node/Prepare";
const char* CFleetContract::ApplyPath = "gucef.patch.Node/Apply";
const char* CFleetContract::AbortPath = "gucef.patch.Node/Abort";
const char* CFleetContract::GetStatusPath = "gucef.patch.Node/GetStatus";

/** The field numbers of the messages; a number is never used again for another meaning */
enum
{
    FIELD_TARGET_PRODUCT = 1, FIELD_TARGET_CHANNEL = 2, FIELD_TARGET_INSTALLEDSEQUENCE = 3, FIELD_TARGET_INSTALLEDVERSION = 4,
    FIELD_TARGET_FORCEPUSH = 5
};
enum
{
    FIELD_ANNOUNCE_MACHINEID = 1, FIELD_ANNOUNCE_NAME = 2, FIELD_ANNOUNCE_OS = 3, FIELD_ANNOUNCE_ARCH = 4,
    FIELD_ANNOUNCE_CAPABILITIES = 5, FIELD_ANNOUNCE_AGENTVERSION = 6, FIELD_ANNOUNCE_TARGETS = 7, FIELD_ANNOUNCE_ORDERKINDS = 8
};
enum
{
    FIELD_ANNOUNCEANSWER_ACCEPTED = 1, FIELD_ANNOUNCEANSWER_HUBTIMEUTCMS = 2, FIELD_ANNOUNCEANSWER_POLLINTERVALSECS = 3
};
enum
{
    FIELD_REPORT_MACHINEID = 1, FIELD_REPORT_ORDERID = 2, FIELD_REPORT_STATE = 3, FIELD_REPORT_DETAIL = 4,
    FIELD_REPORT_BYTESDONE = 5, FIELD_REPORT_BYTESTOTAL = 6
};
enum
{
    FIELD_REPORTANSWER_OK = 1
};
enum
{
    FIELD_PENDING_MACHINEID = 1
};
enum
{
    FIELD_PENDINGANSWER_ACTIONS = 1
};
enum
{
    FIELD_ACTION_TYPE = 1, FIELD_ACTION_ORDERID = 2, FIELD_ACTION_PRODUCT = 3, FIELD_ACTION_CHANNEL = 4,
    FIELD_ACTION_SEQUENCE = 5, FIELD_ACTION_MANIFESTSHA256 = 6, FIELD_ACTION_DEADLINEUTCMS = 7, FIELD_ACTION_KIND = 8
};
enum
{
    FIELD_ORDER_ORDERID = 1, FIELD_ORDER_PRODUCT = 2, FIELD_ORDER_CHANNEL = 3, FIELD_ORDER_SEQUENCE = 4,
    FIELD_ORDER_MANIFESTSHA256 = 5, FIELD_ORDER_DEADLINEUTCMS = 6, FIELD_ORDER_KIND = 7
};
enum
{
    FIELD_DECISION_RESULT = 1, FIELD_DECISION_REASON = 2
};
enum
{
    FIELD_ABORT_ORDERID = 1
};
enum
{
    FIELD_NODEORDER_ORDERID = 1, FIELD_NODEORDER_STATE = 2, FIELD_NODEORDER_DETAIL = 3
};
enum
{
    FIELD_STATUSANSWER_ORDERS = 1, FIELD_STATUSANSWER_TARGETS = 2
};

/** The minor that introduced everything of minor 0 */
static const UInt32 Since0 = 0;

/** The minor that introduced the kind of an order */
static const UInt32 Since1 = 1;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COMCORE::CRpcContractPtr
CFleetContract::BuildFleetContract( CORE::CString& error )
{GUCEF_TRACE;

    return BuildFleetContract( ContractMinor, error );
}

/*-------------------------------------------------------------------------*/

COMCORE::CRpcContractPtr
CFleetContract::BuildFleetContract( UInt32 minor, CORE::CString& error )
{GUCEF_TRACE;

    if ( minor > ContractMinor )
    {
        error = CORE::CString( ContractName ) + " " + CORE::ToString( ContractMajor ) + "." + CORE::ToString( minor ) +
                " is not known, the newest is " + CORE::ToString( ContractMajor ) + "." + CORE::ToString( ContractMinor );
        return COMCORE::CRpcContractPtr();
    }

    const COMCORE::TRpcCardinality single = COMCORE::RPC_CARDINALITY_SINGLE;
    const COMCORE::TRpcCardinality repeated = COMCORE::RPC_CARDINALITY_REPEATED;

    COMCORE::CRpcContractBuilder b( ContractName, ContractMajor, minor );
    b.SetDoc( "Force push: a hub tells the nodes it links to when to update a product to a named, signed release" );

    b.AddType( "FleetTarget", "A managed install on a node" );
    b.AddField( "FleetTarget", FIELD_TARGET_PRODUCT, "product", "string", single, Since0 );
    b.AddField( "FleetTarget", FIELD_TARGET_CHANNEL, "channel", "string", single, Since0 );
    b.AddField( "FleetTarget", FIELD_TARGET_INSTALLEDSEQUENCE, "installedSequence", "uint64", single, Since0 );
    b.AddField( "FleetTarget", FIELD_TARGET_INSTALLEDVERSION, "installedVersion", "string", single, Since0 );
    b.AddField( "FleetTarget", FIELD_TARGET_FORCEPUSH, "forcePush", "string", single, Since0 );

    b.AddType( "AnnounceRequest" );
    b.AddField( "AnnounceRequest", FIELD_ANNOUNCE_MACHINEID, "machineId", "string", single, Since0 );
    b.AddField( "AnnounceRequest", FIELD_ANNOUNCE_NAME, "name", "string", single, Since0 );
    b.AddField( "AnnounceRequest", FIELD_ANNOUNCE_OS, "os", "string", single, Since0 );
    b.AddField( "AnnounceRequest", FIELD_ANNOUNCE_ARCH, "arch", "string", single, Since0 );
    b.AddField( "AnnounceRequest", FIELD_ANNOUNCE_CAPABILITIES, "capabilities", "string", repeated, Since0 );
    b.AddField( "AnnounceRequest", FIELD_ANNOUNCE_AGENTVERSION, "agentVersion", "string", single, Since0 );
    b.AddField( "AnnounceRequest", FIELD_ANNOUNCE_TARGETS, "targets", "FleetTarget", repeated, Since0 );
    if ( minor >= Since1 )
        b.AddField( "AnnounceRequest", FIELD_ANNOUNCE_ORDERKINDS, "orderKinds", "string", repeated, Since1 );
    b.AddType( "AnnounceResponse" );
    b.AddField( "AnnounceResponse", FIELD_ANNOUNCEANSWER_ACCEPTED, "accepted", "bool", single, Since0 );
    b.AddField( "AnnounceResponse", FIELD_ANNOUNCEANSWER_HUBTIMEUTCMS, "hubTimeUtcMs", "uint64", single, Since0 );
    b.AddField( "AnnounceResponse", FIELD_ANNOUNCEANSWER_POLLINTERVALSECS, "pollIntervalSecs", "uint32", single, Since0 );

    b.AddType( "ReportStatusRequest" );
    b.AddField( "ReportStatusRequest", FIELD_REPORT_MACHINEID, "machineId", "string", single, Since0 );
    b.AddField( "ReportStatusRequest", FIELD_REPORT_ORDERID, "orderId", "string", single, Since0 );
    b.AddField( "ReportStatusRequest", FIELD_REPORT_STATE, "state", "string", single, Since0 );
    b.AddField( "ReportStatusRequest", FIELD_REPORT_DETAIL, "detail", "string", single, Since0 );
    b.AddField( "ReportStatusRequest", FIELD_REPORT_BYTESDONE, "bytesDone", "uint64", single, Since0 );
    b.AddField( "ReportStatusRequest", FIELD_REPORT_BYTESTOTAL, "bytesTotal", "uint64", single, Since0 );
    b.AddType( "ReportStatusResponse" );
    b.AddField( "ReportStatusResponse", FIELD_REPORTANSWER_OK, "ok", "bool", single, Since0 );

    b.AddType( "GetPendingOrdersRequest" );
    b.AddField( "GetPendingOrdersRequest", FIELD_PENDING_MACHINEID, "machineId", "string", single, Since0 );
    b.AddType( "PendingAction", "What the node should do now in one order" );
    b.AddField( "PendingAction", FIELD_ACTION_TYPE, "type", "string", single, Since0 );
    b.AddField( "PendingAction", FIELD_ACTION_ORDERID, "orderId", "string", single, Since0 );
    b.AddField( "PendingAction", FIELD_ACTION_PRODUCT, "product", "string", single, Since0 );
    b.AddField( "PendingAction", FIELD_ACTION_CHANNEL, "channel", "string", single, Since0 );
    b.AddField( "PendingAction", FIELD_ACTION_SEQUENCE, "sequence", "uint64", single, Since0 );
    b.AddField( "PendingAction", FIELD_ACTION_MANIFESTSHA256, "manifestSha256", "string", single, Since0 );
    b.AddField( "PendingAction", FIELD_ACTION_DEADLINEUTCMS, "deadlineUtcMs", "uint64", single, Since0 );
    if ( minor >= Since1 )
        b.AddField( "PendingAction", FIELD_ACTION_KIND, "kind", "string", single, Since1 );
    b.AddType( "GetPendingOrdersResponse" );
    b.AddField( "GetPendingOrdersResponse", FIELD_PENDINGANSWER_ACTIONS, "actions", "PendingAction", repeated, Since0 );

    b.AddType( "OrderRequest", "A prepare or apply command" );
    b.AddField( "OrderRequest", FIELD_ORDER_ORDERID, "orderId", "string", single, Since0 );
    b.AddField( "OrderRequest", FIELD_ORDER_PRODUCT, "product", "string", single, Since0 );
    b.AddField( "OrderRequest", FIELD_ORDER_CHANNEL, "channel", "string", single, Since0 );
    b.AddField( "OrderRequest", FIELD_ORDER_SEQUENCE, "sequence", "uint64", single, Since0 );
    b.AddField( "OrderRequest", FIELD_ORDER_MANIFESTSHA256, "manifestSha256", "string", single, Since0 );
    b.AddField( "OrderRequest", FIELD_ORDER_DEADLINEUTCMS, "deadlineUtcMs", "uint64", single, Since0 );
    if ( minor >= Since1 )
        b.AddField( "OrderRequest", FIELD_ORDER_KIND, "kind", "string", single, Since1 );
    b.AddType( "AbortRequest" );
    b.AddField( "AbortRequest", FIELD_ABORT_ORDERID, "orderId", "string", single, Since0 );
    b.AddType( "DecisionResponse", "The answer of a node, given at once; the work follows as reports" );
    b.AddField( "DecisionResponse", FIELD_DECISION_RESULT, "result", "string", single, Since0 );
    b.AddField( "DecisionResponse", FIELD_DECISION_REASON, "reason", "string", single, Since0 );
    b.AddType( "GetStatusRequest" );
    b.AddType( "NodeOrderStatus" );
    b.AddField( "NodeOrderStatus", FIELD_NODEORDER_ORDERID, "orderId", "string", single, Since0 );
    b.AddField( "NodeOrderStatus", FIELD_NODEORDER_STATE, "state", "string", single, Since0 );
    b.AddField( "NodeOrderStatus", FIELD_NODEORDER_DETAIL, "detail", "string", single, Since0 );
    b.AddType( "GetStatusResponse" );
    b.AddField( "GetStatusResponse", FIELD_STATUSANSWER_ORDERS, "orders", "NodeOrderStatus", repeated, Since0 );
    b.AddField( "GetStatusResponse", FIELD_STATUSANSWER_TARGETS, "targets", "FleetTarget", repeated, Since0 );

    b.AddService( FleetServiceName, 1, Since0 );
    b.AddMethod( FleetServiceName, 1, "Announce", COMCORE::RPC_METHODKIND_UNARY, "AnnounceRequest", "AnnounceResponse",
                 GUCEF_RPC_METHODFLAG_IDEMPOTENT, 0, Since0 );
    b.AddMethod( FleetServiceName, 2, "ReportStatus", COMCORE::RPC_METHODKIND_UNARY, "ReportStatusRequest", "ReportStatusResponse",
                 GUCEF_RPC_METHODFLAG_IDEMPOTENT, 0, Since0 );
    b.AddMethod( FleetServiceName, 3, "GetPendingOrders", COMCORE::RPC_METHODKIND_UNARY, "GetPendingOrdersRequest", "GetPendingOrdersResponse",
                 GUCEF_RPC_METHODFLAG_IDEMPOTENT, 0, Since0 );

    b.AddService( NodeServiceName, 2, Since0 );
    b.AddMethod( NodeServiceName, 1, "Prepare", COMCORE::RPC_METHODKIND_UNARY, "OrderRequest", "DecisionResponse",
                 GUCEF_RPC_METHODFLAG_IDEMPOTENT, 0, Since0 );
    b.AddMethod( NodeServiceName, 2, "Apply", COMCORE::RPC_METHODKIND_UNARY, "OrderRequest", "DecisionResponse",
                 GUCEF_RPC_METHODFLAG_IDEMPOTENT, 0, Since0 );
    b.AddMethod( NodeServiceName, 3, "Abort", COMCORE::RPC_METHODKIND_UNARY, "AbortRequest", "DecisionResponse",
                 GUCEF_RPC_METHODFLAG_IDEMPOTENT, 0, Since0 );
    b.AddMethod( NodeServiceName, 4, "GetStatus", COMCORE::RPC_METHODKIND_UNARY, "GetStatusRequest", "GetStatusResponse",
                 GUCEF_RPC_METHODFLAG_IDEMPOTENT, 0, Since0 );

    return b.Build( error );
}

/*-------------------------------------------------------------------------*/

const char*
CFleetContract::GetMethodPathOfCommand( TFleetCommandType type )
{GUCEF_TRACE;

    switch ( type )
    {
        case FLEETCOMMAND_PREPARE: return PreparePath;
        case FLEETCOMMAND_APPLY: return ApplyPath;
        case FLEETCOMMAND_ABORT: return AbortPath;
        default: return GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetContract::NodeStateToWire( TFleetNodeState state )
{GUCEF_TRACE;

    switch ( state )
    {
        case FLEETNODESTATE_PENDING: return "PENDING";
        case FLEETNODESTATE_PREPARING: return "PREPARING";
        case FLEETNODESTATE_PREPARED: return "PREPARED";
        case FLEETNODESTATE_APPLYING: return "APPLYING";
        case FLEETNODESTATE_VERIFYING: return "VERIFYING";
        case FLEETNODESTATE_DONE: return "DONE";
        case FLEETNODESTATE_REFUSED: return "REFUSED";
        case FLEETNODESTATE_SKIPPED: return "SKIPPED";
        case FLEETNODESTATE_FAILED: return "FAILED";
        case FLEETNODESTATE_ROLLED_BACK: return "ROLLED_BACK";
        case FLEETNODESTATE_ABORTED: return "ABORTED";
        case FLEETNODESTATE_UNREACHABLE: return "UNREACHABLE";
        default: return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

bool
CFleetContract::TryParseWireNodeState( const CORE::CString& text, TFleetNodeState& state )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) FLEETNODESTATE_COUNT; ++i )
    {
        if ( NodeStateToWire( (TFleetNodeState) i ) == text )
        {
            state = (TFleetNodeState) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetContract::OrderKindToWire( TFleetOrderKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case FLEETORDERKIND_UPDATE: return "UPDATE";
        case FLEETORDERKIND_VERIFY: return "VERIFY";
        case FLEETORDERKIND_REPAIR: return "REPAIR";
        default: return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

TFleetOrderKind
CFleetContract::ParseWireOrderKind( const CORE::CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() )
        return FLEETORDERKIND_UPDATE;
    for ( UInt32 i=0; i<(UInt32) FLEETORDERKIND_COUNT; ++i )
        if ( OrderKindToWire( (TFleetOrderKind) i ) == text )
            return (TFleetOrderKind) i;
    return FLEETORDERKIND_COUNT;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetContract::CommandTypeToWire( TFleetCommandType type )
{GUCEF_TRACE;

    switch ( type )
    {
        case FLEETCOMMAND_PREPARE: return "PREPARE";
        case FLEETCOMMAND_APPLY: return "APPLY";
        case FLEETCOMMAND_ABORT: return "ABORT";
        default: return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

bool
CFleetContract::TryParseWireCommandType( const CORE::CString& text, TFleetCommandType& type )
{GUCEF_TRACE;

    if ( "PREPARE" == text )
        type = FLEETCOMMAND_PREPARE;
    else
    if ( "APPLY" == text )
        type = FLEETCOMMAND_APPLY;
    else
    if ( "ABORT" == text )
        type = FLEETCOMMAND_ABORT;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetContract::DecisionToWire( TFleetNodeDecision decision )
{GUCEF_TRACE;

    switch ( decision )
    {
        case FLEETDECISION_ACCEPTED: return "ACCEPTED";
        case FLEETDECISION_REFUSED: return "REFUSED";
        case FLEETDECISION_ALREADY_DONE: return "ALREADY_DONE";
        case FLEETDECISION_BUSY: return "BUSY";
        default: return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

bool
CFleetContract::TryParseWireDecision( const CORE::CString& text, TFleetNodeDecision& decision )
{GUCEF_TRACE;

    if ( "ACCEPTED" == text )
        decision = FLEETDECISION_ACCEPTED;
    else
    if ( "REFUSED" == text )
        decision = FLEETDECISION_REFUSED;
    else
    if ( "ALREADY_DONE" == text )
        decision = FLEETDECISION_ALREADY_DONE;
    else
    if ( "BUSY" == text )
        decision = FLEETDECISION_BUSY;
    else
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetContract::GetReportedStateOfDecision( TFleetCommandType type, TFleetNodeDecision decision, TFleetNodeState& state )
{GUCEF_TRACE;

    if ( FLEETCOMMAND_PREPARE == type )
    {
        if ( FLEETDECISION_REFUSED == decision )
        {
            state = FLEETNODESTATE_REFUSED;
            return true;
        }
        if ( FLEETDECISION_ALREADY_DONE == decision )
        {
            state = FLEETNODESTATE_SKIPPED;
            return true;
        }
        return false;
    }
    if ( FLEETCOMMAND_APPLY == type )
    {
        if ( FLEETDECISION_REFUSED == decision )
        {
            state = FLEETNODESTATE_FAILED;
            return true;
        }
        if ( FLEETDECISION_ALREADY_DONE == decision )
        {
            state = FLEETNODESTATE_DONE;
            return true;
        }
        return false;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CFleetContract::WriteTarget( const CFleetNodeTarget& target, COMCORE::CRpcMessage& message )
{GUCEF_TRACE;

    message.SetString( FIELD_TARGET_PRODUCT, target.product );
    message.SetString( FIELD_TARGET_CHANNEL, target.channel );
    message.SetUInt64( FIELD_TARGET_INSTALLEDSEQUENCE, target.installedSequence );
    message.SetString( FIELD_TARGET_INSTALLEDVERSION, target.installedVersion );
    message.SetString( FIELD_TARGET_FORCEPUSH, FleetForcePushPolicyToString( target.forcePush ) );
}

/*-------------------------------------------------------------------------*/

bool
CFleetContract::ReadTarget( const COMCORE::CRpcMessage& message, CFleetNodeTarget& target )
{GUCEF_TRACE;

    target = CFleetNodeTarget();
    target.product = message.GetString( FIELD_TARGET_PRODUCT );
    target.channel = message.GetString( FIELD_TARGET_CHANNEL );
    target.installedSequence = message.GetUInt64( FIELD_TARGET_INSTALLEDSEQUENCE );
    target.installedVersion = message.GetString( FIELD_TARGET_INSTALLEDVERSION );

    // a policy that is missing or not known is the default: refusal
    const CORE::CString policy = message.GetString( FIELD_TARGET_FORCEPUSH );
    target.forcePush = FLEETFORCEPUSH_REFUSE;
    if ( !policy.IsNULLOrEmpty() && !TryParseFleetForcePushPolicy( policy, target.forcePush ) )
        target.forcePush = FLEETFORCEPUSH_REFUSE;
    return !target.product.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CFleetContract::WriteAnnounceRequest( const CFleetNodeInfo& node, const CORE::CString& agentVersion, COMCORE::CRpcMessage& request )
{GUCEF_TRACE;

    request.SetString( FIELD_ANNOUNCE_MACHINEID, node.machineId );
    request.SetString( FIELD_ANNOUNCE_NAME, node.name );
    request.SetString( FIELD_ANNOUNCE_OS, node.os );
    request.SetString( FIELD_ANNOUNCE_ARCH, node.arch );
    for ( size_t i=0; i<node.capabilities.size(); ++i )
        request.Add( FIELD_ANNOUNCE_CAPABILITIES, CORE::CVariant( node.capabilities[ i ] ) );
    request.SetString( FIELD_ANNOUNCE_AGENTVERSION, agentVersion );
    for ( size_t i=0; i<node.targets.size(); ++i )
    {
        COMCORE::CRpcMessage* target = request.AddMessage( FIELD_ANNOUNCE_TARGETS );
        if ( GUCEF_NULL != target )
            WriteTarget( node.targets[ i ], *target );
    }
    // the kinds the node carries out (minor 1); a node that announces none knows updates only
    if ( 0 != node.orderKindMask )
    {
        for ( UInt32 k=0; k<(UInt32) FLEETORDERKIND_COUNT; ++k )
            if ( 0 != ( node.orderKindMask & FleetOrderKindBit( (TFleetOrderKind) k ) ) )
                request.Add( FIELD_ANNOUNCE_ORDERKINDS, CORE::CVariant( OrderKindToWire( (TFleetOrderKind) k ) ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CFleetContract::ReadAnnounceRequest( const COMCORE::CRpcMessage& request, CFleetNodeInfo& node, CORE::CString& agentVersion )
{GUCEF_TRACE;

    node = CFleetNodeInfo();
    node.machineId = request.GetString( FIELD_ANNOUNCE_MACHINEID );
    node.name = request.GetString( FIELD_ANNOUNCE_NAME );
    node.os = request.GetString( FIELD_ANNOUNCE_OS );
    node.arch = request.GetString( FIELD_ANNOUNCE_ARCH );
    const UInt32 capabilityCount = request.GetCount( FIELD_ANNOUNCE_CAPABILITIES );
    for ( UInt32 i=0; i<capabilityCount; ++i )
    {
        CORE::CVariant value;
        if ( request.GetAt( FIELD_ANNOUNCE_CAPABILITIES, i, value ) )
            node.capabilities.push_back( value.AsString() );
    }
    agentVersion = request.GetString( FIELD_ANNOUNCE_AGENTVERSION );
    const UInt32 kindCount = request.GetCount( FIELD_ANNOUNCE_ORDERKINDS );
    for ( UInt32 i=0; i<kindCount; ++i )
    {
        CORE::CVariant value;
        if ( request.GetAt( FIELD_ANNOUNCE_ORDERKINDS, i, value ) )
        {
            // a kind of a later minor is not one this hub can order: it is left out
            const TFleetOrderKind kind = ParseWireOrderKind( value.AsString() );
            if ( (UInt32) kind < (UInt32) FLEETORDERKIND_COUNT )
                node.orderKindMask |= FleetOrderKindBit( kind );
        }
    }

    bool ok = !node.machineId.IsNULLOrEmpty();
    const UInt32 targetCount = request.GetCount( FIELD_ANNOUNCE_TARGETS );
    for ( UInt32 i=0; i<targetCount; ++i )
    {
        const COMCORE::CRpcMessage* message = request.GetMessageAt( FIELD_ANNOUNCE_TARGETS, i );
        CFleetNodeTarget target;
        if ( GUCEF_NULL != message && ReadTarget( *message, target ) )
            node.targets.push_back( target );
        else
            ok = false;
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CFleetContract::WriteAnnounceResponse( bool accepted, UInt64 hubTimeUtcMs, UInt32 pollIntervalSecs, COMCORE::CRpcMessage& response )
{GUCEF_TRACE;

    response.SetBool( FIELD_ANNOUNCEANSWER_ACCEPTED, accepted );
    response.SetUInt64( FIELD_ANNOUNCEANSWER_HUBTIMEUTCMS, hubTimeUtcMs );
    response.SetUInt32( FIELD_ANNOUNCEANSWER_POLLINTERVALSECS, pollIntervalSecs );
}

/*-------------------------------------------------------------------------*/

void
CFleetContract::ReadAnnounceResponse( const COMCORE::CRpcMessage& response, bool& accepted, UInt64& hubTimeUtcMs, UInt32& pollIntervalSecs )
{GUCEF_TRACE;

    accepted = response.GetBool( FIELD_ANNOUNCEANSWER_ACCEPTED );
    hubTimeUtcMs = response.GetUInt64( FIELD_ANNOUNCEANSWER_HUBTIMEUTCMS );
    pollIntervalSecs = response.GetUInt32( FIELD_ANNOUNCEANSWER_POLLINTERVALSECS );
}

/*-------------------------------------------------------------------------*/

void
CFleetContract::WriteReportStatusRequest( const CORE::CString& machineId, const CFleetNodeOrderStatus& status, COMCORE::CRpcMessage& request )
{GUCEF_TRACE;

    request.SetString( FIELD_REPORT_MACHINEID, machineId );
    request.SetString( FIELD_REPORT_ORDERID, status.orderId );
    request.SetString( FIELD_REPORT_STATE, NodeStateToWire( status.state ) );
    request.SetString( FIELD_REPORT_DETAIL, status.detail );
    request.SetUInt64( FIELD_REPORT_BYTESDONE, status.bytesDone );
    request.SetUInt64( FIELD_REPORT_BYTESTOTAL, status.bytesTotal );
}

/*-------------------------------------------------------------------------*/

bool
CFleetContract::ReadReportStatusRequest( const COMCORE::CRpcMessage& request, CORE::CString& machineId, CFleetNodeOrderStatus& status )
{GUCEF_TRACE;

    status = CFleetNodeOrderStatus();
    machineId = request.GetString( FIELD_REPORT_MACHINEID );
    status.orderId = request.GetString( FIELD_REPORT_ORDERID );
    status.detail = request.GetString( FIELD_REPORT_DETAIL );
    status.bytesDone = request.GetUInt64( FIELD_REPORT_BYTESDONE );
    status.bytesTotal = request.GetUInt64( FIELD_REPORT_BYTESTOTAL );
    const bool stateKnown = TryParseWireNodeState( request.GetString( FIELD_REPORT_STATE ), status.state );
    return stateKnown && !status.orderId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CFleetContract::WriteReportStatusResponse( bool ok, COMCORE::CRpcMessage& response )
{GUCEF_TRACE;

    response.SetBool( FIELD_REPORTANSWER_OK, ok );
}

/*-------------------------------------------------------------------------*/

bool
CFleetContract::ReadReportStatusResponse( const COMCORE::CRpcMessage& response )
{GUCEF_TRACE;

    return response.GetBool( FIELD_REPORTANSWER_OK );
}

/*-------------------------------------------------------------------------*/

void
CFleetContract::WriteGetPendingOrdersRequest( const CORE::CString& machineId, COMCORE::CRpcMessage& request )
{GUCEF_TRACE;

    request.SetString( FIELD_PENDING_MACHINEID, machineId );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetContract::ReadGetPendingOrdersRequest( const COMCORE::CRpcMessage& request )
{GUCEF_TRACE;

    return request.GetString( FIELD_PENDING_MACHINEID );
}

/*-------------------------------------------------------------------------*/

void
CFleetContract::WriteGetPendingOrdersResponse( const TFleetCommandVector& actions, COMCORE::CRpcMessage& response )
{GUCEF_TRACE;

    for ( size_t i=0; i<actions.size(); ++i )
    {
        COMCORE::CRpcMessage* action = response.AddMessage( FIELD_PENDINGANSWER_ACTIONS );
        if ( GUCEF_NULL == action )
            continue;
        const CFleetCommand& command = actions[ i ];
        action->SetString( FIELD_ACTION_TYPE, CommandTypeToWire( command.type ) );
        action->SetString( FIELD_ACTION_ORDERID, command.orderId );
        action->SetString( FIELD_ACTION_PRODUCT, command.product );
        action->SetString( FIELD_ACTION_CHANNEL, command.channel );
        action->SetUInt64( FIELD_ACTION_SEQUENCE, command.sequence );
        action->SetString( FIELD_ACTION_MANIFESTSHA256, command.manifestSha256 );
        action->SetUInt64( FIELD_ACTION_DEADLINEUTCMS, command.deadlineUtcMs );
        if ( FLEETORDERKIND_UPDATE != command.kind )
            action->SetString( FIELD_ACTION_KIND, OrderKindToWire( command.kind ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CFleetContract::ReadGetPendingOrdersResponse( const COMCORE::CRpcMessage& response, const CORE::CString& machineId, TFleetCommandVector& actions )
{GUCEF_TRACE;

    actions.clear();
    bool ok = true;
    const UInt32 count = response.GetCount( FIELD_PENDINGANSWER_ACTIONS );
    for ( UInt32 i=0; i<count; ++i )
    {
        const COMCORE::CRpcMessage* action = response.GetMessageAt( FIELD_PENDINGANSWER_ACTIONS, i );
        CFleetCommand command;
        if ( GUCEF_NULL == action || !TryParseWireCommandType( action->GetString( FIELD_ACTION_TYPE ), command.type ) )
        {
            ok = false;
            continue;
        }
        command.machineId = machineId;
        command.orderId = action->GetString( FIELD_ACTION_ORDERID );
        command.product = action->GetString( FIELD_ACTION_PRODUCT );
        command.channel = action->GetString( FIELD_ACTION_CHANNEL );
        command.sequence = action->GetUInt64( FIELD_ACTION_SEQUENCE );
        command.manifestSha256 = action->GetString( FIELD_ACTION_MANIFESTSHA256 );
        command.deadlineUtcMs = action->GetUInt64( FIELD_ACTION_DEADLINEUTCMS );
        command.kind = ParseWireOrderKind( action->GetString( FIELD_ACTION_KIND ) );
        if ( command.orderId.IsNULLOrEmpty() )
        {
            ok = false;
            continue;
        }
        actions.push_back( command );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

void
CFleetContract::WriteOrderRequest( const CFleetCommand& command, COMCORE::CRpcMessage& request )
{GUCEF_TRACE;

    request.SetString( FIELD_ORDER_ORDERID, command.orderId );
    request.SetString( FIELD_ORDER_PRODUCT, command.product );
    request.SetString( FIELD_ORDER_CHANNEL, command.channel );
    request.SetUInt64( FIELD_ORDER_SEQUENCE, command.sequence );
    request.SetString( FIELD_ORDER_MANIFESTSHA256, command.manifestSha256 );
    request.SetUInt64( FIELD_ORDER_DEADLINEUTCMS, command.deadlineUtcMs );
    if ( FLEETORDERKIND_UPDATE != command.kind )
        request.SetString( FIELD_ORDER_KIND, OrderKindToWire( command.kind ) );
}

/*-------------------------------------------------------------------------*/

bool
CFleetContract::ReadOrderRequest( const COMCORE::CRpcMessage& request, TFleetCommandType type, const CORE::CString& machineId, CFleetCommand& command )
{GUCEF_TRACE;

    command = CFleetCommand();
    command.type = type;
    command.machineId = machineId;
    command.orderId = request.GetString( FIELD_ORDER_ORDERID );
    command.product = request.GetString( FIELD_ORDER_PRODUCT );
    command.channel = request.GetString( FIELD_ORDER_CHANNEL );
    command.sequence = request.GetUInt64( FIELD_ORDER_SEQUENCE );
    command.manifestSha256 = request.GetString( FIELD_ORDER_MANIFESTSHA256 );
    command.deadlineUtcMs = request.GetUInt64( FIELD_ORDER_DEADLINEUTCMS );
    command.kind = ParseWireOrderKind( request.GetString( FIELD_ORDER_KIND ) );
    return !command.orderId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CFleetContract::WriteAbortRequest( const CORE::CString& orderId, COMCORE::CRpcMessage& request )
{GUCEF_TRACE;

    request.SetString( FIELD_ABORT_ORDERID, orderId );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetContract::ReadAbortRequest( const COMCORE::CRpcMessage& request )
{GUCEF_TRACE;

    return request.GetString( FIELD_ABORT_ORDERID );
}

/*-------------------------------------------------------------------------*/

void
CFleetContract::WriteDecisionResponse( TFleetNodeDecision decision, const CORE::CString& reason, COMCORE::CRpcMessage& response )
{GUCEF_TRACE;

    response.SetString( FIELD_DECISION_RESULT, DecisionToWire( decision ) );
    response.SetString( FIELD_DECISION_REASON, reason );
}

/*-------------------------------------------------------------------------*/

bool
CFleetContract::ReadDecisionResponse( const COMCORE::CRpcMessage& response, TFleetNodeDecision& decision, CORE::CString& reason )
{GUCEF_TRACE;

    reason = response.GetString( FIELD_DECISION_REASON );
    return TryParseWireDecision( response.GetString( FIELD_DECISION_RESULT ), decision );
}

/*-------------------------------------------------------------------------*/

void
CFleetContract::WriteGetStatusResponse( const TFleetNodeOrderStatusVector& orders, const TFleetNodeTargetVector& targets, COMCORE::CRpcMessage& response )
{GUCEF_TRACE;

    for ( size_t i=0; i<orders.size(); ++i )
    {
        COMCORE::CRpcMessage* order = response.AddMessage( FIELD_STATUSANSWER_ORDERS );
        if ( GUCEF_NULL == order )
            continue;
        order->SetString( FIELD_NODEORDER_ORDERID, orders[ i ].orderId );
        order->SetString( FIELD_NODEORDER_STATE, NodeStateToWire( orders[ i ].state ) );
        order->SetString( FIELD_NODEORDER_DETAIL, orders[ i ].detail );
    }
    for ( size_t i=0; i<targets.size(); ++i )
    {
        COMCORE::CRpcMessage* target = response.AddMessage( FIELD_STATUSANSWER_TARGETS );
        if ( GUCEF_NULL != target )
            WriteTarget( targets[ i ], *target );
    }
}

/*-------------------------------------------------------------------------*/

bool
CFleetContract::ReadGetStatusResponse( const COMCORE::CRpcMessage& response, TFleetNodeOrderStatusVector& orders, TFleetNodeTargetVector& targets )
{GUCEF_TRACE;

    orders.clear();
    targets.clear();
    bool ok = true;
    const UInt32 orderCount = response.GetCount( FIELD_STATUSANSWER_ORDERS );
    for ( UInt32 i=0; i<orderCount; ++i )
    {
        const COMCORE::CRpcMessage* message = response.GetMessageAt( FIELD_STATUSANSWER_ORDERS, i );
        CFleetNodeOrderStatus order;
        if ( GUCEF_NULL == message || !TryParseWireNodeState( message->GetString( FIELD_NODEORDER_STATE ), order.state ) )
        {
            ok = false;
            continue;
        }
        order.orderId = message->GetString( FIELD_NODEORDER_ORDERID );
        order.detail = message->GetString( FIELD_NODEORDER_DETAIL );
        orders.push_back( order );
    }
    const UInt32 targetCount = response.GetCount( FIELD_STATUSANSWER_TARGETS );
    for ( UInt32 i=0; i<targetCount; ++i )
    {
        const COMCORE::CRpcMessage* message = response.GetMessageAt( FIELD_STATUSANSWER_TARGETS, i );
        CFleetNodeTarget target;
        if ( GUCEF_NULL != message && ReadTarget( *message, target ) )
            targets.push_back( target );
        else
            ok = false;
    }
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
