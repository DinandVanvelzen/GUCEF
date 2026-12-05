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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestFleetHelpers.h"
#include "TestFleetCoordinator.h"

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

static TFleetCommandVector
Drain( CFleetCoordinator& coordinator )
{GUCEF_TRACE;

    TFleetCommandVector commands;
    coordinator.TakeCommands( commands );
    return commands;
}

/*-------------------------------------------------------------------------*/

static UInt32
CountType( const TFleetCommandVector& commands, TFleetCommandType type )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<commands.size(); ++i )
        if ( commands[ i ].type == type )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

static bool
Report( CFleetCoordinator& coordinator, const CORE::CString& machineId, const CORE::CString& orderId, TFleetNodeState state, UInt64 nowMs )
{GUCEF_TRACE;

    return coordinator.OnNodeStatus( machineId, orderId, state, "", nowMs );
}

/*-------------------------------------------------------------------------*/

/** The wave sizes of the order as "a,b,c" */
static CORE::CString
WaveSizes( const CFleetCoordinator& coordinator, const CORE::CString& orderId )
{GUCEF_TRACE;

    CFleetOrderState state;
    if ( !coordinator.GetOrderState( orderId, state ) )
        return CORE::CString::Empty;
    GUCEF::vector< UInt32 > sizes( state.waveCount, 0 );
    for ( size_t i=0; i<state.nodes.size(); ++i )
        if ( state.nodes[ i ].wave < sizes.size() )
            ++sizes[ state.nodes[ i ].wave ];
    CORE::CString text;
    for ( size_t i=0; i<sizes.size(); ++i )
    {
        if ( i > 0 )
            text += ',';
        text += CORE::UInt32ToString( sizes[ i ] );
    }
    return text;
}

/*-------------------------------------------------------------------------*/

