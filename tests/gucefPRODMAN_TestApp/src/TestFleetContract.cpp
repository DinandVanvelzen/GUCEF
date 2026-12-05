/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_COMCORE_CRPCSTATUS_H
#include "gucefCOMCORE_CRpcStatus.h"
#define GUCEF_COMCORE_CRPCSTATUS_H
#endif /* GUCEF_COMCORE_CRPCSTATUS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCONTRACT_H
#include "gucefPRODMAN_CFleetContract.h"
#define GUCEF_PRODMAN_CFLEETCONTRACT_H
#endif /* GUCEF_PRODMAN_CFLEETCONTRACT_H ? */

#ifndef GUCEF_PRODMAN_CFLEETDEFAULTACCESSPOLICY_H
#include "gucefPRODMAN_CFleetDefaultAccessPolicy.h"
#define GUCEF_PRODMAN_CFLEETDEFAULTACCESSPOLICY_H
#endif /* GUCEF_PRODMAN_CFLEETDEFAULTACCESSPOLICY_H ? */

#include "TestFleetHelpers.h"
#include "TestFleetContract.h"

using namespace GUCEF;
using namespace GUCEF::PRODMAN;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Encodes the message and decodes it into a new message of the type, as a receiver would */
static bool
RoundTrip( const COMCORE::CRpcContractPtr& contract, const char* typeName, const COMCORE::CRpcMessage& sent, COMCORE::CRpcMessage& received )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !sent.Encode( bytes ) )
        return false;
    received = contract->NewMessage( typeName );
    if ( !received.IsBound() )
        return false;
    COMCORE::CRpcStatus status;
    return received.Decode( bytes.GetConstBufferPtr(), bytes.GetDataSize(), status );
}

/*-------------------------------------------------------------------------*/

static COMCORE::CRpcContractPtr
Contract( void )
{GUCEF_TRACE;

    CORE::CString error;
    COMCORE::CRpcContractPtr contract = CFleetContract::BuildFleetContract( error );
    if ( contract.IsNULL() )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetContract test: the contract does not build: " << error );
    return contract;
}

/*-------------------------------------------------------------------------*/

static CFleetCommand
MakeCommand( TFleetCommandType type )
{GUCEF_TRACE;

    return CFleetCommand( type, "m1", "order-1", FLEETTEST_PRODUCT, FLEETTEST_CHANNEL, 7, FLEETTEST_DIGEST, 1893456000000ULL );
}

/*-------------------------------------------------------------------------*/

