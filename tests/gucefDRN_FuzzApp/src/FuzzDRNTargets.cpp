/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
 *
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNTARGETS_H
#include "FuzzDRNTargets.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNTARGETS_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNTARGETS_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNWIRETARGET_H
#include "FuzzDRNWireTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNWIRETARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNWIRETARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNPACKETTARGET_H
#include "FuzzDRNPacketTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNPACKETTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNPACKETTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNACKRANGESTARGET_H
#include "FuzzDRNAckRangesTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNACKRANGESTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNACKRANGESTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNLINKTARGET_H
#include "FuzzDRNLinkTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNLINKTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNLINKTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNHANDSHAKETARGET_H
#include "FuzzDRNHandshakeTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNHANDSHAKETARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNHANDSHAKETARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNRELAYTARGET_H
#include "FuzzDRNRelayTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNRELAYTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNRELAYTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNPROBETARGET_H
#include "FuzzDRNProbeTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNPROBETARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNPROBETARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNRECORDTARGET_H
#include "FuzzDRNRecordTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNRECORDTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNRECORDTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNDOCUMENTTARGET_H
#include "FuzzDRNDocumentTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNDOCUMENTTARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNDOCUMENTTARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGETARGET_H
#include "FuzzDRNMessageTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGETARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGETARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNSAMPLES_H
#include "FuzzDRNSamples.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNSAMPLES_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNSAMPLES_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

namespace {

const SFuzzDRNMessageLine ReplicationLines[] =
{
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_ITEM_ANNOUNCE },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_ITEM_REMOVED },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_SUBSCRIBE },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_UNSUBSCRIBE },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_SNAPSHOT_BEGIN },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_SNAPSHOT_END },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_KEY_DEFINE },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_GRID_DELTA },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_GRID_ACK },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_GRID_PROPOSE },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_PROPOSE_RESULT },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_VOTE_START },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_VOTE_CAST },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_VOTE_END },
    { DRN::DRN_MSGCLASS_REPL, DRN::DRN_REPL_ITEM_LIST },
    { DRN::DRN_MSGCLASS_REPL, FuzzDRNAnyOpcode }
};

const SFuzzDRNMessageLine StreamLines[] =
{
    { DRN::DRN_MSGCLASS_STREAM, DRN::DRN_STREAM_ENTRIES },
    { DRN::DRN_MSGCLASS_STREAM, DRN::DRN_STREAM_CREDIT },
    { DRN::DRN_MSGCLASS_STREAM, FuzzDRNAnyOpcode }
};

const SFuzzDRNMessageLine BulkLines[] =
{
    { DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_OFFER },
    { DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_ACCEPT },
    { DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_CHUNK },
    { DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_DONE },
    { DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_CANCEL },
    { DRN::DRN_MSGCLASS_BULK, DRN::DRN_BULK_PROGRESS },
    { DRN::DRN_MSGCLASS_BULK, FuzzDRNAnyOpcode }
};

const SFuzzDRNMessageLine SessionLines[] =
{
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_JOIN },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_JOINED },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_LEAVE },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_MEMBER_ADDED },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_MEMBER_REMOVED },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_MEMBER_LIST },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_CONNECT_TO },
    { DRN::DRN_MSGCLASS_SESSION, FuzzDRNAnyOpcode },
    { DRN::DRN_MSGCLASS_APP, FuzzDRNAnyOpcode }
};

const SFuzzDRNMessageLine LeaderLines[] =
{
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_ROSTER },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_ROSTER_ACK },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_SUSPECT },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_VIEW },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_BALLOT },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_NUMBER },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_FETCH },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_AGGREGATE },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_CHECK },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_TAKEOVER },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_TAKEOVER_ACK },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_RESUME },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_HAND_OVER },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_FORWARDED },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_CONTACT },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_MEMBER_VOTE },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_MEMBER_VOTE_CAST },
    { DRN::DRN_MSGCLASS_SESSION, DRN::DRN_SESSION_FIGURES },
    { DRN::DRN_MSGCLASS_SESSION, FuzzDRNAnyOpcode }
};

