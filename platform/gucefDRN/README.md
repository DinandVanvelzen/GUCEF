# gucefDRN

Data replication networking: nodes, sessions and links over pluggable channels, with authentication and encryption, replicated data grids and data streams, bulk file transfers, published tables, namespaces, ban lists, and lockstep: sessions whose members simulate the same thing from the same ordered commands.

## What it is for

Programs on different machines that share state. One member hosts a session, others join it. Members then share key-value grids, append to streams, send files and send messages. Examples: sensors that report readings to a collector, several people working on the same documents, players in a match.

The module runs inside your program on top of the other GUCEF libraries. There is no server product: a server is your program hosting a session.

## Features

- Sessions in client-server or peer-to-peer topology.
- Channels over UDP, TCP and WebSocket, and through a relay node. Plugins can add channel types.
- UDP and TCP over IPv4 and IPv6, each with a socket of its own. WebSocket is listened for on IPv4 only.
- Rate control on UDP: a link measures what the path carries, sends no faster, and shares the line with other traffic. Files give way to messages.
- Links are encrypted and authenticated by default (x25519, an AEAD cipher). Authentication by shared secret or token, or your own.
- Data grids with host, owner or vote authority, delta updates, reliable or unreliable.
- Data streams: ordered entries with a backlog limit and resume.
- Bulk transfers checked with SHA-256, resource transfers and namespace browsing.
- Lockstep sessions.

## Limits

- The rate is controlled per link. Several links on one line share it only as far as each of them notices the queue and the loss that the others make.
- The control reacts to a queue on the path. On paths whose delay jumps by itself every 50 to 200 ms, with little queue allowed (`latency`), a link uses only a small part of the rate.
- The receive limits of the peer bound the rate too: 64 MiB and 20000 messages per second by default. A sender stays a tenth below them.
- There is no NAT hole punching and no address discovery. A relay node can forward for nodes that cannot reach each other.
- The session host does not migrate. When it leaves, the session closes.
- There is no end-to-end encryption between members whose traffic passes through the host: the host reads it.
- An unreliable message has to fit in one datagram (1200 bytes by default, headers included). A message is at most 16 MiB by default.
- Both ends of a link need the same major protocol version and the same security policy.
- No outside security review has taken place.

## When not to use it

- You need to serve web browsers or other software over a standard protocol such as HTTP. The wire protocol is its own.
- You need direct connections through NAT without a relay.
- You need reviewed or certified cryptography.
- You do not want to use the GUCEF core libraries and their pulse (event loop) model.

## Example

One program that hosts a session, joins it and reads a shared grid. It needs the plugin `codecspluginMONOCYPHER` beside the program, and links with gucefDRN, gucefCORE and gucefMT. It returns 0 on success.

```cpp
#include "gucefCORE.h"
#include "gucefMT.h"
#include "gucefCORE_CPlatformNativeConsoleLogger.h"
#include "gucefDRN.h"

using namespace GUCEF;

static bool Pump( const DRN::CDRNSession& client, const DRN::CDRNDataGrid** replica )
{
    for ( int i=0; i<5000; ++i )
    {
        CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        MT::ThreadDelay( 1 );
        CORE::CVariant value;
        *replica = client.FindGrid( "readings" );
        if ( GUCEF_NULL != *replica && (*replica)->GetValue( "temperature", value ) )
            return true;
    }
    return false;
}

int main( void )
{
    CORE::CPlatformNativeConsoleLogger console;
    CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );
    DRN::CDRNGlobal::Instance();    // registers the module
    CORE::CCoreGlobal::Instance()->GetPluginControl().AddPluginFromDir( "$MODULEDIR$/codecspluginMONOCYPHER", "example", true );

    DRN::CDRNNode serverNode;
    DRN::CDRNNode clientNode;
    if ( !serverNode.Listen( DRN::CDRNEndpoint( "udp://127.0.0.1:27410" ) ) )
        return 1;

    DRN::CDRNSessionSettings settings;
    settings.sessionName = "plant";
    DRN::CDRNSession* server = serverNode.CreateSession();
    if ( !server->Host( settings ) )
        return 2;

    DRN::CDRNDataGridSettings gridSettings;
    gridSettings.name = "readings";
    gridSettings.reliable = true;
    server->CreateGrid( gridSettings )->SetValue( "temperature", (Int32) 21 );

    // the published endpoints carry the public key of the node: the client accepts no other
    DRN::CDRNSession* client = clientNode.CreateSession();
    if ( !client->Join( serverNode.GetPublishedEndpoints(), settings ) )
        return 3;
    client->Subscribe( "readings" );

    const DRN::CDRNDataGrid* replica = GUCEF_NULL;
    if ( !Pump( *client, &replica ) )
        return 4;

    CORE::CVariant value;
    replica->GetValue( "temperature", value );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "temperature is " << value.AsInt32() );
    return 21 == value.AsInt32() ? 0 : 5;
}
```