static void
PerformBuildTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FleetContract: gucef.patch 1.1 builds with the services Fleet and Node and every method" )
    try
    {
        COMCORE::CRpcContractPtr contract = Contract();
        ASSERT_TRUE( !contract.IsNULL() );
        if ( contract.IsNULL() )
            return;
        ASSERT_TRUE( contract->GetName() == "gucef.patch" );
        ASSERT_TRUE( 1 == contract->GetMajor() && 1 == contract->GetMinor() );
        ASSERT_TRUE( CFleetContract::ContractMinor == contract->GetMinor() );
        ASSERT_TRUE( 2 == contract->GetServiceCount() );
        ASSERT_TRUE( GUCEF_NULL != contract->FindService( "Fleet" ) && GUCEF_NULL != contract->FindService( "Node" ) );
        const char* paths[] = { CFleetContract::AnnouncePath, CFleetContract::ReportStatusPath, CFleetContract::GetPendingOrdersPath,
                                CFleetContract::PreparePath, CFleetContract::ApplyPath, CFleetContract::AbortPath, CFleetContract::GetStatusPath };
        for ( UInt32 i=0; i<sizeof( paths ) / sizeof( paths[ 0 ] ); ++i )
            ASSERT_TRUE( GUCEF_NULL != contract->FindMethod( paths[ i ] ) );
        ASSERT_TRUE( CORE::CString( CFleetContract::PreparePath ) == CFleetContract::GetMethodPathOfCommand( FLEETCOMMAND_PREPARE ) );
        ASSERT_TRUE( CORE::CString( CFleetContract::ApplyPath ) == CFleetContract::GetMethodPathOfCommand( FLEETCOMMAND_APPLY ) );
        ASSERT_TRUE( CORE::CString( CFleetContract::AbortPath ) == CFleetContract::GetMethodPathOfCommand( FLEETCOMMAND_ABORT ) );

        // the same minor builds the same contract: the hash is what peers compare
        COMCORE::CRpcContractPtr again = Contract();
        ASSERT_TRUE( !again.IsNULL() && again->GetHash() == contract->GetHash() );

        // the authoring form round trips, so the contract can be published as a document
        CORE::CDataNode document;
        ASSERT_TRUE( contract->SaveToDataNode( document ) );
        CORE::CString error;
        COMCORE::CRpcContractPtr loaded = COMCORE::CRpcContract::LoadFromDataNode( document, error );
        ASSERT_TRUE( !loaded.IsNULL() && loaded->GetHash() == contract->GetHash() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetContract: Minor 1 adds the kind of an order and the announced kinds, as fields; minor 0 is the contract it was: its peers ignore what they do not know" )
    try
    {
        CORE::CString error;
        COMCORE::CRpcContractPtr minor0 = CFleetContract::BuildFleetContract( 0, error );
        if ( minor0.IsNULL() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetContract test: minor 0 does not build: " << error );
        COMCORE::CRpcContractPtr minor1 = CFleetContract::BuildFleetContract( 1, error );
        if ( minor1.IsNULL() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetContract test: minor 1 does not build: " << error );
        ASSERT_TRUE( !minor0.IsNULL() && !minor1.IsNULL() );
        if ( minor0.IsNULL() || minor1.IsNULL() )
            return;
        ASSERT_TRUE( 0 == minor0->GetMinor() && 1 == minor1->GetMinor() && minor0->GetHash() != minor1->GetHash() );

        // the same services and methods, and a message of minor 0 is read by minor 1 as it was: the kind is simply not there
        ASSERT_TRUE( minor0->GetServiceCount() == minor1->GetServiceCount() );
        COMCORE::CRpcMessage old = minor0->NewMessage( "OrderRequest" );
        CFleetCommand update = MakeCommand( FLEETCOMMAND_PREPARE );
        update.machineId.Clear();
        CFleetContract::WriteOrderRequest( update, old );
        COMCORE::CRpcMessage read = minor1->NewMessage( "OrderRequest" );
        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( old.Encode( bytes ) );
        COMCORE::CRpcStatus status;
        ASSERT_TRUE( read.Decode( bytes.GetConstBufferPtr(), bytes.GetDataSize(), status ) );
        CFleetCommand command;
        ASSERT_TRUE( CFleetContract::ReadOrderRequest( read, FLEETCOMMAND_PREPARE, CORE::CString::Empty, command ) && FLEETORDERKIND_UPDATE == command.kind && command == update );

        // a node of minor 1 that talks to a hub of minor 0 (the messages it makes are of minor 0): what it adds is dropped, what a hub of
        // minor 0 reads is what it always read, and the node does not break
        CFleetNodeInfo node = MakeFleetNode( "m1", "node-1", 3 );
        node.orderKindMask = GetAllFleetOrderKindsMask();
        COMCORE::CRpcMessage announce = minor0->NewMessage( "AnnounceRequest" );
        CFleetContract::WriteAnnounceRequest( node, "GUPPatchingService", announce );
        COMCORE::CRpcMessage announced = minor0->NewMessage( "AnnounceRequest" );
        CORE::CDynamicBuffer announceBytes;
        ASSERT_TRUE( announce.Encode( announceBytes ) );
        ASSERT_TRUE( announced.Decode( announceBytes.GetConstBufferPtr(), announceBytes.GetDataSize(), status ) );
        CFleetNodeInfo readNode;
        CORE::CString agent;
        ASSERT_TRUE( CFleetContract::ReadAnnounceRequest( announced, readNode, agent ) && "m1" == readNode.machineId && 1 == readNode.targets.size() );
        COMCORE::CRpcMessage repairRequest = minor0->NewMessage( "OrderRequest" );
        CFleetCommand repair = update;
        repair.kind = FLEETORDERKIND_REPAIR;
        CFleetContract::WriteOrderRequest( repair, repairRequest );
        CORE::CDynamicBuffer repairBytes;
        ASSERT_TRUE( repairRequest.Encode( repairBytes ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetContract: A minor this code does not know is refused with a reason" )
    try
    {
        CORE::CString error;
        ASSERT_TRUE( !CFleetContract::BuildFleetContract( 0, error ).IsNULL() );
        error.Clear();
        ASSERT_TRUE( CFleetContract::BuildFleetContract( CFleetContract::ContractMinor + 1, error ).IsNULL() );
        ASSERT_FALSE( error.IsNULLOrEmpty() );
        error.Clear();
        ASSERT_TRUE( CFleetContract::BuildFleetContract( 1000, error ).IsNULL() );
        ASSERT_FALSE( error.IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformEnumerationTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FleetContract: Wire texts of states, command types and results round trip; unknown texts are refused" )
    try
    {
        const char* reportable[] = { "PREPARING", "PREPARED", "APPLYING", "VERIFYING", "DONE", "REFUSED", "SKIPPED", "FAILED", "ROLLED_BACK" };
        for ( UInt32 i=0; i<sizeof( reportable ) / sizeof( reportable[ 0 ] ); ++i )
        {
            TFleetNodeState state = FLEETNODESTATE_COUNT;
            ASSERT_TRUE( CFleetContract::TryParseWireNodeState( reportable[ i ], state ) );
            ASSERT_TRUE( IsFleetNodeStateReportable( state ) );
            ASSERT_TRUE( CFleetContract::NodeStateToWire( state ) == reportable[ i ] );
        }
        for ( UInt32 i=0; i<(UInt32) FLEETNODESTATE_COUNT; ++i )
        {
            TFleetNodeState state = FLEETNODESTATE_COUNT;
            ASSERT_TRUE( CFleetContract::TryParseWireNodeState( CFleetContract::NodeStateToWire( (TFleetNodeState) i ), state ) && (UInt32) state == i );
        }
        TFleetNodeState state = FLEETNODESTATE_PENDING;
        ASSERT_FALSE( CFleetContract::TryParseWireNodeState( "preparing", state ) );
        ASSERT_FALSE( CFleetContract::TryParseWireNodeState( "", state ) );

        const TFleetCommandType types[] = { FLEETCOMMAND_PREPARE, FLEETCOMMAND_APPLY, FLEETCOMMAND_ABORT };
        for ( UInt32 i=0; i<3; ++i )
        {
            TFleetCommandType type = FLEETCOMMAND_ABORT;
            ASSERT_TRUE( CFleetContract::TryParseWireCommandType( CFleetContract::CommandTypeToWire( types[ i ] ), type ) && type == types[ i ] );
        }
        ASSERT_TRUE( CFleetContract::CommandTypeToWire( FLEETCOMMAND_PREPARE ) == "PREPARE" );
        TFleetCommandType type = FLEETCOMMAND_PREPARE;
        ASSERT_FALSE( CFleetContract::TryParseWireCommandType( "REBOOT", type ) );

        const TFleetNodeDecision decisions[] = { FLEETDECISION_ACCEPTED, FLEETDECISION_REFUSED, FLEETDECISION_ALREADY_DONE, FLEETDECISION_BUSY };
        const char* decisionTexts[] = { "ACCEPTED", "REFUSED", "ALREADY_DONE", "BUSY" };
        for ( UInt32 i=0; i<4; ++i )
        {
            TFleetNodeDecision decision = FLEETDECISION_BUSY;
            ASSERT_TRUE( CFleetContract::DecisionToWire( decisions[ i ] ) == decisionTexts[ i ] );
            ASSERT_TRUE( CFleetContract::TryParseWireDecision( decisionTexts[ i ], decision ) && decision == decisions[ i ] );
        }
        TFleetNodeDecision decision = FLEETDECISION_ACCEPTED;
        ASSERT_FALSE( CFleetContract::TryParseWireDecision( "MAYBE", decision ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetContract: The kind of an order has wire texts: none is an update, a text that is not known is not a kind this code carries out" )
    try
    {
        ASSERT_TRUE( CFleetContract::OrderKindToWire( FLEETORDERKIND_UPDATE ) == "UPDATE" && CFleetContract::OrderKindToWire( FLEETORDERKIND_VERIFY ) == "VERIFY" &&
                     CFleetContract::OrderKindToWire( FLEETORDERKIND_REPAIR ) == "REPAIR" );
        for ( UInt32 k=0; k<(UInt32) FLEETORDERKIND_COUNT; ++k )
            ASSERT_TRUE( (TFleetOrderKind) k == CFleetContract::ParseWireOrderKind( CFleetContract::OrderKindToWire( (TFleetOrderKind) k ) ) );
        ASSERT_TRUE( FLEETORDERKIND_UPDATE == CFleetContract::ParseWireOrderKind( CORE::CString::Empty ) );
        ASSERT_TRUE( FLEETORDERKIND_COUNT == CFleetContract::ParseWireOrderKind( "RESTART" ) );
        ASSERT_TRUE( FLEETORDERKIND_COUNT == CFleetContract::ParseWireOrderKind( "repair" ) );
        ASSERT_TRUE( CFleetContract::OrderKindToWire( FLEETORDERKIND_COUNT ).IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetContract: The answers of a node map to the states the coordinator records, the same for push and pull" )
    try
    {
        TFleetNodeState state = FLEETNODESTATE_COUNT;
        ASSERT_TRUE( CFleetContract::GetReportedStateOfDecision( FLEETCOMMAND_PREPARE, FLEETDECISION_REFUSED, state ) && FLEETNODESTATE_REFUSED == state );
        ASSERT_TRUE( CFleetContract::GetReportedStateOfDecision( FLEETCOMMAND_PREPARE, FLEETDECISION_ALREADY_DONE, state ) && FLEETNODESTATE_SKIPPED == state );
        ASSERT_TRUE( CFleetContract::GetReportedStateOfDecision( FLEETCOMMAND_APPLY, FLEETDECISION_REFUSED, state ) && FLEETNODESTATE_FAILED == state );
        ASSERT_TRUE( CFleetContract::GetReportedStateOfDecision( FLEETCOMMAND_APPLY, FLEETDECISION_ALREADY_DONE, state ) && FLEETNODESTATE_DONE == state );
        ASSERT_FALSE( CFleetContract::GetReportedStateOfDecision( FLEETCOMMAND_PREPARE, FLEETDECISION_ACCEPTED, state ) );
        ASSERT_FALSE( CFleetContract::GetReportedStateOfDecision( FLEETCOMMAND_PREPARE, FLEETDECISION_BUSY, state ) );
        ASSERT_FALSE( CFleetContract::GetReportedStateOfDecision( FLEETCOMMAND_APPLY, FLEETDECISION_ACCEPTED, state ) );
        ASSERT_FALSE( CFleetContract::GetReportedStateOfDecision( FLEETCOMMAND_APPLY, FLEETDECISION_BUSY, state ) );
        ASSERT_FALSE( CFleetContract::GetReportedStateOfDecision( FLEETCOMMAND_ABORT, FLEETDECISION_REFUSED, state ) );
        ASSERT_FALSE( CFleetContract::GetReportedStateOfDecision( FLEETCOMMAND_ABORT, FLEETDECISION_ALREADY_DONE, state ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformMessageTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FleetContract: Every message of Fleet round trips through its encoding" )
    try
    {
        COMCORE::CRpcContractPtr contract = Contract();
        if ( contract.IsNULL() )
        {
            ERRORHERE;
            return;
        }

        // Announce: a node with two targets, one that refuses force push
        CFleetNodeInfo node = MakeFleetNode( "m1", "node-1", 5, FLEETFORCEPUSH_ACCEPT );
        node.capabilities.push_back( "llm" );
        node.orderKindMask = GetAllFleetOrderKindsMask();      // the kinds it carries out (minor 1)
        CFleetNodeTarget second;
        second.product = "gucef-mcp";
        second.channel = "beta";
        second.installedSequence = 1234567890123ULL;
        second.installedVersion = "1.99.20261128";
        second.forcePush = FLEETFORCEPUSH_REFUSE;
        node.targets.push_back( second );
        COMCORE::CRpcMessage message = contract->NewMessage( "AnnounceRequest" );
        CFleetContract::WriteAnnounceRequest( node, "GUPPatchingService 1.0", message );
        COMCORE::CRpcMessage received;
        ASSERT_TRUE( RoundTrip( contract, "AnnounceRequest", message, received ) );
        CFleetNodeInfo readNode;
        CORE::CString agentVersion;
        ASSERT_TRUE( CFleetContract::ReadAnnounceRequest( received, readNode, agentVersion ) );
        ASSERT_TRUE( agentVersion == "GUPPatchingService 1.0" );
        // approved and connected are the hub's to decide: they do not travel
        ASSERT_FALSE( readNode.approved );
        ASSERT_FALSE( readNode.connected );
        readNode.approved = node.approved;
        readNode.connected = node.connected;
        ASSERT_TRUE( readNode == node );

        COMCORE::CRpcMessage answer = contract->NewMessage( "AnnounceResponse" );
        CFleetContract::WriteAnnounceResponse( true, 1893456000123ULL, 45, answer );
        ASSERT_TRUE( RoundTrip( contract, "AnnounceResponse", answer, received ) );
        bool accepted = false;
        UInt64 hubTime = 0;
        UInt32 poll = 0;
        CFleetContract::ReadAnnounceResponse( received, accepted, hubTime, poll );
        ASSERT_TRUE( accepted && 1893456000123ULL == hubTime && 45 == poll );

        // ReportStatus with progress
        CFleetNodeOrderStatus status( "order-1", FLEETNODESTATE_PREPARING, "downloading", 1024, 4096 );
        message = contract->NewMessage( "ReportStatusRequest" );
        CFleetContract::WriteReportStatusRequest( "m1", status, message );
        ASSERT_TRUE( RoundTrip( contract, "ReportStatusRequest", message, received ) );
        CORE::CString machineId;
        CFleetNodeOrderStatus readStatus;
        ASSERT_TRUE( CFleetContract::ReadReportStatusRequest( received, machineId, readStatus ) );
        ASSERT_TRUE( machineId == "m1" && readStatus == status );
        answer = contract->NewMessage( "ReportStatusResponse" );
        CFleetContract::WriteReportStatusResponse( true, answer );
        ASSERT_TRUE( RoundTrip( contract, "ReportStatusResponse", answer, received ) && CFleetContract::ReadReportStatusResponse( received ) );

        // GetPendingOrders: every action type, with the deadline
        message = contract->NewMessage( "GetPendingOrdersRequest" );
        CFleetContract::WriteGetPendingOrdersRequest( "m1", message );
        ASSERT_TRUE( RoundTrip( contract, "GetPendingOrdersRequest", message, received ) );
        ASSERT_TRUE( CFleetContract::ReadGetPendingOrdersRequest( received ) == "m1" );
        TFleetCommandVector actions;
        actions.push_back( MakeCommand( FLEETCOMMAND_PREPARE ) );
        actions.push_back( MakeCommand( FLEETCOMMAND_APPLY ) );
        actions.push_back( MakeCommand( FLEETCOMMAND_ABORT ) );
        actions[ 2 ].orderId = "order-2";
        actions.push_back( MakeCommand( FLEETCOMMAND_PREPARE ) );
        actions.back().orderId = "order-3";
        actions.back().kind = FLEETORDERKIND_REPAIR;
        actions.push_back( MakeCommand( FLEETCOMMAND_APPLY ) );
        actions.back().orderId = "order-3";
        actions.back().kind = FLEETORDERKIND_REPAIR;
        answer = contract->NewMessage( "GetPendingOrdersResponse" );
        CFleetContract::WriteGetPendingOrdersResponse( actions, answer );
        ASSERT_TRUE( RoundTrip( contract, "GetPendingOrdersResponse", answer, received ) );
        TFleetCommandVector readActions;
        ASSERT_TRUE( CFleetContract::ReadGetPendingOrdersResponse( received, "m1", readActions ) );
        ASSERT_TRUE( readActions == actions && FLEETORDERKIND_UPDATE == readActions[ 0 ].kind && FLEETORDERKIND_REPAIR == readActions[ 4 ].kind );

        // a node that announced no kinds writes no list: the hub reads that as updates only
        CFleetNodeInfo legacyNode = MakeFleetNode( "m2", "node-2", 1 );
        message = contract->NewMessage( "AnnounceRequest" );
        CFleetContract::WriteAnnounceRequest( legacyNode, "old", message );
        ASSERT_TRUE( 0 == message.GetCount( 8 ) );
        ASSERT_TRUE( RoundTrip( contract, "AnnounceRequest", message, received ) );
        ASSERT_TRUE( CFleetContract::ReadAnnounceRequest( received, readNode, agentVersion ) && 0 == readNode.orderKindMask && !readNode.SupportsOrderKind( FLEETORDERKIND_REPAIR ) );

        // an empty answer is no answer of an error
        answer = contract->NewMessage( "GetPendingOrdersResponse" );
        CFleetContract::WriteGetPendingOrdersResponse( TFleetCommandVector(), answer );
        ASSERT_TRUE( RoundTrip( contract, "GetPendingOrdersResponse", answer, received ) );
        ASSERT_TRUE( CFleetContract::ReadGetPendingOrdersResponse( received, "m1", readActions ) && readActions.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetContract: Every message of Node round trips through its encoding" )
    try
    {
        COMCORE::CRpcContractPtr contract = Contract();
        if ( contract.IsNULL() )
        {
            ERRORHERE;
            return;
        }

        const TFleetCommandType types[] = { FLEETCOMMAND_PREPARE, FLEETCOMMAND_APPLY };
        for ( UInt32 i=0; i<2; ++i )
        {
            CFleetCommand command = MakeCommand( types[ i ] );
            command.machineId.Clear();
            COMCORE::CRpcMessage message = contract->NewMessage( "OrderRequest" );
            CFleetContract::WriteOrderRequest( command, message );
            COMCORE::CRpcMessage received;
            ASSERT_TRUE( RoundTrip( contract, "OrderRequest", message, received ) );
            CFleetCommand read;
            ASSERT_TRUE( CFleetContract::ReadOrderRequest( received, types[ i ], CORE::CString::Empty, read ) );
            ASSERT_TRUE( read == command );
        }

        // the kind rides in the command: an update writes none, a repair and a verify do, a kind of a later minor reads as one no node carries out
        for ( UInt32 k=1; k<(UInt32) FLEETORDERKIND_COUNT; ++k )
        {
            CFleetCommand command = MakeCommand( FLEETCOMMAND_APPLY );
            command.machineId.Clear();
            command.kind = (TFleetOrderKind) k;
            COMCORE::CRpcMessage message = contract->NewMessage( "OrderRequest" );
            CFleetContract::WriteOrderRequest( command, message );
            COMCORE::CRpcMessage received;
            ASSERT_TRUE( RoundTrip( contract, "OrderRequest", message, received ) );
            CFleetCommand read;
            ASSERT_TRUE( CFleetContract::ReadOrderRequest( received, FLEETCOMMAND_APPLY, CORE::CString::Empty, read ) && read == command && command.kind == read.kind );
        }
        {
            CFleetCommand update = MakeCommand( FLEETCOMMAND_APPLY );
            COMCORE::CRpcMessage message = contract->NewMessage( "OrderRequest" );
            CFleetContract::WriteOrderRequest( update, message );
            ASSERT_TRUE( message.GetString( 7 ).IsNULLOrEmpty() );
            COMCORE::CRpcMessage future = contract->NewMessage( "OrderRequest" );
            CFleetContract::WriteOrderRequest( update, future );
            future.SetString( 7, "RESTART" );
            COMCORE::CRpcMessage received;
            ASSERT_TRUE( RoundTrip( contract, "OrderRequest", future, received ) );
            CFleetCommand read;
            ASSERT_TRUE( CFleetContract::ReadOrderRequest( received, FLEETCOMMAND_APPLY, "m1", read ) && FLEETORDERKIND_COUNT == read.kind );
        }

        COMCORE::CRpcMessage message = contract->NewMessage( "AbortRequest" );
        CFleetContract::WriteAbortRequest( "order-9", message );
        COMCORE::CRpcMessage received;
        ASSERT_TRUE( RoundTrip( contract, "AbortRequest", message, received ) );
        ASSERT_TRUE( CFleetContract::ReadAbortRequest( received ) == "order-9" );

        const TFleetNodeDecision decisions[] = { FLEETDECISION_ACCEPTED, FLEETDECISION_REFUSED, FLEETDECISION_ALREADY_DONE, FLEETDECISION_BUSY };
        for ( UInt32 i=0; i<4; ++i )
        {
            COMCORE::CRpcMessage answer = contract->NewMessage( "DecisionResponse" );
            CFleetContract::WriteDecisionResponse( decisions[ i ], "reason " + CORE::UInt32ToString( i ), answer );
            ASSERT_TRUE( RoundTrip( contract, "DecisionResponse", answer, received ) );
            TFleetNodeDecision decision = FLEETDECISION_BUSY;
            CORE::CString reason;
            ASSERT_TRUE( CFleetContract::ReadDecisionResponse( received, decision, reason ) );
            ASSERT_TRUE( decision == decisions[ i ] && reason == "reason " + CORE::UInt32ToString( i ) );
        }

        TFleetNodeOrderStatusVector orders;
        orders.push_back( CFleetNodeOrderStatus( "order-1", FLEETNODESTATE_PREPARED, "staged" ) );
        orders.push_back( CFleetNodeOrderStatus( "order-2", FLEETNODESTATE_ROLLED_BACK, "health check failed" ) );
        TFleetNodeTargetVector targets = MakeFleetNode( "m1", "node-1", 3 ).targets;
        COMCORE::CRpcMessage answer = contract->NewMessage( "GetStatusResponse" );
        CFleetContract::WriteGetStatusResponse( orders, targets, answer );
        ASSERT_TRUE( RoundTrip( contract, "GetStatusResponse", answer, received ) );
        TFleetNodeOrderStatusVector readOrders;
        TFleetNodeTargetVector readTargets;
        ASSERT_TRUE( CFleetContract::ReadGetStatusResponse( received, readOrders, readTargets ) );
        ASSERT_TRUE( readOrders == orders && readTargets == targets );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetContract: Messages that cannot be read are refused, and what can be read of a list is kept" )
    try
    {
        COMCORE::CRpcContractPtr contract = Contract();
        if ( contract.IsNULL() )
        {
            ERRORHERE;
            return;
        }

        // an announcement without a machine id
        CFleetNodeInfo node = MakeFleetNode( "", "node-1" );
        COMCORE::CRpcMessage message = contract->NewMessage( "AnnounceRequest" );
        CFleetContract::WriteAnnounceRequest( node, "x", message );
        CFleetNodeInfo readNode;
        CORE::CString agentVersion;
        ASSERT_FALSE( CFleetContract::ReadAnnounceRequest( message, readNode, agentVersion ) );

        // a target without a product; a target with an unknown force push policy is read as refusing
        node = MakeFleetNode( "m1", "node-1" );
        message = contract->NewMessage( "AnnounceRequest" );
        CFleetContract::WriteAnnounceRequest( node, "x", message );
        COMCORE::CRpcMessage* target = message.AddMessage( 7 );
        ASSERT_TRUE( GUCEF_NULL != target );
        if ( GUCEF_NULL != target )
            target->SetString( 2, "stable" );
        ASSERT_FALSE( CFleetContract::ReadAnnounceRequest( message, readNode, agentVersion ) );
        ASSERT_TRUE( 1 == readNode.targets.size() );
        message = contract->NewMessage( "FleetTarget" );
        message.SetString( 1, "p" );
        message.SetString( 5, "sometimes" );
        CFleetNodeTarget readTarget;
        ASSERT_TRUE( CFleetContract::ReadTarget( message, readTarget ) && FLEETFORCEPUSH_REFUSE == readTarget.forcePush );

        // a report of a state that is not known, or without an order id
        message = contract->NewMessage( "ReportStatusRequest" );
        message.SetString( 1, "m1" );
        message.SetString( 2, "order-1" );
        message.SetString( 3, "HAPPY" );
        CORE::CString machineId;
        CFleetNodeOrderStatus status;
        ASSERT_FALSE( CFleetContract::ReadReportStatusRequest( message, machineId, status ) );
        message.SetString( 3, "DONE" );
        message.SetString( 2, "" );
        ASSERT_FALSE( CFleetContract::ReadReportStatusRequest( message, machineId, status ) );

        // an action of a type that is not known is left out, the others are kept
        TFleetCommandVector actions;
        actions.push_back( MakeCommand( FLEETCOMMAND_PREPARE ) );
        message = contract->NewMessage( "GetPendingOrdersResponse" );
        CFleetContract::WriteGetPendingOrdersResponse( actions, message );
        COMCORE::CRpcMessage* odd = message.AddMessage( 1 );
        ASSERT_TRUE( GUCEF_NULL != odd );
        if ( GUCEF_NULL != odd )
        {
            odd->SetString( 1, "REBOOT" );
            odd->SetString( 2, "order-3" );
        }
        TFleetCommandVector readActions;
        ASSERT_FALSE( CFleetContract::ReadGetPendingOrdersResponse( message, "m1", readActions ) );
        ASSERT_TRUE( 1 == readActions.size() && readActions[ 0 ] == actions[ 0 ] );

        // a command without an order id, an answer with an unknown result
        message = contract->NewMessage( "OrderRequest" );
        CFleetCommand command;
        ASSERT_FALSE( CFleetContract::ReadOrderRequest( message, FLEETCOMMAND_PREPARE, CORE::CString::Empty, command ) );
        message = contract->NewMessage( "DecisionResponse" );
        message.SetString( 1, "PERHAPS" );
        TFleetNodeDecision decision = FLEETDECISION_ACCEPTED;
        CORE::CString reason;
        ASSERT_FALSE( CFleetContract::ReadDecisionResponse( message, decision, reason ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformAccessPolicyTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FleetDefaultAccessPolicy: A verified drn:<machineId> principal is that machine; roles and revocation decide approval" )
    try
    {
        CFleetDefaultAccessPolicy policy;
        CORE::CString machineId;

        COMCORE::CRpcPrincipal principal( "drn", "drn:m1", true );
        ASSERT_TRUE( policy.GetVerifiedMachineId( principal, machineId ) && machineId == "m1" );
        ASSERT_TRUE( policy.IsApprovedMachine( principal, "m1" ) );

        // not authenticated, another form, no id
        ASSERT_FALSE( policy.GetVerifiedMachineId( COMCORE::CRpcPrincipal( "drn", "drn:m1", false ), machineId ) );
        ASSERT_FALSE( policy.GetVerifiedMachineId( COMCORE::CRpcPrincipal( "loopback", "local:in-process", true ), machineId ) );
        ASSERT_FALSE( policy.GetVerifiedMachineId( COMCORE::CRpcPrincipal( "drn", "drn:", true ), machineId ) );
        ASSERT_FALSE( policy.GetVerifiedMachineId( COMCORE::CRpcPrincipal( "tcp", "tcp:10.0.0.1", true ), machineId ) );

        // a required role: a token the hub issued, not one the machine made itself
        policy.SetRequiredRole( "approved" );
        ASSERT_FALSE( policy.IsApprovedMachine( principal, "m1" ) );
        principal.roles.insert( "approved" );
        ASSERT_TRUE( policy.IsApprovedMachine( principal, "m1" ) );

        // revocation is final until restored
        policy.Revoke( "m1" );
        ASSERT_FALSE( policy.IsApprovedMachine( principal, "m1" ) );
        ASSERT_TRUE( policy.GetVerifiedMachineId( principal, machineId ) );
        policy.Restore( "m1" );
        ASSERT_TRUE( policy.IsApprovedMachine( principal, "m1" ) );

        // another subject form
        policy.SetSubjectPrefix( "lab:" );
        ASSERT_FALSE( policy.GetVerifiedMachineId( principal, machineId ) );
        ASSERT_TRUE( policy.GetVerifiedMachineId( COMCORE::CRpcPrincipal( "x", "lab:m7", true ), machineId ) && machineId == "m7" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformFleetContractTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Fleet contract TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "FleetContract" );

    PerformBuildTests();
    PerformEnumerationTests();
    PerformMessageTests();
    PerformAccessPolicyTests();
}

/*-------------------------------------------------------------------------*/
