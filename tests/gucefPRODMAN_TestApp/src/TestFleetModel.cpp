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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestFleetHelpers.h"
#include "TestFleetModel.h"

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

/** A selector with one criterion of each kind given as a text, empty texts left out */
static CFleetTargetSelector
MakeSelector( const char* machineId, const char* namePattern, const char* os, const char* arch, const char* capability )
{GUCEF_TRACE;

    CFleetTargetSelector selector;
    if ( GUCEF_NULL != machineId )
        selector.machineIds.push_back( machineId );
    if ( GUCEF_NULL != namePattern )
        selector.namePatterns.push_back( namePattern );
    if ( GUCEF_NULL != os )
        selector.osList.push_back( os );
    if ( GUCEF_NULL != arch )
        selector.archList.push_back( arch );
    if ( GUCEF_NULL != capability )
        selector.requiredCapabilities.push_back( capability );
    return selector;
}

/*-------------------------------------------------------------------------*/

/** A node with everything the selector tests look at */
static CFleetNodeInfo
MakeSelectorNode( void )
{GUCEF_TRACE;

    CFleetNodeInfo node = MakeFleetNode( "AbC123", "Lab-Worker-07" );
    node.os = "Linux";
    node.arch = "x86_64";
    node.capabilities.clear();
    node.capabilities.push_back( "mcp" );
    node.capabilities.push_back( "LLM" );
    return node;
}

/*-------------------------------------------------------------------------*/