const SFuzzDRNMessageLine AppLines[] =
{
    { DRN::DRN_MSGCLASS_APP, DRN::DRN_APP_MESSAGE },
    { DRN::DRN_MSGCLASS_APP, FuzzDRNAnyOpcode }
};

const SFuzzDRNMessageLine RpcLines[] =
{
    { DRN::DRN_MSGCLASS_RPC, DRN::DRN_RPC_OPCODE_OPEN },
    { DRN::DRN_MSGCLASS_RPC, DRN::DRN_RPC_OPCODE_FROM_ACCEPTOR },
    { DRN::DRN_MSGCLASS_RPC, FuzzDRNAnyOpcode }
};

const SFuzzDRNMessageLine ResourceLines[] =
{
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_OPEN },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_READ },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_CREDIT },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_CANCEL },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_CLOSE },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_INFO },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_DATA },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_READ_END },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_HELLO },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_SHARES },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_STAT },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_LIST },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_ANSWER },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_OPEN_ARCHIVE },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_CLOSE_ARCHIVE },
    { DRN::DRN_MSGCLASS_RESOURCE, DRN::DRN_RES_NS_MUTATION_FIRST },
    { DRN::DRN_MSGCLASS_RESOURCE, FuzzDRNAnyOpcode }
};

const SFuzzDRNMessageLine LockstepLines[] =
{
    { DRN::DRN_MSGCLASS_LOCKSTEP, DRN::DRN_LOCKSTEP_HELLO },
    { DRN::DRN_MSGCLASS_LOCKSTEP, DRN::DRN_LOCKSTEP_WELCOME },
    { DRN::DRN_MSGCLASS_LOCKSTEP, DRN::DRN_LOCKSTEP_REFUSED },
    { DRN::DRN_MSGCLASS_LOCKSTEP, DRN::DRN_LOCKSTEP_WANT_TURNS },
    { DRN::DRN_MSGCLASS_LOCKSTEP, DRN::DRN_LOCKSTEP_TURNS },
    { DRN::DRN_MSGCLASS_LOCKSTEP, FuzzDRNAnyOpcode }
};

const SFuzzDRNMessageLine LinkControlLines[] =
{
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_HELLO },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_CHALLENGE },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_AUTH },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_WELCOME },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_REFUSE },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_CLOSE },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_ECHO },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_FRAGMENT },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_PROBE },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_PROBE_REPLY },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_RELAY_PATHS },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_RELAY_ROUTE },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_ACK_RANGES },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_TOKEN },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_PATH_CHALLENGE },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_PATH_RESPONSE },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_CONNECTION },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_RECEIVE_ALLOWANCE },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_REPEAT },
    { DRN::DRN_MSGCLASS_LINK, DRN::DRN_LINK_ACK_WAIT },
    { DRN::DRN_MSGCLASS_LINK, FuzzDRNAnyOpcode }
};

static CFuzzDRNWireTarget g_wireTarget;
static CFuzzDRNPacketTarget g_packetTarget;
static CFuzzDRNAckRangesTarget g_ackrangesTarget;
static CFuzzDRNLinkTarget g_linkTarget;
static CFuzzDRNHandshakeTarget g_handshakeTarget;
static CFuzzDRNRelayTarget g_relayTarget;
static CFuzzDRNProbeTarget g_probeTarget;
static CFuzzDRNRecordTarget g_recordTarget;
static CFuzzDRNDocumentTarget g_documentTarget;

static CFuzzDRNMessageTarget g_replication( "replicator", "items, grids, votes and snapshots of the replicator",
    CFuzzDRNWorld::KIND_SESSION, ReplicationLines, sizeof( ReplicationLines ) / sizeof( ReplicationLines[ 0 ] ), GUCEF_NULL );