/** The final per-node states of an order as one text, for comparing runs */
static CORE::CString
OutcomeText( const CFleetCoordinator& coordinator, const CORE::CString& orderId )
{GUCEF_TRACE;

    CFleetOrderState state;
    if ( !coordinator.GetOrderState( orderId, state ) )
        return CORE::CString::Empty;
    CORE::CString text = FleetOrderStatusToString( state.status );
    for ( size_t i=0; i<state.nodes.size(); ++i )
    {
        text += ' ';
        text += state.nodes[ i ].machineId;
        text += '=';
        text += FleetNodeStateToString( state.nodes[ i ].state );
        text += '@';
        text += CORE::UInt32ToString( state.nodes[ i ].wave );
    }
    return text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PerformAddOrderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: AddOrder accepts a valid order and refuses invalid, duplicate, still open and expired ones" )
    try
    {
        CFleetCoordinator coordinator;
        AnnounceFleetNodes( coordinator, 2, 1000 );
        CORE::CString reason;

        CFleetOrder invalid = MakeFleetOrder( "o-invalid" );
        invalid.sequence = 0;
        ASSERT_TRUE( FLEETADDORDER_REFUSED_INVALID == coordinator.AddOrder( invalid, 1000, &reason ) );
        ASSERT_FALSE( reason.IsNULLOrEmpty() );

        CFleetOrder emptySelector = MakeFleetOrder( "o-empty" );
        emptySelector.selector = CFleetTargetSelector();
        ASSERT_TRUE( FLEETADDORDER_REFUSED_INVALID == coordinator.AddOrder( emptySelector, 1000, &reason ) );

        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( MakeFleetOrder( "o1", 2 ), 1000, &reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == coordinator.GetOrderCount() );

        // the same id again, also for another release
        ASSERT_TRUE( FLEETADDORDER_REFUSED_DUPLICATE_ID == coordinator.AddOrder( MakeFleetOrder( "o1", 3 ), 1000, &reason ) );
        ASSERT_FALSE( reason.IsNULLOrEmpty() );

        // another order for the same release while the first is open, also when it is halted by the operator
        ASSERT_TRUE( FLEETADDORDER_REFUSED_ACTIVE_DUPLICATE == coordinator.AddOrder( MakeFleetOrder( "o2", 2 ), 1000, &reason ) );
        ASSERT_TRUE( FLEETCONTROL_DONE == coordinator.HaltOrder( "o1", 1000 ) );
        ASSERT_TRUE( FLEETADDORDER_REFUSED_ACTIVE_DUPLICATE == coordinator.AddOrder( MakeFleetOrder( "o2", 2 ), 1000, &reason ) );

        // another sequence, product or channel is no duplicate
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( MakeFleetOrder( "o3", 3 ), 1000, &reason ) );
        CFleetOrder otherChannel = MakeFleetOrder( "o4", 2 );
        otherChannel.channel = "beta";
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( otherChannel, 1000, &reason ) );

        // once the first is no longer open the release can be ordered again
        ASSERT_TRUE( FLEETCONTROL_DONE == coordinator.CancelOrder( "o1", 1000 ) );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( MakeFleetOrder( "o2", 2 ), 1000, &reason ) );

        // a deadline that passed already
        CFleetOrder late = MakeFleetOrder( "o-late", 9, 1000 );
        late.deadlineUtcMs = 2000;
        ASSERT_TRUE( FLEETADDORDER_REFUSED_EXPIRED == coordinator.AddOrder( late, 2000, &reason ) );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( late, 1999, GUCEF_NULL ) );

        CORE::CString::StringVector ids;
        coordinator.GetOrderIds( ids );
        ASSERT_TRUE( 5 == ids.size() && "o1" == ids[ 0 ] && "o3" == ids[ 1 ] && "o4" == ids[ 2 ] && "o2" == ids[ 3 ] && "o-late" == ids[ 4 ] );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: Only approved nodes with a matching target are addressed, refusing and current ones get nothing" )
    try
    {
        CFleetCoordinator coordinator;
        coordinator.OnNodeAnnounced( MakeFleetNode( "m-ok", "lab-ok" ), 1000 );
        coordinator.OnNodeAnnounced( MakeFleetNode( "m-offline", "lab-offline", 1, FLEETFORCEPUSH_ACCEPT, false ), 1000 );
        coordinator.OnNodeAnnounced( MakeFleetNode( "m-refuse", "lab-refuse", 1, FLEETFORCEPUSH_REFUSE ), 1000 );
        coordinator.OnNodeAnnounced( MakeFleetNode( "m-equal", "lab-equal", 2 ), 1000 );
        coordinator.OnNodeAnnounced( MakeFleetNode( "m-higher", "lab-higher", 7 ), 1000 );
        CFleetNodeInfo unapproved = MakeFleetNode( "m-unapproved", "lab-unapproved" );
        unapproved.approved = false;
        coordinator.OnNodeAnnounced( unapproved, 1000 );
        CFleetNodeInfo otherChannel = MakeFleetNode( "m-beta", "lab-beta" );
        otherChannel.targets[ 0 ].channel = "beta";
        coordinator.OnNodeAnnounced( otherChannel, 1000 );
        CFleetNodeInfo otherProduct = MakeFleetNode( "m-other", "lab-other" );
        otherProduct.targets[ 0 ].product = "gucef-mcp";
        coordinator.OnNodeAnnounced( otherProduct, 1000 );
        coordinator.OnNodeAnnounced( MakeFleetNode( "m-name", "db-1" ), 1000 );

        CFleetOrder order = MakeFleetOrder( "o", 2 );
        order.selector.namePatterns.clear();
        order.selector.namePatterns.push_back( "lab-*" );

        CFleetOrderState preview;
        ASSERT_TRUE( coordinator.PreviewOrder( order, 1000, preview ) );
        ASSERT_TRUE( 5 == preview.nodes.size() );
        ASSERT_TRUE( 0 == coordinator.GetOrderCount() );
        ASSERT_TRUE( 0 == coordinator.GetQueuedCommandCount() );

        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( order, 1000 ) );
        TFleetCommandVector commands = Drain( coordinator );
        ASSERT_TRUE( 1 == commands.size() );
        ASSERT_TRUE( HasFleetCommand( commands, FLEETCOMMAND_PREPARE, "m-ok" ) );
        ASSERT_TRUE( 1 == commands.size() && commands[ 0 ].orderId == "o" && commands[ 0 ].product == FLEETTEST_PRODUCT &&
                     commands[ 0 ].channel == FLEETTEST_CHANNEL && 2 == commands[ 0 ].sequence && commands[ 0 ].manifestSha256 == FLEETTEST_DIGEST );

        CFleetOrderState state;
        ASSERT_TRUE( coordinator.GetOrderState( "o", state ) );
        ASSERT_TRUE( 5 == state.nodes.size() );
        ASSERT_TRUE( FLEETNODESTATE_PREPARING == GetFleetNodeState( coordinator, "o", "m-ok" ) );
        ASSERT_TRUE( FLEETNODESTATE_PENDING == GetFleetNodeState( coordinator, "o", "m-offline" ) );
        ASSERT_TRUE( FLEETNODESTATE_UNREACHABLE == GetFleetNodeDisplayState( coordinator, "o", "m-offline" ) );
        ASSERT_TRUE( FLEETNODESTATE_REFUSED == GetFleetNodeState( coordinator, "o", "m-refuse" ) );
        ASSERT_TRUE( FLEETNODESTATE_SKIPPED == GetFleetNodeState( coordinator, "o", "m-equal" ) );
        ASSERT_TRUE( FLEETNODESTATE_SKIPPED == GetFleetNodeState( coordinator, "o", "m-higher" ) );
        ASSERT_TRUE( FLEETNODESTATE_COUNT == GetFleetNodeState( coordinator, "o", "m-unapproved" ) );
        ASSERT_TRUE( FLEETNODESTATE_COUNT == GetFleetNodeState( coordinator, "o", "m-beta" ) );
        ASSERT_TRUE( FLEETNODESTATE_COUNT == GetFleetNodeState( coordinator, "o", "m-other" ) );
        ASSERT_TRUE( FLEETNODESTATE_COUNT == GetFleetNodeState( coordinator, "o", "m-name" ) );
        ASSERT_TRUE( 1 == state.GetStateCount( FLEETNODESTATE_UNREACHABLE ) && 0 == state.GetStateCount( FLEETNODESTATE_PENDING ) );
        ASSERT_TRUE( 2 == state.GetStateCount( FLEETNODESTATE_SKIPPED ) && 1 == state.GetStateCount( FLEETNODESTATE_REFUSED ) );

        // the refusing and current nodes are never told anything, also not when they reconnect or ask
        TFleetCommandVector pending;
        ASSERT_TRUE( 0 == coordinator.GetPendingActions( "m-refuse", 1100, pending ) );
        ASSERT_TRUE( 0 == coordinator.GetPendingActions( "m-higher", 1100, pending ) );
        coordinator.OnNodeAnnounced( MakeFleetNode( "m-refuse", "lab-refuse", 1, FLEETFORCEPUSH_REFUSE ), 1100 );
        ASSERT_TRUE( Drain( coordinator ).empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: A repair or verify addresses the nodes that have the release it names and carry the kind out; an older node is refused and told nothing" )
    try
    {
        CFleetCoordinator coordinator;
        const UInt32 all = GetAllFleetOrderKindsMask();
        CFleetNodeInfo current = MakeFleetNode( "m-current", "lab-current", 5 );
        current.orderKindMask = all;
        CFleetNodeInfo other = MakeFleetNode( "m-other", "lab-other", 4 );              // another release than the one the order names
        other.orderKindMask = all;
        CFleetNodeInfo empty = MakeFleetNode( "m-empty", "lab-empty", 0 );              // nothing installed
        empty.orderKindMask = all;
        CFleetNodeInfo old = MakeFleetNode( "m-old", "lab-old", 5 );                    // announced no kinds: contract 1.0
        CFleetNodeInfo verifyOnly = MakeFleetNode( "m-verify", "lab-verify", 5 );
        verifyOnly.orderKindMask = FleetOrderKindBit( FLEETORDERKIND_VERIFY );
        CFleetNodeInfo refusing = MakeFleetNode( "m-refuse", "lab-refuse", 5, FLEETFORCEPUSH_REFUSE );
        refusing.orderKindMask = all;
        coordinator.OnNodeAnnounced( current, 1000 );
        coordinator.OnNodeAnnounced( other, 1000 );
        coordinator.OnNodeAnnounced( empty, 1000 );
        coordinator.OnNodeAnnounced( old, 1000 );
        coordinator.OnNodeAnnounced( verifyOnly, 1000 );
        coordinator.OnNodeAnnounced( refusing, 1000 );

        CFleetOrder repair = MakeFleetOrder( "repair-5", 5 );
        repair.kind = FLEETORDERKIND_REPAIR;
        CFleetOrderState preview;
        ASSERT_TRUE( coordinator.PreviewOrder( repair, 1000, preview ) && 6 == preview.nodes.size() );
        ASSERT_TRUE( FLEETORDERKIND_REPAIR == preview.order.kind );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( repair, 1000 ) );

        // a node that has the release and carries the kind out is prepared; the others are what they are, with the reason
        TFleetCommandVector commands = Drain( coordinator );
        ASSERT_TRUE( 1 == commands.size() && HasFleetCommand( commands, FLEETCOMMAND_PREPARE, "m-current" ) );
        ASSERT_TRUE( FLEETORDERKIND_REPAIR == commands[ 0 ].kind && 5 == commands[ 0 ].sequence );
        ASSERT_TRUE( FLEETNODESTATE_PREPARING == GetFleetNodeState( coordinator, "repair-5", "m-current" ) );
        ASSERT_TRUE( FLEETNODESTATE_SKIPPED == GetFleetNodeState( coordinator, "repair-5", "m-other" ) );
        ASSERT_TRUE( FLEETNODESTATE_SKIPPED == GetFleetNodeState( coordinator, "repair-5", "m-empty" ) );
        ASSERT_TRUE( FLEETNODESTATE_REFUSED == GetFleetNodeState( coordinator, "repair-5", "m-old" ) );
        ASSERT_TRUE( FLEETNODESTATE_REFUSED == GetFleetNodeState( coordinator, "repair-5", "m-verify" ) );
        ASSERT_TRUE( FLEETNODESTATE_REFUSED == GetFleetNodeState( coordinator, "repair-5", "m-refuse" ) );
        CFleetOrderState state;
        ASSERT_TRUE( coordinator.GetOrderState( "repair-5", state ) );
        ASSERT_TRUE( state.FindNode( "m-old" )->detail.HasSubstr( "does not know the order kind repair" ) >= 0 );
        ASSERT_TRUE( state.FindNode( "m-verify" )->detail.HasSubstr( "does not know the order kind repair" ) >= 0 );

        // the refused node is told nothing: not when it asks, not when it announces again
        TFleetCommandVector pending;
        ASSERT_TRUE( 0 == coordinator.GetPendingActions( "m-old", 1100, pending ) );
        coordinator.OnNodeAnnounced( old, 1100 );
        ASSERT_TRUE( Drain( coordinator ).empty() );

        // nothing to stage: the node reports PREPARED, is told to apply (the repair) in the same kind, and ends the order
        ASSERT_TRUE( Report( coordinator, "m-current", "repair-5", FLEETNODESTATE_PREPARED, 1200 ) );
        commands = Drain( coordinator );
        ASSERT_TRUE( 1 == commands.size() && HasFleetCommand( commands, FLEETCOMMAND_APPLY, "m-current" ) && FLEETORDERKIND_REPAIR == commands[ 0 ].kind );
        ASSERT_TRUE( Report( coordinator, "m-current", "repair-5", FLEETNODESTATE_APPLYING, 1300 ) );
        ASSERT_TRUE( Report( coordinator, "m-current", "repair-5", FLEETNODESTATE_DONE, 1400 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_COMPLETED == GetFleetOrderStatus( coordinator, "repair-5" ) );
        ASSERT_TRUE( 0 == coordinator.GetIgnoredReportCount() );

        // the sequence of the node does not finish a repair: only its report does; and a node whose release changed leaves the order
        CFleetCoordinator second;
        second.OnNodeAnnounced( current, 1000 );
        CFleetOrder verify = MakeFleetOrder( "verify-any", 0 );
        verify.kind = FLEETORDERKIND_VERIFY;
        verify.manifestSha256.Clear();
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == second.AddOrder( verify, 1000 ) );
        ASSERT_TRUE( HasFleetCommand( Drain( second ), FLEETCOMMAND_PREPARE, "m-current" ) );
        CFleetNodeInfo grown = current;
        grown.targets[ 0 ].installedSequence = 6;          // an update came in meanwhile: a verify of any release goes on with it
        second.OnNodeAnnounced( grown, 1100 );
        ASSERT_TRUE( FLEETNODESTATE_DONE != GetFleetNodeState( second, "verify-any", "m-current" ) && FLEETNODESTATE_SKIPPED != GetFleetNodeState( second, "verify-any", "m-current" ) );
        ASSERT_TRUE( FLEETORDERSTATUS_ACTIVE == GetFleetOrderStatus( second, "verify-any" ) );

        CFleetCoordinator third;
        third.OnNodeAnnounced( current, 1000 );
        CFleetOrder named = MakeFleetOrder( "verify-5", 5 );
        named.kind = FLEETORDERKIND_VERIFY;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == third.AddOrder( named, 1000 ) );
        Drain( third );
        CFleetNodeInfo moved = current;
        moved.targets[ 0 ].installedSequence = 6;
        third.OnNodeAnnounced( moved, 1100 );
        ASSERT_TRUE( FLEETNODESTATE_SKIPPED == GetFleetNodeState( third, "verify-5", "m-current" ) && FLEETORDERSTATUS_COMPLETED == GetFleetOrderStatus( third, "verify-5" ) );

        // an update, a verify and a repair of one release are three orders, each its own; two orders of one kind are not
        CFleetCoordinator many;
        many.OnNodeAnnounced( current, 1000 );
        CFleetOrder update = MakeFleetOrder( "update-6", 6 );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == many.AddOrder( update, 1000 ) );
        CFleetOrder verify5 = MakeFleetOrder( "verify-a", 5 );
        verify5.kind = FLEETORDERKIND_VERIFY;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == many.AddOrder( verify5, 1000 ) );
        CFleetOrder repair5 = verify5;
        repair5.orderId = "repair-a";
        repair5.kind = FLEETORDERKIND_REPAIR;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == many.AddOrder( repair5, 1000 ) );
        CFleetOrder again = verify5;
        again.orderId = "verify-b";
        ASSERT_TRUE( FLEETADDORDER_REFUSED_ACTIVE_DUPLICATE == many.AddOrder( again, 1000 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: A repair runs in waves with a canary and halts at its failure threshold as an update does; the orders and the kinds of the nodes survive a restart" )
    try
    {
        CFleetCoordinator coordinator;
        CFleetSim sim( coordinator );
        for ( UInt32 i=0; i<6; ++i )
        {
            CFleetNodeInfo node = MakeFleetNode( FleetMachineId( i ), FleetNodeName( i ), 3 );
            node.orderKindMask = GetAllFleetOrderKindsMask();
            coordinator.OnNodeAnnounced( node, 1000 );
        }
        CFleetOrder order = MakeFleetOrder( "repair-waves", 3 );
        order.kind = FLEETORDERKIND_REPAIR;
        order.strategy = FLEETORDERSTRATEGY_WAVES;
        order.canaryNames.push_back( FleetNodeName( 5 ) );
        order.waveSizeCount = 2;
        order.pauseBetweenWavesMs = 100;
        sim.outcomes[ FleetMachineId( 3 ) ] = FLEETSIM_FAIL_APPLY;
        order.abortFailureCount = 1;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( order, 1000 ) );
        sim.RunUntilSettled( "repair-waves" );

        // the canary repaired first; the wave with the node that failed halted the order; the nodes of the wave after it stayed untouched
        ASSERT_TRUE( FLEETNODESTATE_DONE == GetFleetNodeState( coordinator, "repair-waves", FleetMachineId( 5 ) ) );
        ASSERT_TRUE( FLEETNODESTATE_FAILED == GetFleetNodeState( coordinator, "repair-waves", FleetMachineId( 3 ) ) );
        ASSERT_TRUE( FLEETORDERSTATUS_HALTED_BY_THRESHOLD == GetFleetOrderStatus( coordinator, "repair-waves" ) );
        ASSERT_TRUE( 1 == sim.CountCommands( FLEETCOMMAND_APPLY, FleetMachineId( 5 ) ) );
        for ( size_t i=0; i<sim.commands.size(); ++i )
            ASSERT_TRUE( FLEETORDERKIND_REPAIR == sim.commands[ i ].kind );
        UInt32 applied = 0;
        for ( UInt32 i=0; i<6; ++i )
            applied += sim.CountCommands( FLEETCOMMAND_APPLY, FleetMachineId( i ) ) > 0 ? 1 : 0;
        ASSERT_TRUE( applied < 6 );

        // a restart from what was stored: the kind of the order and of the nodes is there, and it is the same order
        CORE::CDataNode document( "fleet", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( coordinator.Serialize( document, CORE::CDataNodeSerializableSettings() ) );
        CFleetCoordinator restored;
        ASSERT_TRUE( restored.Deserialize( document, CORE::CDataNodeSerializableSettings() ) );
        CFleetOrderState state;
        ASSERT_TRUE( restored.GetOrderState( "repair-waves", state ) && FLEETORDERKIND_REPAIR == state.order.kind );
        CFleetNodeInfo restoredNode;
        ASSERT_TRUE( restored.GetNodeInfo( FleetMachineId( 0 ), restoredNode ) && restoredNode.SupportsOrderKind( FLEETORDERKIND_REPAIR ) );
        ASSERT_TRUE( OutcomeText( restored, "repair-waves" ) == OutcomeText( coordinator, "repair-waves" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: An order that addresses no node waits for one, and completes when every node was skipped" )
    try
    {
        CFleetCoordinator coordinator;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( MakeFleetOrder( "o-empty", 2 ), 1000 ) );
        coordinator.Tick( 5000 );
        ASSERT_TRUE( FLEETORDERSTATUS_ACTIVE == GetFleetOrderStatus( coordinator, "o-empty" ) );
        coordinator.OnNodeAnnounced( MakeFleetNode( "m1", "n1" ), 6000 );
        ASSERT_TRUE( HasFleetCommand( Drain( coordinator ), FLEETCOMMAND_PREPARE, "m1" ) );

        CFleetCoordinator current;
        current.OnNodeAnnounced( MakeFleetNode( "m1", "n1", 5 ), 1000 );
        current.OnNodeAnnounced( MakeFleetNode( "m2", "n2", 1, FLEETFORCEPUSH_REFUSE ), 1000 );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == current.AddOrder( MakeFleetOrder( "o-done", 2 ), 1000 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_COMPLETED == GetFleetOrderStatus( current, "o-done" ) );
        ASSERT_TRUE( Drain( current ).empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformBasicFlowTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: All at once tells each node to apply as soon as it is prepared and completes when all are done" )
    try
    {
        CFleetCoordinator coordinator;
        AnnounceFleetNodes( coordinator, 3, 1000 );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( MakeFleetOrder( "o" ), 1000 ) );
        TFleetCommandVector commands = Drain( coordinator );
        ASSERT_TRUE( 3 == commands.size() && 3 == CountType( commands, FLEETCOMMAND_PREPARE ) );
        ASSERT_TRUE( commands.size() == 3 && commands[ 0 ].machineId == FleetMachineId( 0 ) && commands[ 2 ].machineId == FleetMachineId( 2 ) );

        ASSERT_TRUE( Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_PREPARING, 1100 ) );
        ASSERT_TRUE( Drain( coordinator ).empty() );
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_PREPARED, 1200 ) );
        commands = Drain( coordinator );
        ASSERT_TRUE( 1 == commands.size() && HasFleetCommand( commands, FLEETCOMMAND_APPLY, FleetMachineId( 1 ) ) );

        // a node may skip reporting PREPARING
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 0 ), "o", FLEETNODESTATE_PREPARED, 1300 ) );
        ASSERT_TRUE( HasFleetCommand( Drain( coordinator ), FLEETCOMMAND_APPLY, FleetMachineId( 0 ) ) );

        ASSERT_TRUE( Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_APPLYING, 1400 ) );
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_VERIFYING, 1500 ) );
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_DONE, 1600 ) );
        // and APPLYING and VERIFYING
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 0 ), "o", FLEETNODESTATE_DONE, 1700 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_ACTIVE == GetFleetOrderStatus( coordinator, "o" ) );

        ASSERT_TRUE( Report( coordinator, FleetMachineId( 2 ), "o", FLEETNODESTATE_PREPARED, 1800 ) );
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 2 ), "o", FLEETNODESTATE_APPLYING, 1900 ) );
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 2 ), "o", FLEETNODESTATE_DONE, 2000 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_COMPLETED == GetFleetOrderStatus( coordinator, "o" ) );

        CFleetOrderState state;
        ASSERT_TRUE( coordinator.GetOrderState( "o", state ) );
        ASSERT_TRUE( 3 == state.GetStateCount( FLEETNODESTATE_DONE ) && 2000 == state.statusChangedMs );
        ASSERT_TRUE( 0 == coordinator.GetIgnoredReportCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: A prepare-only order never applies and completes when every node is prepared or terminal" )
    try
    {
        CFleetCoordinator coordinator;
        AnnounceFleetNodes( coordinator, 3, 1000 );
        CFleetOrder order = MakeFleetOrder( "o" );
        order.mode = FLEETORDERMODE_PREPARE_ONLY;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( order, 1000 ) );
        Drain( coordinator );

        ASSERT_TRUE( Report( coordinator, FleetMachineId( 0 ), "o", FLEETNODESTATE_PREPARED, 1100 ) );
        ASSERT_TRUE( Drain( coordinator ).empty() );
        ASSERT_FALSE( Report( coordinator, FleetMachineId( 0 ), "o", FLEETNODESTATE_APPLYING, 1150 ) );
        ASSERT_TRUE( 1 == coordinator.GetImpossibleTransitionCount() );
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_FAILED, 1200 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_ACTIVE == GetFleetOrderStatus( coordinator, "o" ) );
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 2 ), "o", FLEETNODESTATE_PREPARED, 1300 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_COMPLETED == GetFleetOrderStatus( coordinator, "o" ) );
        ASSERT_TRUE( Drain( coordinator ).empty() );

        TFleetCommandVector pending;
        ASSERT_TRUE( 0 == coordinator.GetPendingActions( FleetMachineId( 0 ), 1400, pending ) );
        ASSERT_TRUE( FLEETNODESTATE_PREPARED == GetFleetNodeState( coordinator, "o", FleetMachineId( 0 ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** One run of the strategy table */
struct SStrategyCase
{
    const char* name;
    UInt32 nodeCount;
    UInt32 canaryCount;             /**< the first nodes are named canary-<n> */
    TFleetOrderStrategy strategy;
    UInt32 waveSizeCount;
    UInt32 waveSizePercent;
    const char* canaryPattern;
    UInt64 pauseMs;
    UInt32 abortCount;
    UInt32 abortPercent;
    Int32 failures[ 4 ];            /**< node indexes; even positions fail the apply, odd ones roll back; -1 ends */
    const char* expectedWaves;
    TFleetOrderStatus expectedStatus;
    UInt32 expectedDone;
    UInt32 expectedFailures;
    UInt32 expectedAborted;
};

/*-------------------------------------------------------------------------*/

static void
PerformStrategyTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: The strategy table runs every case to its expected outcome, waves in order and paused" )
    try
    {
        static const SStrategyCase cases[] =
        {
            { "all at once",                10, 0, FLEETORDERSTRATEGY_ALL_AT_ONCE, 0, 0, GUCEF_NULL, 0, 0, 0,       { -1, -1, -1, -1 }, "10", FLEETORDERSTATUS_COMPLETED, 10, 0, 0 },
            { "all at once, canary ignored", 10, 2, FLEETORDERSTRATEGY_ALL_AT_ONCE, 0, 0, "canary-*", 0, 0, 0,      { -1, -1, -1, -1 }, "10", FLEETORDERSTATUS_COMPLETED, 10, 0, 0 },
            { "waves by count",             10, 0, FLEETORDERSTRATEGY_WAVES, 4, 0, GUCEF_NULL, 0, 0, 0,             { -1, -1, -1, -1 }, "4,4,2", FLEETORDERSTATUS_COMPLETED, 10, 0, 0 },
            { "waves by count, paused",     10, 0, FLEETORDERSTRATEGY_WAVES, 3, 0, GUCEF_NULL, 1000, 0, 0,          { -1, -1, -1, -1 }, "3,3,3,1", FLEETORDERSTATUS_COMPLETED, 10, 0, 0 },
            { "canary and percent",         10, 2, FLEETORDERSTRATEGY_WAVES, 0, 30, "canary-*", 0, 0, 0,            { -1, -1, -1, -1 }, "2,3,3,2", FLEETORDERSTATUS_COMPLETED, 10, 0, 0 },
            { "canary and count, paused",   10, 2, FLEETORDERSTRATEGY_WAVES, 5, 0, "CANARY-?", 500, 0, 0,           { -1, -1, -1, -1 }, "2,5,3", FLEETORDERSTATUS_COMPLETED, 10, 0, 0 },
            { "canary pattern matches none", 10, 0, FLEETORDERSTRATEGY_WAVES, 5, 0, "canary-*", 0, 0, 0,            { -1, -1, -1, -1 }, "5,5", FLEETORDERSTATUS_COMPLETED, 10, 0, 0 },
            { "every node a canary",        10, 10, FLEETORDERSTRATEGY_WAVES, 3, 0, "canary-*", 0, 0, 0,            { -1, -1, -1, -1 }, "10", FLEETORDERSTATUS_COMPLETED, 10, 0, 0 },
            { "percent rounds up to one",   10, 0, FLEETORDERSTRATEGY_WAVES, 0, 1, GUCEF_NULL, 0, 0, 0,             { -1, -1, -1, -1 }, "1,1,1,1,1,1,1,1,1,1", FLEETORDERSTATUS_COMPLETED, 10, 0, 0 },
            { "percent 100",                10, 0, FLEETORDERSTRATEGY_WAVES, 0, 100, GUCEF_NULL, 0, 0, 0,           { -1, -1, -1, -1 }, "10", FLEETORDERSTATUS_COMPLETED, 10, 0, 0 },
            { "failures below the count",   10, 0, FLEETORDERSTRATEGY_WAVES, 2, 0, GUCEF_NULL, 0, 3, 0,             { 0, 5, -1, -1 }, "2,2,2,2,2", FLEETORDERSTATUS_COMPLETED, 8, 2, 0 },
            { "failures reach the count",   10, 0, FLEETORDERSTRATEGY_WAVES, 2, 0, GUCEF_NULL, 0, 2, 0,             { 0, 3, -1, -1 }, "2,2,2,2,2", FLEETORDERSTATUS_HALTED_BY_THRESHOLD, 2, 2, 6 },
            { "failures reach the percent", 10, 0, FLEETORDERSTRATEGY_WAVES, 2, 0, GUCEF_NULL, 0, 0, 20,            { 1, 2, -1, -1 }, "2,2,2,2,2", FLEETORDERSTATUS_HALTED_BY_THRESHOLD, 2, 2, 6 },
            { "failures below the percent", 10, 0, FLEETORDERSTRATEGY_WAVES, 2, 0, GUCEF_NULL, 0, 0, 30,            { 1, 2, -1, -1 }, "2,2,2,2,2", FLEETORDERSTATUS_COMPLETED, 8, 2, 0 },
            { "canary failure halts",       10, 2, FLEETORDERSTRATEGY_WAVES, 4, 0, "canary-*", 0, 1, 0,             { 1, -1, -1, -1 }, "2,4,4", FLEETORDERSTATUS_HALTED_BY_THRESHOLD, 1, 1, 8 },
            { "all at once threshold",      10, 0, FLEETORDERSTRATEGY_ALL_AT_ONCE, 0, 0, GUCEF_NULL, 0, 2, 0,       { 0, 1, -1, -1 }, "10", FLEETORDERSTATUS_HALTED_BY_THRESHOLD, 8, 2, 0 }
        };

        for ( size_t c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
        {
            const SStrategyCase& tc = cases[ c ];
            CFleetCoordinator coordinator;
            CFleetSim sim( coordinator, 1000 );
            for ( UInt32 i=0; i<tc.nodeCount; ++i )
            {
                CORE::CString name = i < tc.canaryCount ? "canary-" + CORE::UInt32ToString( i ) : FleetNodeName( i );
                coordinator.OnNodeAnnounced( MakeFleetNode( FleetMachineId( i ), name ), sim.nowMs );
            }
            for ( UInt32 f=0; f<4 && tc.failures[ f ] >= 0; ++f )
                sim.outcomes[ FleetMachineId( (UInt32) tc.failures[ f ] ) ] = 0 == f % 2 ? FLEETSIM_FAIL_APPLY : FLEETSIM_ROLL_BACK;

            CFleetOrder order = MakeFleetOrder( "o" );
            order.strategy = tc.strategy;
            order.waveSizeCount = tc.waveSizeCount;
            order.waveSizePercent = tc.waveSizePercent;
            if ( GUCEF_NULL != tc.canaryPattern )
                order.canaryNames.push_back( tc.canaryPattern );
            order.pauseBetweenWavesMs = tc.pauseMs;
            order.abortFailureCount = tc.abortCount;
            order.abortFailurePercent = tc.abortPercent;
            bool ok = FLEETADDORDER_ACCEPTED == coordinator.AddOrder( order, sim.nowMs );
            CORE::CString waves = WaveSizes( coordinator, "o" );
            sim.RunUntilSettled( "o", 100, 1000 );

            CFleetOrderState state;
            ok = ok && coordinator.GetOrderState( "o", state );
            ok = ok && waves == tc.expectedWaves;
            ok = ok && state.status == tc.expectedStatus;
            ok = ok && state.GetStateCount( FLEETNODESTATE_DONE ) == tc.expectedDone;
            ok = ok && state.GetFailureCount() == tc.expectedFailures;
            ok = ok && state.GetStateCount( FLEETNODESTATE_ABORTED ) == tc.expectedAborted;
            ok = ok && 0 == coordinator.GetIgnoredReportCount();

            // apply commands come wave by wave; with a pause, a wave starts no sooner than the pause after the previous one
            UInt32 lastWave = 0;
            UInt64 lastWaveApplyMs = 0;
            UInt64 firstOfWaveMs = 0;
            bool ordered = true;
            for ( size_t i=0; i<sim.commands.size(); ++i )
            {
                if ( FLEETCOMMAND_APPLY != sim.commands[ i ].type )
                    continue;
                const CFleetNodeOrderState* node = state.FindNode( sim.commands[ i ].machineId );
                if ( GUCEF_NULL == node )
                {
                    ordered = false;
                    continue;
                }
                if ( node->wave < lastWave )
                    ordered = false;
                if ( node->wave > lastWave )
                {
                    firstOfWaveMs = sim.commandTimes[ i ];
                    if ( tc.pauseMs > 0 && firstOfWaveMs < lastWaveApplyMs + tc.pauseMs )
                        ordered = false;
                    lastWave = node->wave;
                }
                lastWaveApplyMs = sim.commandTimes[ i ];
            }
            ok = ok && ordered;

            // every node that is done got exactly one apply; aborted ones none
            for ( size_t i=0; i<state.nodes.size(); ++i )
            {
                UInt32 applies = sim.CountCommands( FLEETCOMMAND_APPLY, state.nodes[ i ].machineId );
                if ( FLEETNODESTATE_DONE == state.nodes[ i ].state && 1 != applies )
                    ok = false;
                if ( FLEETNODESTATE_ABORTED == state.nodes[ i ].state && 0 != applies )
                    ok = false;
            }

            if ( !ok )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Fleet strategy case \"" << tc.name << "\": waves " << waves << ", status " <<
                    FleetOrderStatusToString( state.status ) << ", done " << state.GetStateCount( FLEETNODESTATE_DONE ) << ", failures " <<
                    state.GetFailureCount() << ", aborted " << state.GetStateCount( FLEETNODESTATE_ABORTED ) << ", ordered " << ordered );
                ERRORHERE;
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: Only the current wave applies and the next starts exactly when the pause has passed" )
    try
    {
        CFleetCoordinator coordinator;
        AnnounceFleetNodes( coordinator, 4, 1000 );
        CFleetOrder order = MakeFleetOrder( "o" );
        order.strategy = FLEETORDERSTRATEGY_WAVES;
        order.waveSizeCount = 2;
        order.pauseBetweenWavesMs = 1000;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( order, 1000 ) );
        ASSERT_TRUE( 4 == CountType( Drain( coordinator ), FLEETCOMMAND_PREPARE ) );

        // wave 1 is prepared first, it is not told to apply
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 2 ), "o", FLEETNODESTATE_PREPARED, 1100 ) );
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 3 ), "o", FLEETNODESTATE_PREPARED, 1100 ) );
        ASSERT_TRUE( Drain( coordinator ).empty() );
        TFleetCommandVector pending;
        ASSERT_TRUE( 0 == coordinator.GetPendingActions( FleetMachineId( 2 ), 1100, pending ) );

        ASSERT_TRUE( Report( coordinator, FleetMachineId( 0 ), "o", FLEETNODESTATE_PREPARED, 1200 ) );
        ASSERT_TRUE( HasFleetCommand( Drain( coordinator ), FLEETCOMMAND_APPLY, FleetMachineId( 0 ) ) );
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 0 ), "o", FLEETNODESTATE_DONE, 1300 ) );
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_FAILED, 1400 ) );

        CFleetOrderState state;
        ASSERT_TRUE( coordinator.GetOrderState( "o", state ) );
        ASSERT_TRUE( 0 == state.currentWave && state.currentWaveEnded && 1400 == state.currentWaveEndedMs );
        ASSERT_TRUE( Drain( coordinator ).empty() );

        coordinator.Tick( 2399 );
        ASSERT_TRUE( Drain( coordinator ).empty() );
        coordinator.Tick( 2400 );
        TFleetCommandVector commands = Drain( coordinator );
        ASSERT_TRUE( 2 == commands.size() && 2 == CountType( commands, FLEETCOMMAND_APPLY ) );
        ASSERT_TRUE( coordinator.GetOrderState( "o", state ) && 1 == state.currentWave && !state.currentWaveEnded );
        coordinator.Tick( 2500 );
        ASSERT_TRUE( Drain( coordinator ).empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Puts nodes of an all at once order (abort count 2) in every state, ending with the order halted by the operator */
static void
SetUpEveryState( CFleetCoordinator& coordinator, UInt64 nowMs )
{GUCEF_TRACE;

    static const char* names[] = { "f1", "f2", "pending", "preparing", "reported-preparing", "staged", "told-to-apply",
                                   "applying", "verifying", "done", "refused", "skipped" };
    for ( UInt32 i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
    {
        CORE::CString id = names[ i ];
        TFleetForcePushPolicy policy = id == "refused" ? FLEETFORCEPUSH_REFUSE : FLEETFORCEPUSH_ACCEPT;
        coordinator.OnNodeAnnounced( MakeFleetNode( id, id, id == "skipped" ? 9 : 1, policy, id != "pending" ), nowMs );
    }
    CFleetOrder order = MakeFleetOrder( "o" );
    order.abortFailureCount = 2;
    coordinator.AddOrder( order, nowMs );
    Report( coordinator, "f1", "o", FLEETNODESTATE_PREPARING, nowMs );
    Report( coordinator, "f2", "o", FLEETNODESTATE_PREPARING, nowMs );
    Report( coordinator, "reported-preparing", "o", FLEETNODESTATE_PREPARING, nowMs );
    Report( coordinator, "told-to-apply", "o", FLEETNODESTATE_PREPARED, nowMs );
    Report( coordinator, "applying", "o", FLEETNODESTATE_PREPARED, nowMs );
    Report( coordinator, "applying", "o", FLEETNODESTATE_APPLYING, nowMs );
    Report( coordinator, "verifying", "o", FLEETNODESTATE_PREPARED, nowMs );
    Report( coordinator, "verifying", "o", FLEETNODESTATE_APPLYING, nowMs );
    Report( coordinator, "verifying", "o", FLEETNODESTATE_VERIFYING, nowMs );
    Report( coordinator, "done", "o", FLEETNODESTATE_PREPARED, nowMs );
    Report( coordinator, "done", "o", FLEETNODESTATE_DONE, nowMs );
    coordinator.HaltOrder( "o", nowMs );
    Report( coordinator, "staged", "o", FLEETNODESTATE_PREPARED, nowMs );
    Drain( coordinator );
}

/*-------------------------------------------------------------------------*/

/** Checks what a stop (threshold, expiry, cancel) did to the nodes of SetUpEveryState */
static bool
CheckStoppedEveryState( CFleetCoordinator& coordinator, const TFleetCommandVector& commands, UInt32 expectedAborts )
{GUCEF_TRACE;

    bool ok = true;
    ok = ok && FLEETNODESTATE_ABORTED == GetFleetNodeState( coordinator, "o", "pending" );
    ok = ok && FLEETNODESTATE_ABORTED == GetFleetNodeState( coordinator, "o", "preparing" );
    ok = ok && FLEETNODESTATE_ABORTED == GetFleetNodeState( coordinator, "o", "reported-preparing" );
    ok = ok && FLEETNODESTATE_ABORTED == GetFleetNodeState( coordinator, "o", "staged" );
    ok = ok && FLEETNODESTATE_PREPARED == GetFleetNodeState( coordinator, "o", "told-to-apply" );
    ok = ok && FLEETNODESTATE_APPLYING == GetFleetNodeState( coordinator, "o", "applying" );
    ok = ok && FLEETNODESTATE_VERIFYING == GetFleetNodeState( coordinator, "o", "verifying" );
    ok = ok && FLEETNODESTATE_DONE == GetFleetNodeState( coordinator, "o", "done" );
    ok = ok && FLEETNODESTATE_REFUSED == GetFleetNodeState( coordinator, "o", "refused" );
    ok = ok && FLEETNODESTATE_SKIPPED == GetFleetNodeState( coordinator, "o", "skipped" );

    // only connected nodes that were not told to apply are told to abort; nothing is told to prepare or apply
    ok = ok && expectedAborts == CountType( commands, FLEETCOMMAND_ABORT );
    ok = ok && HasFleetCommand( commands, FLEETCOMMAND_ABORT, "preparing" );
    ok = ok && HasFleetCommand( commands, FLEETCOMMAND_ABORT, "reported-preparing" );
    ok = ok && HasFleetCommand( commands, FLEETCOMMAND_ABORT, "staged" );
    ok = ok && 0 == CountType( commands, FLEETCOMMAND_PREPARE ) && 0 == CountType( commands, FLEETCOMMAND_APPLY );
    return ok;
}

/*-------------------------------------------------------------------------*/

static void
PerformStopTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: Reaching the threshold aborts what was not told to apply and lets applying nodes finish" )
    try
    {
        CFleetCoordinator coordinator;
        SetUpEveryState( coordinator, 1000 );
        ASSERT_TRUE( FLEETORDERSTATUS_HALTED_BY_OPERATOR == GetFleetOrderStatus( coordinator, "o" ) );
        ASSERT_TRUE( FLEETNODESTATE_PREPARED == GetFleetNodeState( coordinator, "o", "staged" ) );

        ASSERT_TRUE( Report( coordinator, "f1", "o", FLEETNODESTATE_FAILED, 2000 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_HALTED_BY_OPERATOR == GetFleetOrderStatus( coordinator, "o" ) );
        ASSERT_TRUE( Drain( coordinator ).empty() );
        ASSERT_TRUE( Report( coordinator, "f2", "o", FLEETNODESTATE_FAILED, 2100 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_HALTED_BY_THRESHOLD == GetFleetOrderStatus( coordinator, "o" ) );
        ASSERT_TRUE( CheckStoppedEveryState( coordinator, Drain( coordinator ), 3 ) );

        // the nodes that were told to apply report how it ended; the order stays halted
        ASSERT_TRUE( Report( coordinator, "applying", "o", FLEETNODESTATE_DONE, 2200 ) );
        ASSERT_TRUE( Report( coordinator, "verifying", "o", FLEETNODESTATE_ROLLED_BACK, 2200 ) );
        ASSERT_TRUE( Report( coordinator, "told-to-apply", "o", FLEETNODESTATE_APPLYING, 2200 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_HALTED_BY_THRESHOLD == GetFleetOrderStatus( coordinator, "o" ) );
        ASSERT_TRUE( Drain( coordinator ).empty() );

        // aborted nodes stay aborted, the order cannot be resumed or cancelled, and gains no nodes
        ASSERT_FALSE( Report( coordinator, "staged", "o", FLEETNODESTATE_APPLYING, 2300 ) );
        ASSERT_TRUE( FLEETCONTROL_NOT_ALLOWED == coordinator.ResumeOrder( "o", 2300 ) );
        ASSERT_TRUE( FLEETCONTROL_NOT_ALLOWED == coordinator.CancelOrder( "o", 2300 ) );
        ASSERT_TRUE( FLEETCONTROL_NOT_ALLOWED == coordinator.HaltOrder( "o", 2300 ) );
        coordinator.OnNodeAnnounced( MakeFleetNode( "late", "late" ), 2400 );
        ASSERT_TRUE( FLEETNODESTATE_COUNT == GetFleetNodeState( coordinator, "o", "late" ) );
        ASSERT_TRUE( Drain( coordinator ).empty() );

        // the unreachable node hears of the abort when it comes back
        coordinator.OnNodeAnnounced( MakeFleetNode( "pending", "pending" ), 2500 );
        TFleetCommandVector commands = Drain( coordinator );
        ASSERT_TRUE( 1 == commands.size() && HasFleetCommand( commands, FLEETCOMMAND_ABORT, "pending" ) );

        // the release can be ordered again
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( MakeFleetOrder( "o-again" ), 2600 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: An order expires at its deadline with the same treatment as a threshold halt" )
    try
    {
        // the nodes of SetUpEveryState, with a deadline on the order
        CFleetCoordinator timed;
        static const char* names[] = { "f1", "f2", "pending", "preparing", "reported-preparing", "staged", "told-to-apply",
                                       "applying", "verifying", "done", "refused", "skipped" };
        for ( UInt32 i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
        {
            CORE::CString id = names[ i ];
            TFleetForcePushPolicy policy = id == "refused" ? FLEETFORCEPUSH_REFUSE : FLEETFORCEPUSH_ACCEPT;
            timed.OnNodeAnnounced( MakeFleetNode( id, id, id == "skipped" ? 9 : 1, policy, id != "pending" ), 1000 );
        }
        CFleetOrder order = MakeFleetOrder( "o", 2, 1000 );
        order.deadlineUtcMs = 5000;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == timed.AddOrder( order, 1000 ) );
        Report( timed, "reported-preparing", "o", FLEETNODESTATE_PREPARING, 1000 );
        Report( timed, "told-to-apply", "o", FLEETNODESTATE_PREPARED, 1000 );
        Report( timed, "applying", "o", FLEETNODESTATE_PREPARED, 1000 );
        Report( timed, "applying", "o", FLEETNODESTATE_APPLYING, 1000 );
        Report( timed, "verifying", "o", FLEETNODESTATE_PREPARED, 1000 );
        Report( timed, "verifying", "o", FLEETNODESTATE_APPLYING, 1000 );
        Report( timed, "verifying", "o", FLEETNODESTATE_VERIFYING, 1000 );
        Report( timed, "done", "o", FLEETNODESTATE_PREPARED, 1000 );
        Report( timed, "done", "o", FLEETNODESTATE_DONE, 1000 );
        timed.HaltOrder( "o", 1000 );
        Report( timed, "staged", "o", FLEETNODESTATE_PREPARED, 1000 );
        Drain( timed );

        timed.Tick( 4999 );
        ASSERT_TRUE( FLEETORDERSTATUS_HALTED_BY_OPERATOR == GetFleetOrderStatus( timed, "o" ) );
        ASSERT_TRUE( Drain( timed ).empty() );
        timed.Tick( 5000 );
        ASSERT_TRUE( FLEETORDERSTATUS_EXPIRED == GetFleetOrderStatus( timed, "o" ) );
        TFleetCommandVector commands = Drain( timed );
        // f1 and f2 were preparing as well
        ASSERT_TRUE( CheckStoppedEveryState( timed, commands, 5 ) );
        ASSERT_TRUE( FLEETNODESTATE_ABORTED == GetFleetNodeState( timed, "o", "f1" ) && HasFleetCommand( commands, FLEETCOMMAND_ABORT, "f2" ) );
        ASSERT_TRUE( FLEETCONTROL_NOT_ALLOWED == timed.ResumeOrder( "o", 5100 ) );
        ASSERT_TRUE( Report( timed, "applying", "o", FLEETNODESTATE_DONE, 5200 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_EXPIRED == GetFleetOrderStatus( timed, "o" ) );

        // any event that carries the time notices the deadline, not only Tick
        CFleetCoordinator byEvent;
        AnnounceFleetNodes( byEvent, 2, 1000 );
        CFleetOrder deadline = MakeFleetOrder( "o", 2, 1000 );
        deadline.deadlineUtcMs = 3000;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == byEvent.AddOrder( deadline, 1000 ) );
        Drain( byEvent );
        ASSERT_FALSE( Report( byEvent, FleetMachineId( 0 ), "o", FLEETNODESTATE_PREPARED, 3000 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_EXPIRED == GetFleetOrderStatus( byEvent, "o" ) );
        TFleetCommandVector aborts = Drain( byEvent );
        ASSERT_TRUE( 2 == aborts.size() && 2 == CountType( aborts, FLEETCOMMAND_ABORT ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: Cancel aborts what was not told to apply, is final, and frees the release" )
    try
    {
        CFleetCoordinator coordinator;
        SetUpEveryState( coordinator, 1000 );
        ASSERT_TRUE( FLEETCONTROL_NOT_ALLOWED == coordinator.RemoveOrder( "o" ) );
        ASSERT_TRUE( FLEETCONTROL_DONE == coordinator.CancelOrder( "o", 2000 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_CANCELLED == GetFleetOrderStatus( coordinator, "o" ) );
        TFleetCommandVector commands = Drain( coordinator );
        ASSERT_TRUE( CheckStoppedEveryState( coordinator, commands, 5 ) );
        ASSERT_TRUE( FLEETCONTROL_NOT_ALLOWED == coordinator.CancelOrder( "o", 2100 ) );
        ASSERT_TRUE( FLEETCONTROL_NOT_ALLOWED == coordinator.ResumeOrder( "o", 2100 ) );
        ASSERT_TRUE( Report( coordinator, "verifying", "o", FLEETNODESTATE_DONE, 2200 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_CANCELLED == GetFleetOrderStatus( coordinator, "o" ) );

        ASSERT_TRUE( FLEETCONTROL_UNKNOWN_ORDER == coordinator.CancelOrder( "nope", 2200 ) );
        ASSERT_TRUE( FLEETCONTROL_UNKNOWN_ORDER == coordinator.RemoveOrder( "nope" ) );
        ASSERT_TRUE( FLEETCONTROL_DONE == coordinator.RemoveOrder( "o" ) );
        ASSERT_TRUE( 0 == coordinator.GetOrderCount() );
        ASSERT_FALSE( Report( coordinator, "applying", "o", FLEETNODESTATE_DONE, 2300 ) );
        ASSERT_TRUE( 1 == coordinator.GetUnknownOrderReportCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: The operator halt stops new apply commands, keeps prepared nodes staged, and resume continues" )
    try
    {
        CFleetCoordinator coordinator;
        AnnounceFleetNodes( coordinator, 3, 1000 );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( MakeFleetOrder( "o" ), 1000 ) );
        Drain( coordinator );
        ASSERT_TRUE( FLEETCONTROL_NOT_ALLOWED == coordinator.ResumeOrder( "o", 1000 ) );
        ASSERT_TRUE( FLEETCONTROL_UNKNOWN_ORDER == coordinator.HaltOrder( "nope", 1000 ) );
        ASSERT_TRUE( FLEETCONTROL_UNKNOWN_ORDER == coordinator.ResumeOrder( "nope", 1000 ) );

        ASSERT_TRUE( Report( coordinator, FleetMachineId( 0 ), "o", FLEETNODESTATE_PREPARED, 1100 ) );
        ASSERT_TRUE( HasFleetCommand( Drain( coordinator ), FLEETCOMMAND_APPLY, FleetMachineId( 0 ) ) );
        ASSERT_TRUE( FLEETCONTROL_DONE == coordinator.HaltOrder( "o", 1200 ) );
        ASSERT_TRUE( FLEETCONTROL_NOT_ALLOWED == coordinator.HaltOrder( "o", 1200 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_HALTED_BY_OPERATOR == GetFleetOrderStatus( coordinator, "o" ) );

        // a node that was told to apply goes on; one that is prepared now waits
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 0 ), "o", FLEETNODESTATE_APPLYING, 1300 ) );
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_PREPARED, 1300 ) );
        ASSERT_TRUE( Drain( coordinator ).empty() );
        TFleetCommandVector pending;
        ASSERT_TRUE( 0 == coordinator.GetPendingActions( FleetMachineId( 1 ), 1300, pending ) );
        ASSERT_TRUE( 1 == coordinator.GetPendingActions( FleetMachineId( 0 ), 1300, pending ) && FLEETCOMMAND_APPLY == pending[ 0 ].type );

        // prepare goes on during a halt: a new node joins and is told to prepare
        coordinator.OnNodeAnnounced( MakeFleetNode( "m-new", "node-new" ), 1400 );
        TFleetCommandVector commands = Drain( coordinator );
        ASSERT_TRUE( 1 == commands.size() && HasFleetCommand( commands, FLEETCOMMAND_PREPARE, "m-new" ) );

        // nothing completes while halted
        ASSERT_TRUE( Report( coordinator, FleetMachineId( 0 ), "o", FLEETNODESTATE_DONE, 1500 ) );
        ASSERT_TRUE( FLEETORDERSTATUS_HALTED_BY_OPERATOR == GetFleetOrderStatus( coordinator, "o" ) );

        ASSERT_TRUE( FLEETCONTROL_DONE == coordinator.ResumeOrder( "o", 1600 ) );
        commands = Drain( coordinator );
        ASSERT_TRUE( 1 == commands.size() && HasFleetCommand( commands, FLEETCOMMAND_APPLY, FleetMachineId( 1 ) ) );
        ASSERT_TRUE( FLEETORDERSTATUS_ACTIVE == GetFleetOrderStatus( coordinator, "o" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The reconnect cases: the state the node is put in, and what it is told when it comes back */
enum EReconnectCase
{
    RECONNECT_PENDING = 0,
    RECONNECT_PREPARING,
    RECONNECT_REPORTED_PREPARING,
    RECONNECT_PREPARED_CURRENT_WAVE,
    RECONNECT_PREPARED_LATER_WAVE,
    RECONNECT_TOLD_TO_APPLY,
    RECONNECT_APPLYING,
    RECONNECT_VERIFYING,
    RECONNECT_DONE,
    RECONNECT_FAILED,
    RECONNECT_REFUSED,
    RECONNECT_ABORTED,
    RECONNECT_HALTED_PREPARED,

    RECONNECT_CASECOUNT
};

/*-------------------------------------------------------------------------*/

/**
 *  Two nodes "a" and "x" in a waves order of one node per wave; "x" sorts second. Puts "x" in the state of the case,
 *  disconnected, and returns the state it is expected to have.
 */
static TFleetNodeState
SetUpReconnectCase( CFleetCoordinator& coordinator, EReconnectCase reconnectCase, UInt64 nowMs )
{GUCEF_TRACE;

    coordinator.OnNodeAnnounced( MakeFleetNode( "a", "a" ), nowMs );
    coordinator.OnNodeAnnounced( MakeFleetNode( "x", "x", 1, FLEETFORCEPUSH_ACCEPT, RECONNECT_PENDING != reconnectCase ), nowMs );
    CFleetOrder order = MakeFleetOrder( "o" );
    order.strategy = FLEETORDERSTRATEGY_WAVES;
    order.waveSizeCount = 1;
    coordinator.AddOrder( order, nowMs );

    // the wave of "a" ends unless "x" has to wait in the next one
    if ( RECONNECT_PREPARED_LATER_WAVE != reconnectCase )
    {
        Report( coordinator, "a", "o", FLEETNODESTATE_PREPARED, nowMs );
        Report( coordinator, "a", "o", FLEETNODESTATE_APPLYING, nowMs );
        Report( coordinator, "a", "o", FLEETNODESTATE_DONE, nowMs );
    }

    TFleetNodeState expected = FLEETNODESTATE_PENDING;
    switch ( reconnectCase )
    {
        case RECONNECT_PENDING: expected = FLEETNODESTATE_PENDING; break;
        case RECONNECT_PREPARING: expected = FLEETNODESTATE_PREPARING; break;
        case RECONNECT_REPORTED_PREPARING:
            Report( coordinator, "x", "o", FLEETNODESTATE_PREPARING, nowMs );
            expected = FLEETNODESTATE_PREPARING;
            break;
        case RECONNECT_PREPARED_CURRENT_WAVE:
            coordinator.OnNodeDisconnected( "x", nowMs );
            Report( coordinator, "x", "o", FLEETNODESTATE_PREPARED, nowMs );
            expected = FLEETNODESTATE_PREPARED;
            break;
        case RECONNECT_PREPARED_LATER_WAVE:
            Report( coordinator, "x", "o", FLEETNODESTATE_PREPARED, nowMs );
            expected = FLEETNODESTATE_PREPARED;
            break;
        case RECONNECT_TOLD_TO_APPLY:
            Report( coordinator, "x", "o", FLEETNODESTATE_PREPARED, nowMs );
            expected = FLEETNODESTATE_PREPARED;
            break;
        case RECONNECT_APPLYING:
            Report( coordinator, "x", "o", FLEETNODESTATE_PREPARED, nowMs );
            Report( coordinator, "x", "o", FLEETNODESTATE_APPLYING, nowMs );
            expected = FLEETNODESTATE_APPLYING;
            break;
        case RECONNECT_VERIFYING:
            Report( coordinator, "x", "o", FLEETNODESTATE_PREPARED, nowMs );
            Report( coordinator, "x", "o", FLEETNODESTATE_VERIFYING, nowMs );
            expected = FLEETNODESTATE_VERIFYING;
            break;
        case RECONNECT_DONE:
            // "a" and "x" both done would complete the order: keep a third node unfinished
            coordinator.OnNodeAnnounced( MakeFleetNode( "z", "z", 1, FLEETFORCEPUSH_ACCEPT, false ), nowMs );
            Report( coordinator, "x", "o", FLEETNODESTATE_PREPARED, nowMs );
            Report( coordinator, "x", "o", FLEETNODESTATE_DONE, nowMs );
            expected = FLEETNODESTATE_DONE;
            break;
        case RECONNECT_FAILED:
            Report( coordinator, "x", "o", FLEETNODESTATE_FAILED, nowMs );
            expected = FLEETNODESTATE_FAILED;
            break;
        case RECONNECT_REFUSED:
            Report( coordinator, "x", "o", FLEETNODESTATE_REFUSED, nowMs );
            expected = FLEETNODESTATE_REFUSED;
            break;
        case RECONNECT_ABORTED:
            coordinator.CancelOrder( "o", nowMs );
            expected = FLEETNODESTATE_ABORTED;
            break;
        case RECONNECT_HALTED_PREPARED:
            coordinator.HaltOrder( "o", nowMs );
            Report( coordinator, "x", "o", FLEETNODESTATE_PREPARED, nowMs );
            expected = FLEETNODESTATE_PREPARED;
            break;
        default:
            break;
    }
    coordinator.OnNodeDisconnected( "x", nowMs );
    Drain( coordinator );
    return expected;
}

/*-------------------------------------------------------------------------*/

static void
PerformReconnectTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: A node that reconnects in any state is told what matches it, the same as when it asks" )
    try
    {
        struct SCase
        {
            EReconnectCase reconnectCase;
            bool expectCommand;
            TFleetCommandType expectedType;
            TFleetNodeState stateAfter;
        };
        static const SCase cases[] =
        {
            { RECONNECT_PENDING,               true,  FLEETCOMMAND_PREPARE, FLEETNODESTATE_PREPARING },
            { RECONNECT_PREPARING,             true,  FLEETCOMMAND_PREPARE, FLEETNODESTATE_PREPARING },
            { RECONNECT_REPORTED_PREPARING,    true,  FLEETCOMMAND_PREPARE, FLEETNODESTATE_PREPARING },
            { RECONNECT_PREPARED_CURRENT_WAVE, true,  FLEETCOMMAND_APPLY,   FLEETNODESTATE_PREPARED },
            { RECONNECT_PREPARED_LATER_WAVE,   false, FLEETCOMMAND_APPLY,   FLEETNODESTATE_PREPARED },
            { RECONNECT_TOLD_TO_APPLY,         true,  FLEETCOMMAND_APPLY,   FLEETNODESTATE_PREPARED },
            { RECONNECT_APPLYING,              true,  FLEETCOMMAND_APPLY,   FLEETNODESTATE_APPLYING },
            { RECONNECT_VERIFYING,             true,  FLEETCOMMAND_APPLY,   FLEETNODESTATE_VERIFYING },
            { RECONNECT_DONE,                  false, FLEETCOMMAND_APPLY,   FLEETNODESTATE_DONE },
            { RECONNECT_FAILED,                false, FLEETCOMMAND_APPLY,   FLEETNODESTATE_FAILED },
            { RECONNECT_REFUSED,               false, FLEETCOMMAND_APPLY,   FLEETNODESTATE_REFUSED },
            { RECONNECT_ABORTED,               true,  FLEETCOMMAND_ABORT,   FLEETNODESTATE_ABORTED },
            { RECONNECT_HALTED_PREPARED,       false, FLEETCOMMAND_APPLY,   FLEETNODESTATE_PREPARED }
        };
        for ( size_t c=0; c<sizeof( cases ) / sizeof( cases[ 0 ] ); ++c )
        {
            const SCase& tc = cases[ c ];
            CFleetCoordinator coordinator;
            TFleetNodeState before = SetUpReconnectCase( coordinator, tc.reconnectCase, 1000 );
            bool ok = before == GetFleetNodeState( coordinator, "o", "x" );

            // asking first, twice, gives what the reconnect gives
            CFleetCoordinator asking( coordinator );
            TFleetCommandVector first, second;
            asking.GetPendingActions( "x", 1100, first );
            asking.GetPendingActions( "x", 1100, second );
            ok = ok && FleetCommandsToText( first ) == FleetCommandsToText( second );

            coordinator.OnNodeAnnounced( MakeFleetNode( "x", "x" ), 1100 );
            TFleetCommandVector commands = Drain( coordinator );
            if ( tc.expectCommand )
                ok = ok && 1 == commands.size() && commands[ 0 ].type == tc.expectedType && commands[ 0 ].machineId == "x";
            else
                ok = ok && commands.empty();
            ok = ok && FleetCommandsToText( first ) == FleetCommandsToText( commands );
            ok = ok && tc.stateAfter == GetFleetNodeState( coordinator, "o", "x" );

            // and again: re-announcing is idempotent
            coordinator.OnNodeAnnounced( MakeFleetNode( "x", "x" ), 1200 );
            ok = ok && FleetCommandsToText( Drain( coordinator ) ) == FleetCommandsToText( commands );
            ok = ok && 0 == coordinator.GetIgnoredReportCount();
            if ( !ok )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Fleet reconnect case " << (UInt32) c << " failed, " << (UInt32) commands.size() << " commands" );
                ERRORHERE;
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: A node that announces an installed sequence at or above the order is skipped, or done when applying" )
    try
    {
        CFleetCoordinator coordinator;
        AnnounceFleetNodes( coordinator, 4, 1000 );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( MakeFleetOrder( "o", 5 ), 1000 ) );
        Drain( coordinator );
        Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_PREPARED, 1100 );
        Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_APPLYING, 1100 );
        Report( coordinator, FleetMachineId( 2 ), "o", FLEETNODESTATE_PREPARED, 1100 );
        Drain( coordinator );

        coordinator.OnNodeAnnounced( MakeFleetNode( FleetMachineId( 0 ), FleetNodeName( 0 ), 6 ), 1200 );
        coordinator.OnNodeAnnounced( MakeFleetNode( FleetMachineId( 1 ), FleetNodeName( 1 ), 5 ), 1200 );
        coordinator.OnNodeAnnounced( MakeFleetNode( FleetMachineId( 2 ), FleetNodeName( 2 ), 5 ), 1200 );
        coordinator.OnNodeAnnounced( MakeFleetNode( FleetMachineId( 3 ), FleetNodeName( 3 ), 4 ), 1200 );
        ASSERT_TRUE( FLEETNODESTATE_SKIPPED == GetFleetNodeState( coordinator, "o", FleetMachineId( 0 ) ) );
        ASSERT_TRUE( FLEETNODESTATE_DONE == GetFleetNodeState( coordinator, "o", FleetMachineId( 1 ) ) );
        // told to apply, then announced the release: done
        ASSERT_TRUE( FLEETNODESTATE_DONE == GetFleetNodeState( coordinator, "o", FleetMachineId( 2 ) ) );
        ASSERT_TRUE( FLEETNODESTATE_PREPARING == GetFleetNodeState( coordinator, "o", FleetMachineId( 3 ) ) );
        TFleetCommandVector commands = Drain( coordinator );
        ASSERT_TRUE( 1 == commands.size() && HasFleetCommand( commands, FLEETCOMMAND_PREPARE, FleetMachineId( 3 ) ) );

        // a node that changes its target to refuse before it applies is refused
        coordinator.OnNodeAnnounced( MakeFleetNode( FleetMachineId( 3 ), FleetNodeName( 3 ), 4, FLEETFORCEPUSH_REFUSE ), 1300 );
        ASSERT_TRUE( FLEETNODESTATE_REFUSED == GetFleetNodeState( coordinator, "o", FleetMachineId( 3 ) ) );
        ASSERT_TRUE( Drain( coordinator ).empty() );
        ASSERT_TRUE( FLEETORDERSTATUS_COMPLETED == GetFleetOrderStatus( coordinator, "o" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: Nodes that announce after the order started join it, in the last wave or the canary wave" )
    try
    {
        CFleetCoordinator coordinator;
        AnnounceFleetNodes( coordinator, 4, 1000 );
        coordinator.OnNodeAnnounced( MakeFleetNode( "c1", "canary-1" ), 1000 );
        CFleetOrder order = MakeFleetOrder( "o" );
        order.strategy = FLEETORDERSTRATEGY_WAVES;
        order.waveSizeCount = 2;
        order.canaryNames.push_back( "canary-*" );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( order, 1000 ) );
        ASSERT_TRUE( "1,2,2" == WaveSizes( coordinator, "o" ) );
        Drain( coordinator );

        coordinator.OnNodeAnnounced( MakeFleetNode( "c2", "canary-2" ), 1100 );
        coordinator.OnNodeAnnounced( MakeFleetNode( "late", "aaa-late" ), 1100 );
        coordinator.OnNodeAnnounced( MakeFleetNode( "late-refuser", "late-refuser", 1, FLEETFORCEPUSH_REFUSE ), 1100 );
        TFleetCommandVector commands = Drain( coordinator );
        ASSERT_TRUE( 2 == commands.size() && HasFleetCommand( commands, FLEETCOMMAND_PREPARE, "c2" ) && HasFleetCommand( commands, FLEETCOMMAND_PREPARE, "late" ) );
        CFleetOrderState state;
        ASSERT_TRUE( coordinator.GetOrderState( "o", state ) );
        ASSERT_TRUE( GUCEF_NULL != state.FindNode( "c2" ) && 0 == state.FindNode( "c2" )->wave );
        ASSERT_TRUE( GUCEF_NULL != state.FindNode( "late" ) && 2 == state.FindNode( "late" )->wave );
        ASSERT_TRUE( FLEETNODESTATE_REFUSED == GetFleetNodeState( coordinator, "o", "late-refuser" ) );
        ASSERT_TRUE( 3 == state.waveCount );

        // run it out: everything completes, and a node that comes after that does not join
        CFleetSim sim( coordinator, 1200 );
        coordinator.OnNodeAnnounced( MakeFleetNode( "c1", "canary-1" ), 1200 );
        coordinator.OnNodeAnnounced( MakeFleetNode( "c2", "canary-2" ), 1200 );
        coordinator.OnNodeAnnounced( MakeFleetNode( "late", "aaa-late" ), 1200 );
        AnnounceFleetNodes( coordinator, 4, 1200 );
        sim.RunUntilSettled( "o" );
        ASSERT_TRUE( FLEETORDERSTATUS_COMPLETED == GetFleetOrderStatus( coordinator, "o" ) );
        coordinator.OnNodeAnnounced( MakeFleetNode( "after", "after" ), sim.nowMs );
        ASSERT_TRUE( FLEETNODESTATE_COUNT == GetFleetNodeState( coordinator, "o", "after" ) );
        ASSERT_TRUE( Drain( coordinator ).empty() );

        // a canary that joins after the canary wave goes to the last wave
        CFleetCoordinator past;
        AnnounceFleetNodes( past, 4, 1000 );
        past.OnNodeAnnounced( MakeFleetNode( "c1", "canary-1" ), 1000 );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == past.AddOrder( order, 1000 ) );
        CFleetSim pastSim( past, 1000 );
        pastSim.outcomes[ FleetMachineId( 3 ) ] = FLEETSIM_PREPARE_ONLY;
        pastSim.Pump();
        ASSERT_TRUE( past.GetOrderState( "o", state ) && 2 == state.currentWave );
        past.OnNodeAnnounced( MakeFleetNode( "c3", "canary-3" ), 1100 );
        ASSERT_TRUE( past.GetOrderState( "o", state ) && GUCEF_NULL != state.FindNode( "c3" ) && 2 == state.FindNode( "c3" )->wave );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: A node that is no longer approved is told nothing and aborted unless it was told to apply" )
    try
    {
        CFleetCoordinator coordinator;
        AnnounceFleetNodes( coordinator, 3, 1000 );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( MakeFleetOrder( "o" ), 1000 ) );
        Drain( coordinator );
        Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_PREPARED, 1100 );
        Drain( coordinator );

        CFleetNodeInfo revoked = MakeFleetNode( FleetMachineId( 0 ), FleetNodeName( 0 ) );
        revoked.approved = false;
        coordinator.OnNodeAnnounced( revoked, 1200 );
        CFleetNodeInfo revokedApplying = MakeFleetNode( FleetMachineId( 1 ), FleetNodeName( 1 ) );
        revokedApplying.approved = false;
        coordinator.OnNodeAnnounced( revokedApplying, 1200 );
        ASSERT_TRUE( Drain( coordinator ).empty() );
        ASSERT_TRUE( FLEETNODESTATE_ABORTED == GetFleetNodeState( coordinator, "o", FleetMachineId( 0 ) ) );
        ASSERT_TRUE( FLEETNODESTATE_PREPARED == GetFleetNodeState( coordinator, "o", FleetMachineId( 1 ) ) );
        TFleetCommandVector pending;
        ASSERT_TRUE( 0 == coordinator.GetPendingActions( FleetMachineId( 0 ), 1300, pending ) );
        ASSERT_TRUE( 0 == coordinator.GetPendingActions( FleetMachineId( 1 ), 1300, pending ) );

        // a revoked node does not join a new order either
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( MakeFleetOrder( "o2", 3 ), 1300 ) );
        ASSERT_TRUE( FLEETNODESTATE_COUNT == GetFleetNodeState( coordinator, "o2", FleetMachineId( 0 ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformReportTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: Reports for unknown orders and nodes, duplicates and impossible transitions are counted and ignored" )
    try
    {
        CFleetCoordinator coordinator;
        AnnounceFleetNodes( coordinator, 2, 1000 );
        coordinator.OnNodeAnnounced( MakeFleetNode( "outsider", "outsider", 1, FLEETFORCEPUSH_ACCEPT ), 1000 );
        CFleetOrder order = MakeFleetOrder( "o" );
        order.selector.namePatterns.clear();
        order.selector.namePatterns.push_back( "node-*" );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( order, 1000 ) );
        Drain( coordinator );
        const CORE::CString m0 = FleetMachineId( 0 );
        const CORE::CString m1 = FleetMachineId( 1 );

        ASSERT_FALSE( Report( coordinator, m0, "nope", FLEETNODESTATE_PREPARED, 1100 ) );
        ASSERT_TRUE( 1 == coordinator.GetUnknownOrderReportCount() );
        ASSERT_FALSE( Report( coordinator, "outsider", "o", FLEETNODESTATE_PREPARED, 1100 ) );
        ASSERT_FALSE( Report( coordinator, "never-seen", "o", FLEETNODESTATE_PREPARED, 1100 ) );
        ASSERT_TRUE( 2 == coordinator.GetUnknownNodeReportCount() );

        // states a node cannot report
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_PENDING, 1100 ) );
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_ABORTED, 1100 ) );
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_UNREACHABLE, 1100 ) );
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_COUNT, 1100 ) );
        ASSERT_FALSE( Report( coordinator, m0, "o", (TFleetNodeState) 1000, 1100 ) );
        ASSERT_TRUE( 5 == coordinator.GetImpossibleTransitionCount() );

        // the coordinator recorded PREPARING when it told the node to prepare: the first report confirms it, the next is a duplicate
        ASSERT_TRUE( Report( coordinator, m0, "o", FLEETNODESTATE_PREPARING, 1100 ) );
        ASSERT_TRUE( 0 == coordinator.GetDuplicateReportCount() );
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_PREPARING, 1100 ) );
        ASSERT_TRUE( 1 == coordinator.GetDuplicateReportCount() );

        // applying before being told to apply, rolled back without applying
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_APPLYING, 1100 ) );
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_ROLLED_BACK, 1100 ) );
        ASSERT_TRUE( 7 == coordinator.GetImpossibleTransitionCount() );
        ASSERT_TRUE( FLEETNODESTATE_PREPARING == GetFleetNodeState( coordinator, "o", m0 ) );

        ASSERT_TRUE( Report( coordinator, m0, "o", FLEETNODESTATE_PREPARED, 1200 ) );
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_PREPARED, 1200 ) );
        ASSERT_TRUE( 2 == coordinator.GetDuplicateReportCount() );
        // backwards
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_PREPARING, 1200 ) );
        ASSERT_TRUE( Report( coordinator, m0, "o", FLEETNODESTATE_APPLYING, 1300 ) );
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_PREPARED, 1300 ) );
        // refusing or skipping once applying is impossible
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_REFUSED, 1300 ) );
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_SKIPPED, 1300 ) );
        ASSERT_TRUE( 11 == coordinator.GetImpossibleTransitionCount() );
        ASSERT_TRUE( Report( coordinator, m0, "o", FLEETNODESTATE_DONE, 1400 ) );

        // terminal states never change; the same terminal state again is a duplicate
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_FAILED, 1500 ) );
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_ROLLED_BACK, 1500 ) );
        ASSERT_FALSE( Report( coordinator, m0, "o", FLEETNODESTATE_DONE, 1500 ) );
        ASSERT_TRUE( FLEETNODESTATE_DONE == GetFleetNodeState( coordinator, "o", m0 ) );
        ASSERT_TRUE( 13 == coordinator.GetImpossibleTransitionCount() );
        ASSERT_TRUE( 3 == coordinator.GetDuplicateReportCount() );
        ASSERT_TRUE( 1 + 2 + 13 == coordinator.GetIgnoredReportCount() );

        // the detail of an accepted report is kept
        ASSERT_TRUE( coordinator.OnNodeStatus( m1, "o", FLEETNODESTATE_FAILED, "disk full", 1600 ) );
        CFleetOrderState state;
        ASSERT_TRUE( coordinator.GetOrderState( "o", state ) && GUCEF_NULL != state.FindNode( m1 ) && "disk full" == state.FindNode( m1 )->detail );
        ASSERT_TRUE( 1600 == state.FindNode( m1 )->lastChangeMs );

        // an announcement without a machine id is ignored too
        coordinator.OnNodeAnnounced( CFleetNodeInfo(), 1700 );
        ASSERT_TRUE( 1 == coordinator.GetInvalidAnnouncementCount() );
        ASSERT_TRUE( 3 == coordinator.GetNodeCount() );

        // the ids of the nodes, sorted, as many as there are nodes
        CORE::CString::StringVector ids;
        coordinator.GetNodeIds( ids );
        ASSERT_TRUE( 3 == ids.size() && ids[ 0 ] < ids[ 1 ] && ids[ 1 ] < ids[ 2 ] );
        for ( size_t i=0; i<ids.size(); ++i )
        {
            CFleetNodeInfo info;
            ASSERT_TRUE( coordinator.GetNodeInfo( ids[ i ], info ) && info.machineId == ids[ i ] );
        }
        CFleetCoordinator empty;
        empty.GetNodeIds( ids );
        ASSERT_TRUE( ids.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: Asking for pending actions twice gives the same answer, in every phase" )
    try
    {
        CFleetCoordinator coordinator;
        AnnounceFleetNodes( coordinator, 2, 1000 );
        coordinator.OnNodeAnnounced( MakeFleetNode( "offline", "offline", 1, FLEETFORCEPUSH_ACCEPT, false ), 1000 );
        CFleetOrder order = MakeFleetOrder( "o" );
        order.strategy = FLEETORDERSTRATEGY_WAVES;
        order.waveSizeCount = 1;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( order, 1000 ) );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( MakeFleetOrder( "o-second", 3 ), 1000 ) );
        Drain( coordinator );

        TFleetCommandVector first, second;
        ASSERT_TRUE( 0 == coordinator.GetPendingActions( "unknown", 1100, first ) );

        // the offline node asks: prepare in both orders, oldest first, and it is recorded as told
        ASSERT_TRUE( 2 == coordinator.GetPendingActions( "offline", 1100, first ) );
        ASSERT_TRUE( 2 == coordinator.GetPendingActions( "offline", 1100, second ) );
        ASSERT_TRUE( FleetCommandsToText( first ) == FleetCommandsToText( second ) );
        ASSERT_TRUE( 2 == first.size() && first[ 0 ].orderId == "o" && first[ 1 ].orderId == "o-second" && FLEETCOMMAND_PREPARE == first[ 0 ].type );
        ASSERT_TRUE( FLEETNODESTATE_PREPARING == GetFleetNodeState( coordinator, "o", "offline" ) );
        ASSERT_TRUE( Drain( coordinator ).empty() );

        // prepared in the current wave: apply, twice
        Report( coordinator, FleetMachineId( 0 ), "o", FLEETNODESTATE_PREPARED, 1200 );
        Drain( coordinator );
        ASSERT_TRUE( 2 == coordinator.GetPendingActions( FleetMachineId( 0 ), 1200, first ) );
        ASSERT_TRUE( 2 == coordinator.GetPendingActions( FleetMachineId( 0 ), 1200, second ) );
        ASSERT_TRUE( FleetCommandsToText( first ) == FleetCommandsToText( second ) );
        ASSERT_TRUE( FLEETCOMMAND_APPLY == first[ 0 ].type && FLEETCOMMAND_PREPARE == first[ 1 ].type );

        // prepared in a later wave: nothing in that order
        Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_PREPARED, 1200 );
        ASSERT_TRUE( 1 == coordinator.GetPendingActions( FleetMachineId( 1 ), 1200, first ) && "o-second" == first[ 0 ].orderId );

        // asking does not queue commands for the transport
        ASSERT_TRUE( Drain( coordinator ).empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: Tick sends unanswered prepare and apply commands again after the retry interval" )
    try
    {
        CFleetCoordinator coordinator;
        coordinator.SetCommandRetryIntervalMs( 1000 );
        ASSERT_TRUE( 1000 == coordinator.GetCommandRetryIntervalMs() );
        ASSERT_TRUE( CFleetCoordinator::DefaultCommandRetryIntervalMs == CFleetCoordinator().GetCommandRetryIntervalMs() );
        AnnounceFleetNodes( coordinator, 2, 1000 );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( MakeFleetOrder( "o" ), 1000 ) );
        Drain( coordinator );

        coordinator.Tick( 1999 );
        ASSERT_TRUE( Drain( coordinator ).empty() );
        // node 1 answers, node 0 stays silent
        Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_PREPARING, 1500 );
        coordinator.Tick( 2000 );
        TFleetCommandVector commands = Drain( coordinator );
        ASSERT_TRUE( 1 == commands.size() && HasFleetCommand( commands, FLEETCOMMAND_PREPARE, FleetMachineId( 0 ) ) );
        coordinator.Tick( 2500 );
        ASSERT_TRUE( Drain( coordinator ).empty() );
        coordinator.Tick( 3000 );
        ASSERT_TRUE( HasFleetCommand( Drain( coordinator ), FLEETCOMMAND_PREPARE, FleetMachineId( 0 ) ) );

        // an unanswered apply goes again; a disconnected node gets nothing
        Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_PREPARED, 3000 );
        ASSERT_TRUE( HasFleetCommand( Drain( coordinator ), FLEETCOMMAND_APPLY, FleetMachineId( 1 ) ) );
        coordinator.OnNodeDisconnected( FleetMachineId( 0 ), 3100 );
        coordinator.Tick( 4000 );
        commands = Drain( coordinator );
        ASSERT_TRUE( 1 == commands.size() && HasFleetCommand( commands, FLEETCOMMAND_APPLY, FleetMachineId( 1 ) ) );

        // no retries when switched off
        coordinator.SetCommandRetryIntervalMs( 0 );
        coordinator.Tick( 100000 );
        ASSERT_TRUE( Drain( coordinator ).empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: A node that finished an order while the hub was away is DONE: reported from any state, announced at the sequence after a prepare, ALREADY_DONE after a prepare" )
    try
    {
        CFleetCoordinator coordinator;
        AnnounceFleetNodes( coordinator, 4, 1000 );
        CFleetOrder order = MakeFleetOrder( "o" );
        order.selector.namePatterns.clear();
        order.selector.namePatterns.push_back( "node-*" );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( order, 1000 ) );
        Drain( coordinator );
        const CORE::CString m0 = FleetMachineId( 0 );
        const CORE::CString m1 = FleetMachineId( 1 );
        const CORE::CString m2 = FleetMachineId( 2 );
        const CORE::CString m3 = FleetMachineId( 3 );
        ASSERT_TRUE( FLEETNODESTATE_PREPARING == GetFleetNodeState( coordinator, "o", m0 ) );

        // reported done although the hub never heard of the apply
        ASSERT_TRUE( Report( coordinator, m0, "o", FLEETNODESTATE_DONE, 1100 ) );
        ASSERT_TRUE( FLEETNODESTATE_DONE == GetFleetNodeState( coordinator, "o", m0 ) );
        ASSERT_TRUE( 0 == coordinator.GetImpossibleTransitionCount() );

        // told to prepare, then announced at the sequence of the order: done, not skipped
        CFleetNodeInfo announced = MakeFleetNode( m1, FleetNodeName( 1 ), order.sequence, FLEETFORCEPUSH_ACCEPT );
        coordinator.OnNodeAnnounced( announced, 1200 );
        ASSERT_TRUE( FLEETNODESTATE_DONE == GetFleetNodeState( coordinator, "o", m1 ) );

        // ALREADY_DONE to the prepare: done for a node the hub told to prepare
        ASSERT_TRUE( coordinator.OnNodeAlreadyAtSequence( m2, "o", "installed", 1300 ) );
        ASSERT_TRUE( FLEETNODESTATE_DONE == GetFleetNodeState( coordinator, "o", m2 ) );

        // ... and skipped for a node the hub told nothing
        coordinator.OnNodeDisconnected( m3, 1350 );
        CFleetOrder second = MakeFleetOrder( "o2", order.sequence + 1 );
        second.selector.namePatterns.clear();
        second.selector.namePatterns.push_back( "node-*" );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( second, 1400 ) );
        Drain( coordinator );
        ASSERT_TRUE( FLEETNODESTATE_PENDING == GetFleetNodeState( coordinator, "o2", m3 ) );
        ASSERT_TRUE( coordinator.OnNodeAlreadyAtSequence( m3, "o2", "installed", 1500 ) );
        ASSERT_TRUE( FLEETNODESTATE_SKIPPED == GetFleetNodeState( coordinator, "o2", m3 ) );

        // terminal states still never change
        ASSERT_FALSE( coordinator.OnNodeAlreadyAtSequence( m2, "o", "installed", 1600 ) );
        ASSERT_TRUE( FLEETNODESTATE_DONE == GetFleetNodeState( coordinator, "o", m2 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Sets up the persistence and determinism scenario: 20 nodes in waves of 4 with a canary, a pause, and failures */
static void
SetUpScenario( CFleetCoordinator& coordinator, CFleetSim& sim, bool reversed )
{GUCEF_TRACE;

    const UInt32 nodeCount = 20;
    for ( UInt32 n=0; n<nodeCount; ++n )
    {
        UInt32 i = reversed ? nodeCount - 1 - n : n;
        CORE::CString name = i < 2 ? "canary-" + CORE::UInt32ToString( i ) : FleetNodeName( i );
        coordinator.OnNodeAnnounced( MakeFleetNode( FleetMachineId( i ), name, 1, FLEETFORCEPUSH_ACCEPT, 7 != i ), sim.nowMs );
    }
    sim.outcomes[ FleetMachineId( 5 ) ] = FLEETSIM_ROLL_BACK;
    sim.outcomes[ FleetMachineId( 11 ) ] = FLEETSIM_FAIL_APPLY;
    sim.outcomes[ FleetMachineId( 14 ) ] = FLEETSIM_REFUSE_ON_PREPARE;

    CFleetOrder order = MakeFleetOrder( "o" );
    order.strategy = FLEETORDERSTRATEGY_WAVES;
    order.waveSizeCount = 4;
    order.canaryNames.push_back( "canary-*" );
    order.pauseBetweenWavesMs = 300;
    order.abortFailureCount = 5;
    coordinator.AddOrder( order, sim.nowMs );
}

/*-------------------------------------------------------------------------*/

/** One step of the scenario: answer, move time, bring the offline node 7 back after a while */
static void
StepScenario( CFleetCoordinator& coordinator, CFleetSim& sim )
{GUCEF_TRACE;

    sim.Pump();
    sim.nowMs += 100;
    if ( 1000 + 1500 == sim.nowMs )
        coordinator.OnNodeAnnounced( MakeFleetNode( FleetMachineId( 7 ), FleetNodeName( 7 ) ), sim.nowMs );
    coordinator.Tick( sim.nowMs );
}

/*-------------------------------------------------------------------------*/

static void
PerformPersistenceAndDeterminismTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: A restart from the stored state at any point ends exactly as the uninterrupted run" )
    try
    {
        // the uninterrupted run
        CFleetCoordinator reference;
        CFleetSim referenceSim( reference, 1000 );
        SetUpScenario( reference, referenceSim, false );
        UInt32 steps = 0;
        while ( IsFleetOrderStatusOpen( GetFleetOrderStatus( reference, "o" ) ) && steps < 1000 )
        {
            StepScenario( reference, referenceSim );
            ++steps;
        }
        CORE::CString expected = OutcomeText( reference, "o" );
        ASSERT_TRUE( FLEETORDERSTATUS_COMPLETED == GetFleetOrderStatus( reference, "o" ) );
        ASSERT_TRUE( steps > 10 && steps < 1000 );

        static const UInt32 snapshotSteps[] = { 0, 1, 3, 7, 12, 15, 20 };
        for ( size_t s=0; s<sizeof( snapshotSteps ) / sizeof( snapshotSteps[ 0 ] ); ++s )
        {
            CFleetCoordinator before;
            CFleetSim beforeSim( before, 1000 );
            SetUpScenario( before, beforeSim, false );
            for ( UInt32 n=0; n<snapshotSteps[ s ]; ++n )
                StepScenario( before, beforeSim );

            // the hub stops: the queue is lost, the stored state survives
            CORE::CDataNode stored( "fleet", GUCEF_DATATYPE_OBJECT );
            bool ok = before.Serialize( stored, CORE::CDataNodeSerializableSettings() );
            CORE::CDataNode copy( stored );
            CFleetCoordinator after;
            ok = ok && after.Deserialize( copy, CORE::CDataNodeSerializableSettings() );
            ok = ok && 0 == after.GetQueuedCommandCount();
            ok = ok && after.GetNodeCount() == before.GetNodeCount() && after.GetOrderCount() == before.GetOrderCount();

            CFleetOrderState beforeState, afterState;
            ok = ok && before.GetOrderState( "o", beforeState ) && after.GetOrderState( "o", afterState );
            ok = ok && beforeState.nodes.size() == afterState.nodes.size() && beforeState.currentWave == afterState.currentWave;
            for ( size_t i=0; ok && i<afterState.nodes.size(); ++i )
                ok = !afterState.nodes[ i ].connected && afterState.nodes[ i ].state == beforeState.nodes[ i ].state;

            // the nodes connect again and announce themselves (node 7 when its time comes)
            CFleetSim afterSim( after, beforeSim.nowMs );
            afterSim.outcomes = beforeSim.outcomes;
            for ( UInt32 i=0; i<20; ++i )
            {
                if ( 7 == i && afterSim.nowMs < 1000 + 1500 )
                    continue;
                CORE::CString name = i < 2 ? "canary-" + CORE::UInt32ToString( i ) : FleetNodeName( i );
                after.OnNodeAnnounced( MakeFleetNode( FleetMachineId( i ), name ), afterSim.nowMs );
            }
            steps = 0;
            while ( IsFleetOrderStatusOpen( GetFleetOrderStatus( after, "o" ) ) && steps < 1000 )
            {
                StepScenario( after, afterSim );
                ++steps;
            }
            CORE::CString outcome = OutcomeText( after, "o" );
            ok = ok && outcome == expected;
            if ( !ok )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Fleet restart after step " << snapshotSteps[ s ] << " ended as " << outcome << ", expected " << expected );
                ERRORHERE;
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: After a restart a node that asks is told what it needs, and the stored state is stable" )
    try
    {
        CFleetCoordinator coordinator;
        AnnounceFleetNodes( coordinator, 3, 1000 );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( MakeFleetOrder( "o" ), 1000 ) );
        Drain( coordinator );
        Report( coordinator, FleetMachineId( 1 ), "o", FLEETNODESTATE_PREPARED, 1100 );
        Report( coordinator, FleetMachineId( 2 ), "o", FLEETNODESTATE_PREPARED, 1100 );
        Report( coordinator, FleetMachineId( 2 ), "o", FLEETNODESTATE_APPLYING, 1100 );
        Drain( coordinator );

        CORE::CDataNode stored( "fleet", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( coordinator.Serialize( stored, CORE::CDataNodeSerializableSettings() ) );
        CFleetCoordinator restarted;
        ASSERT_TRUE( restarted.Deserialize( stored, CORE::CDataNodeSerializableSettings() ) );
        CFleetNodeInfo node;
        ASSERT_TRUE( restarted.GetNodeInfo( FleetMachineId( 0 ), node ) && !node.connected );
        ASSERT_TRUE( FLEETNODESTATE_UNREACHABLE != GetFleetNodeDisplayState( restarted, "o", FleetMachineId( 0 ) ) );

        TFleetCommandVector actions;
        ASSERT_TRUE( 1 == restarted.GetPendingActions( FleetMachineId( 0 ), 1200, actions ) && FLEETCOMMAND_PREPARE == actions[ 0 ].type );
        ASSERT_TRUE( 1 == restarted.GetPendingActions( FleetMachineId( 1 ), 1200, actions ) && FLEETCOMMAND_APPLY == actions[ 0 ].type );
        ASSERT_TRUE( 1 == restarted.GetPendingActions( FleetMachineId( 2 ), 1200, actions ) && FLEETCOMMAND_APPLY == actions[ 0 ].type );
        ASSERT_TRUE( actions[ 0 ].manifestSha256 == FLEETTEST_DIGEST && 2 == actions[ 0 ].sequence );

        // storing what was restored gives the same document, apart from the time the pull above recorded
        CFleetCoordinator again;
        ASSERT_TRUE( again.Deserialize( stored, CORE::CDataNodeSerializableSettings() ) );
        CORE::CDataNode storedAgain( "fleet", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( again.Serialize( storedAgain, CORE::CDataNodeSerializableSettings() ) );
        CFleetCoordinator third;
        ASSERT_TRUE( third.Deserialize( storedAgain, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( OutcomeText( third, "o" ) == OutcomeText( coordinator, "o" ) );

        // a document of an unknown version is refused and leaves the state as it was
        CORE::CDataNode future( "fleet", GUCEF_DATATYPE_OBJECT );
        future.SetAttribute( "version", (UInt32) 99 );
        ASSERT_FALSE( third.Deserialize( future, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( 1 == third.GetOrderCount() && 3 == third.GetNodeCount() );

        // an unreadable order is left out, the rest is restored
        CORE::CDataNode damaged( stored );
        CORE::CDataNode* orders = damaged.FindChild( "orders" );
        ASSERT_TRUE( GUCEF_NULL != orders );
        if ( GUCEF_NULL != orders )
            orders->AddChild( "orderState", GUCEF_DATATYPE_OBJECT )->SetAttribute( "status", "nonsense" );
        CFleetCoordinator partial;
        ASSERT_FALSE( partial.Deserialize( damaged, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( 1 == partial.GetOrderCount() && 3 == partial.GetNodeCount() );

        // a clone is an independent coordinator in the same state
        CFleetCoordinator* clone = static_cast< CFleetCoordinator* >( coordinator.Clone() );
        ASSERT_TRUE( GUCEF_NULL != clone && OutcomeText( *clone, "o" ) == OutcomeText( coordinator, "o" ) );
        GUCEF_DELETE clone;
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: The same events give the same commands, whatever the order nodes announced in" )
    try
    {
        CFleetCoordinator first;
        CFleetSim firstSim( first, 1000 );
        SetUpScenario( first, firstSim, false );
        CFleetCoordinator second;
        CFleetSim secondSim( second, 1000 );
        SetUpScenario( second, secondSim, false );
        CFleetCoordinator reversed;
        CFleetSim reversedSim( reversed, 1000 );
        SetUpScenario( reversed, reversedSim, true );
        for ( UInt32 n=0; n<200; ++n )
        {
            StepScenario( first, firstSim );
            StepScenario( second, secondSim );
            StepScenario( reversed, reversedSim );
        }
        ASSERT_FALSE( firstSim.log.empty() );
        ASSERT_TRUE( firstSim.log == secondSim.log );
        ASSERT_TRUE( firstSim.log == reversedSim.log );
        ASSERT_TRUE( firstSim.commandTimes == reversedSim.commandTimes );
        ASSERT_TRUE( OutcomeText( first, "o" ) == OutcomeText( reversed, "o" ) );

        // nodes that join an order in any order within one batch give the same batch
        CFleetCoordinator forward;
        CFleetCoordinator backward;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == forward.AddOrder( MakeFleetOrder( "o" ), 1000 ) );
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == backward.AddOrder( MakeFleetOrder( "o" ), 1000 ) );
        static const UInt32 shuffle[] = { 3, 9, 0, 7, 1, 8, 5, 2, 6, 4 };
        for ( UInt32 i=0; i<10; ++i )
        {
            forward.OnNodeAnnounced( MakeFleetNode( FleetMachineId( i ), FleetNodeName( i ) ), 1100 );
            backward.OnNodeAnnounced( MakeFleetNode( FleetMachineId( shuffle[ i ] ), FleetNodeName( shuffle[ i ] ) ), 1100 );
        }
        TFleetCommandVector forwardCommands = Drain( forward );
        TFleetCommandVector backwardCommands = Drain( backward );
        ASSERT_TRUE( 10 == forwardCommands.size() );
        ASSERT_TRUE( FleetCommandsToText( forwardCommands ) == FleetCommandsToText( backwardCommands ) );
        ASSERT_TRUE( 10 == forwardCommands.size() && forwardCommands[ 0 ].machineId == FleetMachineId( 0 ) && forwardCommands[ 9 ].machineId == FleetMachineId( 9 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformScaleTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "FleetCoordinator: An order for 5000 nodes in canary and percentage waves runs to completion in a sane time" )
    try
    {
        const UInt64 resolution = MT::PrecisionTimerResolution();
        const UInt64 start = MT::PrecisionTickCount();

        const UInt32 nodeCount = 5000;
        CFleetCoordinator coordinator;
        CFleetSim sim( coordinator, 1000 );
        AnnounceFleetNodes( coordinator, nodeCount, sim.nowMs );
        sim.outcomes[ FleetMachineId( 77 ) ] = FLEETSIM_ROLL_BACK;
        sim.outcomes[ FleetMachineId( 1234 ) ] = FLEETSIM_FAIL_APPLY;
        sim.outcomes[ FleetMachineId( 4321 ) ] = FLEETSIM_FAIL_PREPARE;

        CFleetOrder order = MakeFleetOrder( "o-big" );
        order.strategy = FLEETORDERSTRATEGY_WAVES;
        order.canaryNames.push_back( "node-0000?" );
        order.waveSizePercent = 10;
        order.pauseBetweenWavesMs = 200;
        order.abortFailurePercent = 1;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == coordinator.AddOrder( order, sim.nowMs ) );
        sim.RunUntilSettled( "o-big", 100, 10000 );

        const UInt64 elapsedMs = ( MT::PrecisionTickCount() - start ) * 1000 / ( resolution > 0 ? resolution : 1 );
        CFleetOrderState state;
        ASSERT_TRUE( coordinator.GetOrderState( "o-big", state ) );
        ASSERT_TRUE( FLEETORDERSTATUS_COMPLETED == state.status );
        ASSERT_TRUE( nodeCount - 3 == state.GetStateCount( FLEETNODESTATE_DONE ) );
        ASSERT_TRUE( 3 == state.GetFailureCount() );
        // 10 canaries, then waves of 500
        ASSERT_TRUE( 11 == state.waveCount );
        ASSERT_TRUE( nodeCount * 2 - 1 == sim.CountCommands( FLEETCOMMAND_PREPARE ) + sim.CountCommands( FLEETCOMMAND_APPLY ) );
        ASSERT_TRUE( 0 == coordinator.GetIgnoredReportCount() );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Fleet scale test: " << nodeCount << " nodes in " << elapsedMs << " ms" );
        ASSERT_TRUE( elapsedMs < 5000 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformFleetCoordinatorTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Fleet coordinator TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "FleetCoordinator" );

    PerformAddOrderTests();
    PerformBasicFlowTests();
    PerformStrategyTests();
    PerformStopTests();
    PerformReconnectTests();
    PerformReportTests();
    PerformPersistenceAndDeterminismTests();
    PerformScaleTests();
}

/*-------------------------------------------------------------------------*/