static void
PerformSelectorTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Fleet: An empty selector matches nothing, also not a node with every property" )
    try
    {
        CFleetTargetSelector selector;
        ASSERT_TRUE( selector.IsEmpty() );
        ASSERT_FALSE( selector.Matches( MakeSelectorNode() ) );
        ASSERT_FALSE( selector.Matches( CFleetNodeInfo() ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fleet: Each selector criterion accepts and rejects on its own, ignoring case" )
    try
    {
        struct SCase
        {
            const char* machineId;
            const char* namePattern;
            const char* os;
            const char* arch;
            const char* capability;
            bool expected;
        };
        static const SCase cases[] =
        {
            { "AbC123", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, true },
            { "abc123", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, true },
            { "abc124", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, false },
            { "abc12", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, false },
            { GUCEF_NULL, "Lab-Worker-07", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, true },
            { GUCEF_NULL, "lab-worker-07", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, true },
            { GUCEF_NULL, "lab-*", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, true },
            { GUCEF_NULL, "*-07", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, true },
            { GUCEF_NULL, "*", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, true },
            { GUCEF_NULL, "LAB-WORKER-0?", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, true },
            { GUCEF_NULL, "lab-worker-?", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, false },
            { GUCEF_NULL, "lab-*-08", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, false },
            { GUCEF_NULL, "worker", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, false },
            { GUCEF_NULL, "lab-worker-07x", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, false },
            { GUCEF_NULL, "?ab-worker-07", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, true },
            { GUCEF_NULL, GUCEF_NULL, "linux", GUCEF_NULL, GUCEF_NULL, true },
            { GUCEF_NULL, GUCEF_NULL, "windows", GUCEF_NULL, GUCEF_NULL, false },
            { GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, "X86_64", GUCEF_NULL, true },
            { GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, "arm64", GUCEF_NULL, false },
            { GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, "llm", true },
            { GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, "gpu", false },
            { "abc123", "lab-*", "linux", "x86_64", "mcp", true },
            { "abc123", "lab-*", "linux", "arm64", "mcp", false },
            { "abc123", "other-*", "linux", "x86_64", "mcp", false },
            { "zzz", "lab-*", "linux", "x86_64", "mcp", false }
        };
        CFleetNodeInfo node = MakeSelectorNode();
        for ( size_t i=0; i<sizeof( cases ) / sizeof( cases[ 0 ] ); ++i )
        {
            const SCase& c = cases[ i ];
            CFleetTargetSelector selector = MakeSelector( c.machineId, c.namePattern, c.os, c.arch, c.capability );
            ASSERT_FALSE( selector.IsEmpty() );
            bool matches = selector.Matches( node );
            if ( matches != c.expected )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Fleet selector case " << (UInt32) i << " gave " << matches );
                ERRORHERE;
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fleet: Lists within a criterion are alternatives, capabilities must all be present" )
    try
    {
        CFleetNodeInfo node = MakeSelectorNode();
        CFleetTargetSelector selector;
        selector.namePatterns.push_back( "db-*" );
        selector.namePatterns.push_back( "lab-*" );
        ASSERT_TRUE( selector.Matches( node ) );
        selector.osList.push_back( "windows" );
        ASSERT_FALSE( selector.Matches( node ) );
        selector.osList.push_back( "linux" );
        ASSERT_TRUE( selector.Matches( node ) );

        CFleetTargetSelector capabilities;
        capabilities.requiredCapabilities.push_back( "mcp" );
        capabilities.requiredCapabilities.push_back( "llm" );
        ASSERT_TRUE( capabilities.Matches( node ) );
        capabilities.requiredCapabilities.push_back( "gpu" );
        ASSERT_FALSE( capabilities.Matches( node ) );

        CFleetNodeInfo noCapabilities = node;
        noCapabilities.capabilities.clear();
        CFleetTargetSelector one;
        one.requiredCapabilities.push_back( "mcp" );
        ASSERT_FALSE( one.Matches( noCapabilities ) );

        CFleetTargetSelector ids;
        ids.machineIds.push_back( "x" );
        ids.machineIds.push_back( "ABC123" );
        ASSERT_TRUE( ids.Matches( node ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fleet: A selector survives its document and an empty one stays empty" )
    try
    {
        CFleetTargetSelector selector = MakeSelector( "a1", "lab-*", "linux", "arm64", "mcp" );
        selector.namePatterns.push_back( "db-??" );
        selector.requiredCapabilities.push_back( "llm" );
        CORE::CDataNode document( "targets", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( selector.Serialize( document, CORE::CDataNodeSerializableSettings() ) );
        CFleetTargetSelector read;
        ASSERT_TRUE( read.Deserialize( document, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( read == selector );

        CFleetTargetSelector empty;
        CORE::CDataNode emptyDocument( "targets", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( empty.Serialize( emptyDocument, CORE::CDataNodeSerializableSettings() ) );
        CFleetTargetSelector emptyRead = selector;
        ASSERT_TRUE( emptyRead.Deserialize( emptyDocument, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( emptyRead.IsEmpty() );
        ASSERT_FALSE( emptyRead.Matches( MakeSelectorNode() ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformNodeInfoTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Fleet: Node information survives its document with targets and capabilities" )
    try
    {
        CFleetNodeInfo node = MakeSelectorNode();
        node.connected = false;
        CFleetNodeTarget second;
        second.product = "gucef-mcp";
        second.channel = "beta";
        second.installedSequence = 0xFFFFFFFF0ULL;
        second.installedVersion = "2.0";
        second.forcePush = FLEETFORCEPUSH_REFUSE;
        node.targets.push_back( second );

        CORE::CDataNode document( "node", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( node.Serialize( document, CORE::CDataNodeSerializableSettings() ) );
        CFleetNodeInfo read;
        ASSERT_TRUE( read.Deserialize( document, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( read == node );
        ASSERT_TRUE( 2 == read.targets.size() );
        ASSERT_TRUE( 0xFFFFFFFF0ULL == read.targets[ 1 ].installedSequence );
        ASSERT_TRUE( FLEETFORCEPUSH_REFUSE == read.targets[ 1 ].forcePush );
        ASSERT_TRUE( FLEETFORCEPUSH_ACCEPT == read.targets[ 0 ].forcePush );

        ASSERT_TRUE( GUCEF_NULL != read.FindTarget( "gucef-mcp" ) );
        ASSERT_TRUE( GUCEF_NULL == read.FindTarget( "GUCEF-MCP" ) );
        ASSERT_TRUE( GUCEF_NULL == read.FindTarget( "other" ) );
        ASSERT_TRUE( read.HasCapability( "llm" ) );
        ASSERT_FALSE( read.HasCapability( "gpu" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fleet: Node information without a machine id, or a target with an unknown policy, is refused" )
    try
    {
        CORE::CDataNode noId( "node", GUCEF_DATATYPE_OBJECT );
        noId.SetAttribute( "name", "x" );
        CFleetNodeInfo read;
        ASSERT_FALSE( read.Deserialize( noId, CORE::CDataNodeSerializableSettings() ) );

        CORE::CDataNode badTarget( "target", GUCEF_DATATYPE_OBJECT );
        badTarget.SetAttribute( "product", "p" );
        badTarget.SetAttribute( "forcePush", "maybe" );
        CFleetNodeTarget target;
        target.forcePush = FLEETFORCEPUSH_ACCEPT;
        ASSERT_FALSE( target.Deserialize( badTarget, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( FLEETFORCEPUSH_REFUSE == target.forcePush );

        // a policy that is not given at all is the default: refuse
        CORE::CDataNode noPolicy( "target", GUCEF_DATATYPE_OBJECT );
        noPolicy.SetAttribute( "product", "p" );
        CFleetNodeTarget defaulted;
        defaulted.forcePush = FLEETFORCEPUSH_ACCEPT;
        ASSERT_TRUE( defaulted.Deserialize( noPolicy, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( FLEETFORCEPUSH_REFUSE == defaulted.forcePush );
        ASSERT_TRUE( FLEETFORCEPUSH_REFUSE == CFleetNodeTarget().forcePush );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** How a valid order is broken for one validation case */
enum EOrderBreak
{
    ORDERBREAK_NONE = 0,
    ORDERBREAK_NO_ID,
    ORDERBREAK_ID_WITH_SPACE,
    ORDERBREAK_LONG_ID,
    ORDERBREAK_NO_PRODUCT,
    ORDERBREAK_NO_CHANNEL,
    ORDERBREAK_ZERO_SEQUENCE,
    ORDERBREAK_NO_DIGEST,
    ORDERBREAK_UPPER_DIGEST,
    ORDERBREAK_SHORT_DIGEST,
    ORDERBREAK_EMPTY_SELECTOR,
    ORDERBREAK_WAVE_PERCENT_101,
    ORDERBREAK_FAILURE_PERCENT_101,
    ORDERBREAK_WAVES_WITHOUT_SIZE,
    ORDERBREAK_DEADLINE_AT_CREATION,
    ORDERBREAK_DEADLINE_BEFORE_CREATION,
    ORDERBREAK_WAVE_PERCENT_100,
    ORDERBREAK_FAILURE_PERCENT_100,
    ORDERBREAK_WAVES_WITH_COUNT,
    ORDERBREAK_WAVES_WITH_PERCENT,
    ORDERBREAK_DEADLINE_AFTER_CREATION,
    ORDERBREAK_ID_SELECTOR_ONLY,
    ORDERBREAK_PREPARE_ONLY
};

/*-------------------------------------------------------------------------*/

static void
PerformOrderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Fleet: Order validation accepts the valid forms and names the reason for each invalid one" )
    try
    {
        struct SCase
        {
            EOrderBreak breakIt;
            bool valid;
        };
        static const SCase cases[] =
        {
            { ORDERBREAK_NONE, true },
            { ORDERBREAK_NO_ID, false },
            { ORDERBREAK_ID_WITH_SPACE, false },
            { ORDERBREAK_LONG_ID, false },
            { ORDERBREAK_NO_PRODUCT, false },
            { ORDERBREAK_NO_CHANNEL, false },
            { ORDERBREAK_ZERO_SEQUENCE, false },
            { ORDERBREAK_NO_DIGEST, false },
            { ORDERBREAK_UPPER_DIGEST, false },
            { ORDERBREAK_SHORT_DIGEST, false },
            { ORDERBREAK_EMPTY_SELECTOR, false },
            { ORDERBREAK_WAVE_PERCENT_101, false },
            { ORDERBREAK_FAILURE_PERCENT_101, false },
            { ORDERBREAK_WAVES_WITHOUT_SIZE, false },
            { ORDERBREAK_DEADLINE_AT_CREATION, false },
            { ORDERBREAK_DEADLINE_BEFORE_CREATION, false },
            { ORDERBREAK_WAVE_PERCENT_100, true },
            { ORDERBREAK_FAILURE_PERCENT_100, true },
            { ORDERBREAK_WAVES_WITH_COUNT, true },
            { ORDERBREAK_WAVES_WITH_PERCENT, true },
            { ORDERBREAK_DEADLINE_AFTER_CREATION, true },
            { ORDERBREAK_ID_SELECTOR_ONLY, true },
            { ORDERBREAK_PREPARE_ONLY, true }
        };
        for ( size_t i=0; i<sizeof( cases ) / sizeof( cases[ 0 ] ); ++i )
        {
            CFleetOrder order = MakeFleetOrder( "order-1", 5, 1000 );
            switch ( cases[ i ].breakIt )
            {
                case ORDERBREAK_NO_ID: order.orderId.Clear(); break;
                case ORDERBREAK_ID_WITH_SPACE: order.orderId = "order 1"; break;
                case ORDERBREAK_LONG_ID: { CORE::CString id; for ( UInt32 n=0; n<=CFleetOrder::MaxIdLength; ++n ) id += 'x'; order.orderId = id; break; }
                case ORDERBREAK_NO_PRODUCT: order.product.Clear(); break;
                case ORDERBREAK_NO_CHANNEL: order.channel.Clear(); break;
                case ORDERBREAK_ZERO_SEQUENCE: order.sequence = 0; break;
                case ORDERBREAK_NO_DIGEST: order.manifestSha256.Clear(); break;
                case ORDERBREAK_UPPER_DIGEST: order.manifestSha256 = order.manifestSha256.Uppercase(); break;
                case ORDERBREAK_SHORT_DIGEST: order.manifestSha256 = "abcdef"; break;
                case ORDERBREAK_EMPTY_SELECTOR: order.selector = CFleetTargetSelector(); break;
                case ORDERBREAK_WAVE_PERCENT_101: order.waveSizePercent = 101; break;
                case ORDERBREAK_FAILURE_PERCENT_101: order.abortFailurePercent = 101; break;
                case ORDERBREAK_WAVES_WITHOUT_SIZE: order.strategy = FLEETORDERSTRATEGY_WAVES; break;
                case ORDERBREAK_DEADLINE_AT_CREATION: order.deadlineUtcMs = order.createdUtcMs; break;
                case ORDERBREAK_DEADLINE_BEFORE_CREATION: order.deadlineUtcMs = order.createdUtcMs - 1; break;
                case ORDERBREAK_WAVE_PERCENT_100: order.waveSizePercent = 100; break;
                case ORDERBREAK_FAILURE_PERCENT_100: order.abortFailurePercent = 100; break;
                case ORDERBREAK_WAVES_WITH_COUNT: order.strategy = FLEETORDERSTRATEGY_WAVES; order.waveSizeCount = 1; break;
                case ORDERBREAK_WAVES_WITH_PERCENT: order.strategy = FLEETORDERSTRATEGY_WAVES; order.waveSizePercent = 1; break;
                case ORDERBREAK_DEADLINE_AFTER_CREATION: order.deadlineUtcMs = order.createdUtcMs + 1; break;
                case ORDERBREAK_ID_SELECTOR_ONLY: order.selector = CFleetTargetSelector(); order.selector.machineIds.push_back( "m1" ); break;
                case ORDERBREAK_PREPARE_ONLY: order.mode = FLEETORDERMODE_PREPARE_ONLY; break;
                default: break;
            }
            CORE::CString reason;
            bool valid = order.IsValid( reason );
            if ( valid != cases[ i ].valid || valid != reason.IsNULLOrEmpty() || valid != order.IsValid() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Fleet order validation case " << (UInt32) i << " gave " << valid << ": " << reason );
                ERRORHERE;
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fleet: An order with every field set survives its document" )
    try
    {
        CFleetOrder order = MakeFleetOrder( "order-rt", 0x100000001ULL, 1700000000000ULL );
        order.deadlineUtcMs = 1700000600000ULL;
        order.selector = MakeSelector( "m1", "lab-*", "linux", "x86_64", "llm" );
        order.mode = FLEETORDERMODE_PREPARE_ONLY;
        order.strategy = FLEETORDERSTRATEGY_WAVES;
        order.canaryNames.push_back( "canary-*" );
        order.canaryNames.push_back( "lab-0?" );
        order.waveSizeCount = 7;
        order.waveSizePercent = 15;
        order.pauseBetweenWavesMs = 0x200000000ULL;
        order.abortFailureCount = 3;
        order.abortFailurePercent = 12;

        CORE::CDataNode document( "order", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( order.Serialize( document, CORE::CDataNodeSerializableSettings() ) );
        CFleetOrder read;
        ASSERT_TRUE( read.Deserialize( document, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( read == order );
        ASSERT_TRUE( read.IsValid() );

        // a copy of the document reads the same
        CORE::CDataNode copy( document );
        CFleetOrder readCopy;
        ASSERT_TRUE( readCopy.Deserialize( copy, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( readCopy == order );

        CFleetOrder* clone = static_cast< CFleetOrder* >( order.Clone() );
        ASSERT_TRUE( GUCEF_NULL != clone && *clone == order );
        GUCEF_DELETE clone;
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fleet: The kind of an order: update is the default, a verify or repair may name any installed release, a kind an older reader does not know is written as version 2" )
    try
    {
        CORE::CString reason;
        CFleetOrder update = MakeFleetOrder( "order-kind" );
        ASSERT_TRUE( FLEETORDERKIND_UPDATE == update.kind && update.IsValid( reason ) );

        // names of the kinds
        for ( UInt32 k=0; k<(UInt32) FLEETORDERKIND_COUNT; ++k )
        {
            TFleetOrderKind kind = FLEETORDERKIND_UPDATE;
            const CORE::CString name = FleetOrderKindToString( (TFleetOrderKind) k );
            ASSERT_TRUE( !name.IsNULLOrEmpty() && TryParseFleetOrderKind( name, kind ) && kind == (TFleetOrderKind) k );
            ASSERT_TRUE( TryParseFleetOrderKind( name.Uppercase(), kind ) && kind == (TFleetOrderKind) k );
            ASSERT_TRUE( 0 != FleetOrderKindBit( (TFleetOrderKind) k ) );
        }
        TFleetOrderKind unknownKind = FLEETORDERKIND_UPDATE;
        ASSERT_FALSE( TryParseFleetOrderKind( "restart", unknownKind ) );
        ASSERT_TRUE( FleetOrderKindToString( FLEETORDERKIND_COUNT ).IsNULLOrEmpty() && 0 == FleetOrderKindBit( FLEETORDERKIND_COUNT ) );
        ASSERT_TRUE( 7 == GetAllFleetOrderKindsMask() );

        // a verify or repair of the release the nodes have, or of any release
        CFleetOrder repair = update;
        repair.kind = FLEETORDERKIND_REPAIR;
        ASSERT_TRUE( repair.IsValid( reason ) );
        CFleetOrder any = repair;
        any.sequence = 0;
        any.manifestSha256.Clear();
        ASSERT_TRUE( any.IsValid( reason ) );
        any.kind = FLEETORDERKIND_VERIFY;
        ASSERT_TRUE( any.IsValid( reason ) );
        // while an update of no release is no order
        CFleetOrder noRelease = any;
        noRelease.kind = FLEETORDERKIND_UPDATE;
        ASSERT_FALSE( noRelease.IsValid( reason ) );

        // a digest without a sequence, a sequence without a digest, nothing to stage, a kind that is not one
        CFleetOrder digestOnly = any;
        digestOnly.manifestSha256 = update.manifestSha256;
        ASSERT_FALSE( digestOnly.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "any installed release" ) >= 0 );
        CFleetOrder sequenceOnly = any;
        sequenceOnly.sequence = 4;
        ASSERT_FALSE( sequenceOnly.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "digest" ) >= 0 );
        CFleetOrder stages = repair;
        stages.mode = FLEETORDERMODE_PREPARE_ONLY;
        ASSERT_FALSE( stages.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "nothing to stage" ) >= 0 );
        CFleetOrder strange = repair;
        strange.kind = FLEETORDERKIND_COUNT;
        ASSERT_FALSE( strange.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "kind" ) >= 0 );

        // the documents: an update is version 1 as it always was, with the kind named; the other kinds are version 2
        CORE::CDataNode updateDocument( "order", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( update.Serialize( updateDocument, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( 1 == updateDocument.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true ) );
        ASSERT_TRUE( "update" == updateDocument.GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty, true ) );
        CORE::CDataNode repairDocument( "order", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( any.Serialize( repairDocument, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( 2 == repairDocument.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true ) );
        CFleetOrder read;
        ASSERT_TRUE( read.Deserialize( repairDocument, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( read == any && FLEETORDERKIND_VERIFY == read.kind && 0 == read.sequence );
        ASSERT_TRUE( read != update );

        // a document of an older writer has no kind: an update; one of an unknown kind is refused, and so is a version above this one
        CORE::CDataNode oldDocument( updateDocument );
        oldDocument.DelAttribute( "kind" );
        CFleetOrder readOld;
        ASSERT_TRUE( readOld.Deserialize( oldDocument, CORE::CDataNodeSerializableSettings() ) && FLEETORDERKIND_UPDATE == readOld.kind && readOld == update );
        CORE::CDataNode unknownDocument( repairDocument );
        unknownDocument.SetAttribute( "kind", "restart" );
        ASSERT_FALSE( read.Deserialize( unknownDocument, CORE::CDataNodeSerializableSettings() ) );
        CORE::CDataNode futureDocument( repairDocument );
        futureDocument.SetAttribute( "version", (UInt32) CFleetOrder::CurrentVersion + 1 );
        ASSERT_FALSE( read.Deserialize( futureDocument, CORE::CDataNodeSerializableSettings() ) );

        // a document without a mode is an update the writer left unfinished, and a verify or repair that needs none
        CORE::CDataNode noMode( repairDocument );
        noMode.DelAttribute( "mode" );
        ASSERT_TRUE( read.Deserialize( noMode, CORE::CDataNodeSerializableSettings() ) && FLEETORDERMODE_PREPARE_AND_APPLY == read.mode && read.IsValid() );
        CORE::CDataNode updateNoMode( updateDocument );
        updateNoMode.DelAttribute( "mode" );
        ASSERT_FALSE( read.Deserialize( updateNoMode, CORE::CDataNodeSerializableSettings() ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fleet: The kinds a node announces survive its document; a node that announced none knows updates only" )
    try
    {
        CFleetNodeInfo legacy = MakeFleetNode( "m1", "node-1" );
        ASSERT_TRUE( 0 == legacy.orderKindMask && legacy.SupportsOrderKind( FLEETORDERKIND_UPDATE ) );
        ASSERT_FALSE( legacy.SupportsOrderKind( FLEETORDERKIND_VERIFY ) || legacy.SupportsOrderKind( FLEETORDERKIND_REPAIR ) );

        CFleetNodeInfo modern = legacy;
        modern.orderKindMask = GetAllFleetOrderKindsMask();
        ASSERT_TRUE( modern.SupportsOrderKind( FLEETORDERKIND_VERIFY ) && modern.SupportsOrderKind( FLEETORDERKIND_REPAIR ) );
        ASSERT_TRUE( modern != legacy );
        CFleetNodeInfo verifyOnly = legacy;
        verifyOnly.orderKindMask = FleetOrderKindBit( FLEETORDERKIND_VERIFY );
        ASSERT_TRUE( verifyOnly.SupportsOrderKind( FLEETORDERKIND_VERIFY ) && !verifyOnly.SupportsOrderKind( FLEETORDERKIND_REPAIR ) );

        CORE::CDataNode document( "node", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( modern.Serialize( document, CORE::CDataNodeSerializableSettings() ) );
        CFleetNodeInfo read;
        ASSERT_TRUE( read.Deserialize( document, CORE::CDataNodeSerializableSettings() ) && read == modern );

        // a node without kinds writes none: the document of an older hub reads the same
        CORE::CDataNode legacyDocument( "node", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( legacy.Serialize( legacyDocument, CORE::CDataNodeSerializableSettings() ) && GUCEF_NULL == legacyDocument.FindChild( "orderKinds" ) );
        ASSERT_TRUE( read.Deserialize( legacyDocument, CORE::CDataNodeSerializableSettings() ) && read == legacy && 0 == read.orderKindMask );

        // commands: the kind is part of what a command is
        CFleetCommand update( FLEETCOMMAND_PREPARE, "m1", "o1", "p", "c", 3, FLEETTEST_DIGEST );
        CFleetCommand repair( FLEETCOMMAND_PREPARE, "m1", "o1", "p", "c", 3, FLEETTEST_DIGEST, 0, FLEETORDERKIND_REPAIR );
        ASSERT_TRUE( FLEETORDERKIND_UPDATE == update.kind && FLEETORDERKIND_REPAIR == repair.kind );
        ASSERT_TRUE( update != repair && repair == CFleetCommand( repair ) );
        ASSERT_TRUE( update.ToString().HasSubstr( "(" ) < 0 && repair.ToString().HasSubstr( "(repair)" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fleet: An order document of an unknown version, mode or strategy is refused" )
    try
    {
        CFleetOrder order = MakeFleetOrder( "order-bad" );
        CORE::CDataNode document( "order", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( order.Serialize( document, CORE::CDataNodeSerializableSettings() ) );

        CORE::CDataNode badVersion( document );
        badVersion.SetAttribute( "version", (UInt32) 99 );
        CFleetOrder read;
        ASSERT_FALSE( read.Deserialize( badVersion, CORE::CDataNodeSerializableSettings() ) );

        CORE::CDataNode noVersion( "order", GUCEF_DATATYPE_OBJECT );
        ASSERT_FALSE( read.Deserialize( noVersion, CORE::CDataNodeSerializableSettings() ) );

        CORE::CDataNode badMode( document );
        badMode.SetAttribute( "mode", "rollback" );
        ASSERT_FALSE( read.Deserialize( badMode, CORE::CDataNodeSerializableSettings() ) );

        CORE::CDataNode badStrategy( document );
        badStrategy.FindChild( "strategy" )->SetAttribute( "type", "random" );
        ASSERT_FALSE( read.Deserialize( badStrategy, CORE::CDataNodeSerializableSettings() ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformTypeAndCommandTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Fleet: Every enumeration value has a name that reads back, unknown names are refused" )
    try
    {
        for ( Int32 i=0; i<FLEETNODESTATE_COUNT; ++i )
        {
            TFleetNodeState state = FLEETNODESTATE_COUNT;
            ASSERT_TRUE( TryParseFleetNodeState( FleetNodeStateToString( (TFleetNodeState) i ), state ) && (Int32) state == i );
            ASSERT_TRUE( TryParseFleetNodeState( FleetNodeStateToString( (TFleetNodeState) i ).Uppercase(), state ) && (Int32) state == i );
        }
        for ( Int32 i=FLEETORDERSTATUS_ACTIVE; i<=FLEETORDERSTATUS_CANCELLED; ++i )
        {
            TFleetOrderStatus status = FLEETORDERSTATUS_ACTIVE;
            ASSERT_TRUE( TryParseFleetOrderStatus( FleetOrderStatusToString( (TFleetOrderStatus) i ), status ) && (Int32) status == i );
        }
        for ( Int32 i=FLEETCOMMAND_PREPARE; i<=FLEETCOMMAND_ABORT; ++i )
        {
            TFleetCommandType type = FLEETCOMMAND_PREPARE;
            ASSERT_TRUE( TryParseFleetCommandType( FleetCommandTypeToString( (TFleetCommandType) i ), type ) && (Int32) type == i );
        }
        TFleetOrderMode mode = FLEETORDERMODE_PREPARE_ONLY;
        ASSERT_TRUE( TryParseFleetOrderMode( "prepareAndApply", mode ) && FLEETORDERMODE_PREPARE_AND_APPLY == mode );
        ASSERT_TRUE( TryParseFleetOrderMode( "prepareOnly", mode ) && FLEETORDERMODE_PREPARE_ONLY == mode );
        TFleetOrderStrategy strategy = FLEETORDERSTRATEGY_ALL_AT_ONCE;
        ASSERT_TRUE( TryParseFleetOrderStrategy( "waves", strategy ) && FLEETORDERSTRATEGY_WAVES == strategy );
        TFleetForcePushPolicy policy = FLEETFORCEPUSH_REFUSE;
        ASSERT_TRUE( TryParseFleetForcePushPolicy( "accept", policy ) && FLEETFORCEPUSH_ACCEPT == policy );

        TFleetNodeState unchanged = FLEETNODESTATE_DONE;
        ASSERT_FALSE( TryParseFleetNodeState( "finished", unchanged ) );
        ASSERT_TRUE( FLEETNODESTATE_DONE == unchanged );
        ASSERT_FALSE( TryParseFleetOrderMode( "", mode ) );
        ASSERT_FALSE( TryParseFleetForcePushPolicy( "yes", policy ) );
        ASSERT_TRUE( FleetNodeStateToString( FLEETNODESTATE_COUNT ).IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fleet: Terminal, reportable and failure states are the documented sets" )
    try
    {
        static const bool terminal[ FLEETNODESTATE_COUNT ] =   { false, false, false, false, false, true, true, true, true, true, true, false };
        static const bool reportable[ FLEETNODESTATE_COUNT ] = { false, true, true, true, true, true, true, true, true, true, false, false };
        static const bool failure[ FLEETNODESTATE_COUNT ] =    { false, false, false, false, false, false, false, false, true, true, false, false };
        for ( Int32 i=0; i<FLEETNODESTATE_COUNT; ++i )
        {
            ASSERT_TRUE( IsFleetNodeStateTerminal( (TFleetNodeState) i ) == terminal[ i ] );
            ASSERT_TRUE( IsFleetNodeStateReportable( (TFleetNodeState) i ) == reportable[ i ] );
            ASSERT_TRUE( IsFleetNodeStateFailure( (TFleetNodeState) i ) == failure[ i ] );
        }
        ASSERT_TRUE( IsFleetOrderStatusOpen( FLEETORDERSTATUS_ACTIVE ) );
        ASSERT_TRUE( IsFleetOrderStatusOpen( FLEETORDERSTATUS_HALTED_BY_OPERATOR ) );
        ASSERT_FALSE( IsFleetOrderStatusOpen( FLEETORDERSTATUS_HALTED_BY_THRESHOLD ) );
        ASSERT_FALSE( IsFleetOrderStatusOpen( FLEETORDERSTATUS_COMPLETED ) );
        ASSERT_FALSE( IsFleetOrderStatusOpen( FLEETORDERSTATUS_EXPIRED ) );
        ASSERT_FALSE( IsFleetOrderStatusOpen( FLEETORDERSTATUS_CANCELLED ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fleet: A command is a plain value that carries only the trigger" )
    try
    {
        CFleetCommand command( FLEETCOMMAND_APPLY, "m1", "o1", "p", "c", 9, FLEETTEST_DIGEST );
        CFleetCommand copy( command );
        ASSERT_TRUE( copy == command );
        CFleetCommand assigned;
        assigned = command;
        ASSERT_TRUE( assigned == command );
        assigned.sequence = 10;
        ASSERT_TRUE( assigned != command );
        ASSERT_TRUE( command.ToString() == "apply m1 o1 p/c#9" );
        ASSERT_TRUE( FLEETCOMMAND_PREPARE == CFleetCommand().type && 0 == CFleetCommand().sequence );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Fleet: An order state survives its document and counts display states" )
    try
    {
        CFleetOrderState state;
        state.order = MakeFleetOrder( "order-state" );
        state.status = FLEETORDERSTATUS_HALTED_BY_OPERATOR;
        state.statusReason = "halted by the operator";
        state.statusChangedMs = 5000;
        state.currentWave = 2;
        state.waveCount = 4;
        state.currentWaveEnded = true;
        state.currentWaveEndedMs = 4000;
        static const TFleetNodeState states[] = { FLEETNODESTATE_PENDING, FLEETNODESTATE_PENDING, FLEETNODESTATE_PREPARED, FLEETNODESTATE_FAILED, FLEETNODESTATE_ROLLED_BACK };
        for ( UInt32 i=0; i<5; ++i )
        {
            CFleetNodeOrderState node;
            node.machineId = FleetMachineId( i );
            node.name = FleetNodeName( i );
            node.state = states[ i ];
            node.wave = i % 4;
            node.applyIssued = 2 == i;
            node.connected = 1 == i;
            node.detail = "detail";
            node.lastChangeMs = 100 + i;
            node.lastCommandMs = 200 + i;
            state.nodes.push_back( node );
        }
        state.RecountStates();
        ASSERT_TRUE( 1 == state.GetStateCount( FLEETNODESTATE_UNREACHABLE ) );
        ASSERT_TRUE( 1 == state.GetStateCount( FLEETNODESTATE_PENDING ) );
        ASSERT_TRUE( 1 == state.GetStateCount( FLEETNODESTATE_PREPARED ) );
        ASSERT_TRUE( 2 == state.GetFailureCount() );
        ASSERT_TRUE( 0 == state.GetStateCount( FLEETNODESTATE_COUNT ) );
        ASSERT_TRUE( GUCEF_NULL != state.FindNode( FleetMachineId( 3 ) ) && FLEETNODESTATE_FAILED == state.FindNode( FleetMachineId( 3 ) )->state );
        ASSERT_TRUE( GUCEF_NULL == state.FindNode( "nope" ) );

        CORE::CDataNode document( "orderState", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( state.Serialize( document, CORE::CDataNodeSerializableSettings() ) );
        CFleetOrderState read;
        ASSERT_TRUE( read.Deserialize( document, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( read.order == state.order );
        ASSERT_TRUE( read.status == state.status && read.statusReason == state.statusReason && read.statusChangedMs == state.statusChangedMs );
        ASSERT_TRUE( read.currentWave == 2 && read.waveCount == 4 && read.currentWaveEnded && read.currentWaveEndedMs == 4000 );
        ASSERT_TRUE( read.nodes.size() == state.nodes.size() );
        bool same = read.nodes.size() == state.nodes.size();
        for ( size_t i=0; same && i<read.nodes.size(); ++i )
            same = read.nodes[ i ] == state.nodes[ i ];
        ASSERT_TRUE( same );
        ASSERT_TRUE( 2 == read.GetFailureCount() && 1 == read.GetStateCount( FLEETNODESTATE_UNREACHABLE ) );

        // a node of a state that is display only, or none at all, is refused
        CORE::CDataNode badNode( "node", GUCEF_DATATYPE_OBJECT );
        badNode.SetAttribute( "machineId", "m" );
        badNode.SetAttribute( "state", "unreachable" );
        CFleetNodeOrderState node;
        ASSERT_FALSE( node.Deserialize( badNode, CORE::CDataNodeSerializableSettings() ) );
        badNode.SetAttribute( "state", "nonsense" );
        ASSERT_FALSE( node.Deserialize( badNode, CORE::CDataNodeSerializableSettings() ) );
        badNode.SetAttribute( "state", "prepared" );
        ASSERT_TRUE( node.Deserialize( badNode, CORE::CDataNodeSerializableSettings() ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformFleetModelTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Fleet model TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "FleetModel" );

    PerformSelectorTests();
    PerformNodeInfoTests();
    PerformOrderTests();
    PerformTypeAndCommandTests();
}

/*-------------------------------------------------------------------------*/