static CFuzzDRNMessageTarget g_stream( "stream", "replicated streams",
    CFuzzDRNWorld::KIND_SESSION, StreamLines, sizeof( StreamLines ) / sizeof( StreamLines[ 0 ] ), GUCEF_NULL );

static CFuzzDRNMessageTarget g_bulk( "bulk", "bulk transfers",
    CFuzzDRNWorld::KIND_SESSION, BulkLines, sizeof( BulkLines ) / sizeof( BulkLines[ 0 ] ), &CFuzzDRNSamples::AddBulk );

static CFuzzDRNMessageTarget g_session( "session", "session membership",
    CFuzzDRNWorld::KIND_SESSION, SessionLines, sizeof( SessionLines ) / sizeof( SessionLines[ 0 ] ), &CFuzzDRNSamples::AddSession );

static CFuzzDRNMessageTarget g_leader( "leader", "leader election, member votes and contact",
    CFuzzDRNWorld::KIND_ELECTION, LeaderLines, sizeof( LeaderLines ) / sizeof( LeaderLines[ 0 ] ), &CFuzzDRNSamples::AddLeader );

static CFuzzDRNMessageTarget g_app( "app", "application messages",
    CFuzzDRNWorld::KIND_SESSION, AppLines, sizeof( AppLines ) / sizeof( AppLines[ 0 ] ), GUCEF_NULL );

static CFuzzDRNMessageTarget g_rpc( "rpc", "RPC over a session",
    CFuzzDRNWorld::KIND_SESSION, RpcLines, sizeof( RpcLines ) / sizeof( RpcLines[ 0 ] ), GUCEF_NULL );

static CFuzzDRNMessageTarget g_resource( "resource", "resource transfers and namespace messages",
    CFuzzDRNWorld::KIND_SESSION, ResourceLines, sizeof( ResourceLines ) / sizeof( ResourceLines[ 0 ] ), &CFuzzDRNSamples::AddResource );

static CFuzzDRNMessageTarget g_lockstep( "lockstep", "lockstep",
    CFuzzDRNWorld::KIND_LOCKSTEP, LockstepLines, sizeof( LockstepLines ) / sizeof( LockstepLines[ 0 ] ), &CFuzzDRNSamples::AddLockstep );

static CFuzzDRNMessageTarget g_control( "control", "link control messages after authentication",
    CFuzzDRNWorld::KIND_SESSION, LinkControlLines, sizeof( LinkControlLines ) / sizeof( LinkControlLines[ 0 ] ), &CFuzzDRNSamples::AddLinkControl );

/** The table of the targets: a new target is a line here */
CFuzzDRNTarget* const Targets[] =
{
    &g_wireTarget,
    &g_packetTarget,
    &g_ackrangesTarget,
    &g_linkTarget,
    &g_handshakeTarget,
    &g_relayTarget,
    &g_probeTarget,
    &g_recordTarget,
    &g_documentTarget,
    &g_control,
    &g_replication,
    &g_stream,
    &g_bulk,
    &g_session,
    &g_leader,
    &g_app,
    &g_rpc,
    &g_resource,
    &g_lockstep
};

const UInt32 TargetCount = sizeof( Targets ) / sizeof( Targets[ 0 ] );

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

UInt32
CFuzzDRNTargets::GetCount( void )
{GUCEF_TRACE;

    return TargetCount;
}

/*-------------------------------------------------------------------------*/

CFuzzDRNTarget&
CFuzzDRNTargets::Get( UInt32 index )
{GUCEF_TRACE;

    return *Targets[ index % TargetCount ];
}

/*-------------------------------------------------------------------------*/

CFuzzDRNTarget*
CFuzzDRNTargets::Find( const CORE::CString& name )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TargetCount; ++i )
    {
        if ( name == Targets[ i ]->GetName() )
            return Targets[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNTargets::ReleaseAll( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<TargetCount; ++i )
        Targets[ i ]->Release();
}

}; /* namespace DRNFUZZ */