A real program does not loop like this: its main loop pulses the GUCEF pulse generator, and it reacts to events such as `CDRNSession::JoinedEvent`. Without an endpoint that carries the `key` parameter the client cannot tell the server from an impostor, see [Security](docs/Security.md).

## Documents

- [Guide](docs/Guide.md): which topology and data type to choose, settings, common mistakes.
- [Protocol](docs/Protocol.md): the wire protocol.
- [Security](docs/Security.md): what is protected, what is not, settings that weaken it.

## Main classes

`CDRNNode`, `CDRNSession`, `CDRNPeerLink`, `CDRNConnector`; `CDRNDataGrid`, `CDRNDataStream`; `CDRNBulkTransferManager`; `CDRNPublishedTable`; `CDRNLockstep`, `CIDRNLockstepClient`, `CDRNLockstepLog`; `CIDRNChannel`, `CIDRNAuthenticator`, `CDRNBanList`.

## Sessions

Who is a member of a session is for its sequencer to say, in both topologies: MEMBER_LIST, MEMBER_ADDED, MEMBER_REMOVED and CONNECT_TO count only over the link with it.

In a peer-to-peer session a new member links with every earlier one:

- **Proof:** the sequencer gives each pair a random ticket. The new member proves its peer id with it, bound to the link; nobody else gets the place, and a proven member replaces a link of its own that the other side still takes for alive. The member it links with proves itself the same way. Tickets are as secret as the links that carry them: use encryption.
- **Older nodes:** a member or sequencer that does not know tickets works as ever. Such a member is taken at its word when it is announced and has no link; the link it has is not replaced.
- **Lost links:** a link that fails or is lost is made again after `directLinkRetryMs`, twice as long after every failure up to `directLinkRetryMaxMs`. Meanwhile messages, grids and streams go through the sequencer.

With a leader election (`CDRNSessionSettings::leaderElection`) both ends always prove themselves. In a client-server session the members then have links that stand by: one packet a second, no data. In a session with more than `maxStandbyMembers` members that many of them, the leader included, are linked with everybody.

A member can hide its address from the others with `CDRNSessionSettings::relayOnly`: see [Security](docs/Security.md).

Tests: `gucefDRN_TestApp sessions standbylinks relayonly`.

## Lockstep

A session whose `CDRNSessionSettings::lockstep` is `enabled` keeps its members in step: every member runs the same deterministic simulation and only commands travel. It works in either topology. `CDRNSession::GetLockstep()` is the member's end of it:

1. The application implements `CIDRNLockstepClient`: begin a run, simulate a tick, hash, save and load the state.
2. The host enables lockstep in the settings of the session (config child `Lockstep`); a member that joins is told. Everyone calls `GetLockstep().Open()`; members with another `contentId` are refused. The member on the sequencer of the session is the host of the run and calls `Start()`.
3. Everyone calls `GetLockstep().Update()` once per frame or oftener, on the thread of the application's pulse generator. `IssueCommand()` sends a command, opaque bytes; all members get all commands with the same tick, in the same order.

- **Who takes part:** with `everyMember` (default) every member of the session has to: `Start()` is false while `GetPeersOutside()` names one, and a member that stays outside a started run for `joinTimeoutMs` is taken out of the session. Without it a session can have onlookers.
- **Turns:** a turn is a number of ticks. The host seals a turn when the input of every member is there. The input delay follows the latency, jitter and loss of the links and changes at the same turn everywhere.
- **Waiting:** `StalledEvent` names the members the run waits for. `Vote()`, `DropMember()` or `dropAfterMs` go on without them. A host that hears nobody of the run when `dropAfterMs` is over ends it (`DRN_LOCKSTEP_END_CUT_OFF`): it cannot tell whether the others are gone or it is cut off itself. With `continueAlone` it goes on alone.
- **Joining again:** `GetRejoinToken()` of a member, given to `Open()`, puts it back in its place, over a new session or the one it has: it gets the state of the host and catches up. The token is a secret; whoever has it can take the place.
- **Differences:** state hashes are compared every `hashIntervalTurns`. `DesyncEvent` tells the first turn that differs and the members, `GetMemberLog()` has the logs of all of them.
- **Replays:** `GetLog()` goes to a file and back; `CDRNLockstepLog::Replay()` runs it through a client and compares the hashes.
- **One run after the other:** `Close()` on every member, then `Open()` again on the same session, in any order.
- **Limits:** whatever is received is checked against the settings and the hard limits of `CDRNLockstepProtocol`. A member that breaks the protocol is dropped for the rest of the run. What a command means is for the simulation to check.
- **When the host goes:** the sequencer orders all commands, in a peer-to-peer mesh as well. Without `leaderElection` the run ends for everyone when it goes; the logs remain. With `leaderElection` the run goes on with the new leader of the session, in the same turn, and every command counts once:
  - No code of the application is involved; `GetHostMemberId()` tells who the host is.
  - Whoever is missing stays in the run until the members of the session decide. The run drops nobody for it: `Vote()` and `DropMember()` are refused for a missing member and `dropAfterMs` counts only while a member is heard. When the session goes on without it, all members drop it in one turn. When the members choose to end, the run ends with `DRN_LOCKSTEP_END_BY_VOTE`.
  - A member that comes back takes its place with the token it has, whoever is the host by then.
  - A host that is heard, but gives no turn and does not say whom it waits for during `leaderStallMs` (15000, 0 is never), is reported to the election.
  - The host of the run leaves it by handing over the leadership first: `Leave()` and `Close()` of the host end the run.

A simulation has to give the same result on every machine: no floating point that differs between compilers, no order that depends on addresses, no clock, no random numbers but those that are part of the state. `CSessionAgreement` of gucefDRNUTILS names what differs between members before a run starts; its digest can be the `contentId`.

Tests: `gucefDRN_TestApp lockstep lockstepnetwork lockstepsession lockstepcustody lockstepleaderchange lockstepsoak`; the last takes minutes (2 to 4 members, in one process and in processes of their own, over links with delay, jitter and loss).

## Timing and bandwidth

On UDP a link estimates the rate and the delay of the path from the acknowledgements and paces its packets to that rate. What it adds to the queue on the path is limited: 10 ms with the machinery `latency`, 25 ms with `balanced` (the default), 100 ms with `throughput`. Over TCP and WebSocket the transport controls the rate, and a link only keeps the queue in the transport short.

When more waits than can leave, messages of the link and the session go first, then application messages, RPC and reliable grid keys, then the other grid changes and streams, each with a share; files get what is left and a small share. Messages that are not files keep a least rate of 20000 bytes per second also where the measured rate is lower, unless more than a quarter of the packets is lost for 5 seconds. An unreliable message that cannot leave within 250 ms is dropped.

The limits of this:

- Beside senders that only react to loss, a link gets a share of the line, not always an equal one, and the delay is the one that the others make.
- On lane 0 messages keep their order, so one that waits behind a large backlog of that lane arrives after it.
- The controller `none` (`plan.values`, name `controller`) turns the control off. Such a link sends what it is given and overloads a path that carries less. Only use it where the application keeps to a rate.

See the [Guide](docs/Guide.md) for the machineries and the settings of a plan. What suits one application is wrong for another, so these are settings:

| Setting | Of | Default | What it does |
|---|---|---|---|
| `ackDelayMs` | `CDRNNodeSettings` | 2 | longest wait before an acknowledgement goes out on its own |
| `ackEveryPackets` | `CDRNNodeSettings` | 16 | acknowledge at once after this many packets, at most 32 towards a node of protocol 2.6 or older |
| `minRetransmitTimeoutMs` | `CDRNNodeSettings` | 50 | shortest time without an acknowledgement after which a link sends a probe with the messages that wait longest; it doubles, up to 500 ms, while nothing at all is acknowledged. The real time follows the round trip |
| `maxBytesPerTick` | `CDRNDataGridSettings` | 0, no limit | size of one pass over the changed keys, per subscriber. It spreads an update over ticks; it does not limit the bandwidth of the grid |
| `maxBytesPerSecond` | `CDRNDataGridSettings` | 0, no limit | what the deltas of a grid may use on average, per subscriber. Not announced: it holds for the member that sets it |
| `maxBytesPerSecondPerLink` | `CDRNSessionSettings` | 0, no limit | the same for all grids and streams on one link together |

- The first three count for datagram channels only, and are values of the plan of a link: a machinery or preset brings its own, a setting that differs from the default goes over them. A missing packet is reported at once, whatever they say.
- Changed keys that do not fit in a pass go in the next ticks, each key in its turn, with the value it has by then. Reliable and unreliable keys take turns when one kind does not fit.

Tests: `gucefDRN_TestApp wire links replication linkparts sender receiver transferpacing`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB.
- Used by: AssetStoreService, GUPPatchingService, Launcher, PatchSetGenerator, drnchannelpluginEOSP2P, gucefASSETSTORE, gucefDRNUTILS, gucefDRNUTILSGUI and 11 more; also test applications such as GUPPatchingService_TestApp, Launcher_TestApp, gucefASSETSTORE_TestApp.
