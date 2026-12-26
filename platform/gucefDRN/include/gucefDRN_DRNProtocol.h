/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#define GUCEF_DRN_DRNPROTOCOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** First byte of every DRN packet whose body is plain */
static const UInt8 DRN_PROTOCOL_ID                  = 0xD1;

/** First byte of a packet whose body is encrypted (CDRNPacketProtection), one per key phase */
static const UInt8 DRN_PROTOCOL_ID_PROTECTED_0      = 0xD4;
static const UInt8 DRN_PROTOCOL_ID_PROTECTED_1      = 0xD5;

/**
 *  First byte of a packet whose body is clear and authenticated by the link's AEAD with an empty plaintext (the tag
 *  covers header and body), one per key phase; and of a packet of PUBLIC lane 3 messages without any protection,
 *  which has a sequence space of its own and never acknowledges anything
 */
static const UInt8 DRN_PROTOCOL_ID_MAC_0            = 0xD6;
static const UInt8 DRN_PROTOCOL_ID_MAC_1            = 0xD7;
static const UInt8 DRN_PROTOCOL_ID_PUBLIC_PLAIN     = 0xD8;

static const UInt8 DRN_PROTOCOL_VERSION_MAJOR       = 3;   /**< 3: little-endian fixed-width wire and packed grid encoding */
static const UInt8 DRN_PROTOCOL_VERSION_MINOR       = 7;   /**< 1: the RPC message class (DRN_MSGCLASS_RPC); 2: resource transfers (DRN_MSGCLASS_RESOURCE); 3: namespace operations of the resource class (DRN_RES_NS_*); 4: opening an archive file as a folder (DRN_RES_NS_OPEN_ARCHIVE, DRN_RES_NS_CLOSE_ARCHIVE); 5: lockstep sessions (DRN_MSGCLASS_LOCKSTEP, DRN_JOIN_FLAG_LOCKSTEP); 6: sessions that elect a leader (DRN_SESSION_ROSTER and up, DRN_JOIN_FLAG_LEADER_ELECTION), relay-only members, probes and relay routes (DRN_LINK_PROBE and up); 7: the features of a link (DRN_FEATURE_*) */

/** The first minor of protocol 2 whose nodes take DRN_MSGCLASS_RPC */
static const UInt8 DRN_PROTOCOL_MINOR_RPC           = 1;

/** The first minor of protocol 2 whose nodes take DRN_MSGCLASS_RESOURCE */
static const UInt8 DRN_PROTOCOL_MINOR_RESOURCE      = 2;

/** The first minor of protocol 2 whose nodes take the namespace opcodes (DRN_RES_NS_*) of DRN_MSGCLASS_RESOURCE */
static const UInt8 DRN_PROTOCOL_MINOR_NAMESPACE     = 3;

/** The first minor of protocol 2 whose nodes take DRN_RES_NS_OPEN_ARCHIVE and DRN_RES_NS_CLOSE_ARCHIVE */
static const UInt8 DRN_PROTOCOL_MINOR_OPEN_ARCHIVE  = 4;

/** The first minor of protocol 2 whose nodes take DRN_MSGCLASS_LOCKSTEP */
static const UInt8 DRN_PROTOCOL_MINOR_LOCKSTEP      = 5;

/**
 *  The first minor of protocol 2 whose nodes take the opcodes of DRN_MSGCLASS_SESSION from DRN_SESSION_ROSTER on, those of
 *  DRN_MSGCLASS_LINK from DRN_LINK_PROBE on, and the flags and fields of JOIN, JOINED and CONNECT_TO that came with them
 */
static const UInt8 DRN_PROTOCOL_MINOR_LEADER_ELECTION = 6;

/**
 *  The minor version from which on a node may announce the features below in HELLO (DRN_FEATURE_*) and understands the
 *  link opcodes from DRN_LINK_ACK_RANGES on that belong to a feature both sides announce
 */
static const UInt8 DRN_PROTOCOL_MINOR_LINK_FEATURES = 7;

/** Feature bits announced in HELLO, none are defined for protocol 2.0 */
static const UInt32 DRN_FEATURE_NONE                = 0;

/** What the two nodes of a link both have to announce before one of them uses it, from DRN_PROTOCOL_MINOR_LINK_FEATURES on. A link announces the first three */
static const UInt32 DRN_FEATURE_ACK_RANGES          = 0x00000001;   /**< DRN_LINK_ACK_RANGES, DRN_LINK_ACK_WAIT */
static const UInt32 DRN_FEATURE_GRID_RUNS           = 0x00000002;   /**< grid deltas with runs of keys and typed values (CDRNGridRunCodec) */
static const UInt32 DRN_FEATURE_COMMIT_NUMBERS      = 0x00000004;   /**< grid deltas that name the commit they belong to */
static const UInt32 DRN_FEATURE_CONNECTIONS         = 0x00000008;   /**< DRN_LINK_CONNECTION: more than one connection to a member */
static const UInt32 DRN_FEATURE_ORDERING_GROUPS     = 0x00000010;   /**< the lane of messages that are ordered per group (CDRNSendGroups) */
static const UInt32 DRN_FEATURE_DIRECT_PATH         = 0x00000020;   /**< the search for a direct path beside a relayed one (CDRNConnectivityChecker) */
static const UInt32 DRN_FEATURE_LINK_MOVE           = 0x00000040;   /**< DRN_LINK_TOKEN: a link survives a change of address (CDRNLinkMove) */
static const UInt32 DRN_FEATURE_NOT_VISIBLE         = 0x00000080;   /**< grid deltas that take a row out of the sight of a member (CIDRNRelevancePolicy) */
static const UInt32 DRN_FEATURE_DATAGRAM_SIZE       = 0x00000100;   /**< the search for a larger datagram (CDRNPathMtuSearch) */
static const UInt32 DRN_FEATURE_RECEIVE_ALLOWANCE   = 0x00000200;   /**< DRN_LINK_RECEIVE_ALLOWANCE */
static const UInt32 DRN_FEATURE_REPEAT              = 0x00000400;   /**< DRN_LINK_REPEAT */

/** What packet protection adds to a packet: the AEAD tag. Kept out of the datagram budget of every link */
static const UInt32 DRN_PACKET_PROTECTION_OVERHEAD  = 16;

/** Size of the policy hash in HELLO and CHALLENGE, of x25519 keys and of the transcript hash */
static const UInt32 DRN_HANDSHAKE_HASH_SIZE         = 32;
static const UInt32 DRN_HANDSHAKE_KEY_SIZE          = 32;

/** Number of packet sequences remembered for detecting duplicates */
static const UInt32 DRN_RECEIVE_WINDOW_SIZE         = 1024;

/**
 *  The window of a reliable lane on a datagram channel, a power of 2: a sender sends a message of the lane only while
 *  its lane sequence is less than this beyond the oldest message of the lane not acknowledged yet, and a receiver
 *  takes (holds back on lane 0, remembers on lane 1) every lane sequence less than this beyond the oldest one it has
 *  not received yet. A packet with a message beyond that is not taken and not acknowledged.
 */
static const UInt32 DRN_RELIABLE_LANE_WINDOW        = DRN_RECEIVE_WINDOW_SIZE;

/** The largest peer id in a realm of a relay service */
static const UInt32 MaxRelayPeerId                  = 0xFFFF;

/** Default budget of a packet on a datagram channel */
static const UInt32 DRN_DEFAULT_DATAGRAM_SIZE       = 1200;

/** Upper bound of the size of an encoded packet header */
static const UInt32 DRN_MAX_PACKET_HEADER_SIZE      = 1 + 5 + 10 + 5 + 4 + 10 + 10;

/** Upper bound of the size of an encoded message header (class, opcode, lane, lane sequence, length) */
static const UInt32 DRN_MAX_MESSAGE_HEADER_SIZE     = 1 + 5 + 1 + 5 + 5;

/** Largest packet a stream channel accepts */
static const UInt32 DRN_MAX_STREAM_PACKET_SIZE      = 16 * 1024 * 1024;

/** Size of the nonce of a CHALLENGE */
static const UInt32 DRN_CHALLENGE_NONCE_SIZE        = 32;

/**
 *  UDP stateless cookies: datagrams of the "udp" channel that are not DRN packets.
 *  HELLO_RETRY   := u8 0xD2, u8 version, u32 window, 16 bytes cookie            (listener to an unknown address)
 *  COOKIE_ECHO   := u8 0xD3, u8 version, u32 window, 16 bytes cookie, packet    (the connecting side, until answered)
 *  cookie = the first 16 bytes of HMAC-SHA256( listener secret, IPv4 address, port, window )
 */
static const UInt8 DRN_UDP_HELLO_RETRY              = 0xD2;
static const UInt8 DRN_UDP_COOKIE_ECHO              = 0xD3;
static const UInt8 DRN_UDP_COOKIE_VERSION           = 1;
static const UInt32 DRN_UDP_COOKIE_MAC_SIZE         = 16;
static const UInt32 DRN_UDP_COOKIE_SIZE             = 1 + 1 + 4 + DRN_UDP_COOKIE_MAC_SIZE;
static const UInt32 DRN_UDP_COOKIE_WINDOW_MS        = 10000;

/** Lane 0 messages a link holds back for later before it is operational */
static const UInt32 DRN_PREAUTH_HOLD_SLOTS          = 8;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How a packet is protected on a protected link, from strongest to weakest. A packet carries messages of one kind
 *  only; a message received has the kind of its packet (of the weakest of its fragments)
 */
enum TDRNPacketKind
{
    DRN_PACKETKIND_AEAD     = 0,    /**< encrypted and authenticated (0xD4 / 0xD5) */
    DRN_PACKETKIND_MAC      = 1,    /**< clear, authenticated (0xD6 / 0xD7) */
    DRN_PACKETKIND_PLAIN    = 2,    /**< clear, not authenticated, lane 3 only (0xD8) */

    DRN_PACKETKIND_COUNT    = 3
};

/** Delivery lanes of a link */
enum TDRNLane
{
    DRN_LANE_RELIABLE_ORDERED       = 0,    /**< every message, in order */
    DRN_LANE_RELIABLE_UNORDERED     = 1,    /**< every message, any order */
    DRN_LANE_UNRELIABLE_SEQUENCED   = 2,    /**< newest only, older ones are dropped */
    DRN_LANE_UNRELIABLE             = 3,    /**< as it comes */

    DRN_LANE_COUNT
};

inline bool DRNIsReliableLane( UInt8 lane ) { return lane <= DRN_LANE_RELIABLE_UNORDERED; }

/*-------------------------------------------------------------------------*/

/** Message classes */
enum TDRNMessageClass
{
    DRN_MSGCLASS_LINK       = 1,
    DRN_MSGCLASS_SESSION    = 2,
    DRN_MSGCLASS_REPL       = 3,
    DRN_MSGCLASS_STREAM     = 4,
    DRN_MSGCLASS_BULK       = 5,
    DRN_MSGCLASS_RELAY      = 6,
    DRN_MSGCLASS_APP        = 7,
    DRN_MSGCLASS_RPC        = 8,    /**< frames of the GUCEF RPC protocol (CDRNRpcSessionComponent), protocol 2.1 */
    DRN_MSGCLASS_RESOURCE   = 9,    /**< resource transfers (CDRNResourceSessionComponent), protocol 2.2 */
    DRN_MSGCLASS_LOCKSTEP   = 10,   /**< who is part of a lockstep run (CDRNLockstep), protocol 2.5; the run itself goes over streams */

    DRN_MSGCLASS_COUNT
};

/*-------------------------------------------------------------------------*/

enum TDRNLinkOpcode
{
    DRN_LINK_HELLO          = 1,    /**< { u8 major, u8 minor, varint features, string nodeId, string service, varint linkEpoch, bytes policyHash, bytes ephemeralKey, varint count, string cipher* } */
    DRN_LINK_CHALLENGE      = 2,    /**< { bytes nonce, string nodeId, u8 minor, string authMethod, bytes policyHash, bytes ephemeralKey, bytes staticKey, string cipher, varint features (both sides minor 7) } */
    DRN_LINK_AUTH           = 3,    /**< { string method, bytes proof }, encrypted when the handshake agreed on a cipher */
    DRN_LINK_WELCOME        = 4,    /**< { varint linkId, varint linkEpoch }, encrypted when the handshake agreed on a cipher */
    DRN_LINK_REFUSE         = 5,    /**< { varint reason, string text } */
    DRN_LINK_CLOSE          = 6,    /**< { varint reason, string text } */
    DRN_LINK_ECHO           = 7,    /**< empty, keeps the header (acks, times) flowing */
    DRN_LINK_FRAGMENT       = 8,    /**< { varint group, varint index, varint count, varint totalSize, u8 class, varint opcode, bytes } */
    DRN_LINK_PROBE          = 9,    /**< { 8 random bytes }: to be returned at once (protocol 2.6) */
    DRN_LINK_PROBE_REPLY    = 10,   /**< { the 8 bytes of the PROBE } */
    DRN_LINK_RELAY_PATHS    = 11,   /**< for the channel (CIDRNChannel::OnPeerMessage()): the relays the sender is bound at, CDRNRelayPathInfo */
    DRN_LINK_RELAY_ROUTE    = 12,   /**< for the channel: { varint number, string relayKey, string address, string realm }, from the end that made the link */

    // each of those below needs its feature bit; links use DRN_LINK_ACK_RANGES and DRN_LINK_ACK_WAIT, none of the others

    DRN_LINK_ACK_RANGES         = 13,   /**< { ranges as CDRNAckRanges writes them }, DRN_FEATURE_ACK_RANGES */
    DRN_LINK_TOKEN              = 14,   /**< { 8 bytes token for the next change of address }, encrypted, DRN_FEATURE_LINK_MOVE */
    DRN_LINK_PATH_CHALLENGE     = 15,   /**< { 8 bytes }, DRN_FEATURE_LINK_MOVE */
    DRN_LINK_PATH_RESPONSE      = 16,   /**< { the 8 bytes of the challenge }, DRN_FEATURE_LINK_MOVE */
    DRN_LINK_CONNECTION         = 17,   /**< { string name of the connection, bytes proof of the member }, DRN_FEATURE_CONNECTIONS */
    DRN_LINK_RECEIVE_ALLOWANCE  = 18,   /**< { varint bytes per second the peer may send, 0 = no limit }, DRN_FEATURE_RECEIVE_ALLOWANCE */
    DRN_LINK_REPEAT             = 19,   /**< { varint packetSequence, u8 index, u8 lane, u8 class, varint opcode, bytes }, DRN_FEATURE_REPEAT */
    DRN_LINK_ACK_WAIT           = 20    /**< { varint microseconds }: the longest wait before the sender of it acknowledges, DRN_FEATURE_ACK_RANGES */
};

/*-------------------------------------------------------------------------*/

enum TDRNSessionOpcode
{
    DRN_SESSION_JOIN            = 1,    /**< { string session, varint peerId (0 = new member), varint flags, string nodeId, string endpoints, bytes proof (only with a ticket for the member linked to, see DRN_JOIN_FLAG_MESH_PROOF) } */
    DRN_SESSION_JOINED          = 2,    /**< { varint result, string reason, varint peerId, varint flags, u8 topology, varint sequencerPeerId, varint sessionEpoch, bytes proof or ticket (protocol 2.6, not always: DRN_JOIN_FLAG_MESH: the proof of the accepting member; else of a session with a leader election: the ticket between the host and the new member) } */
    DRN_SESSION_LEAVE           = 3,    /**< { varint peerId, varint reason } */
    DRN_SESSION_MEMBER_ADDED    = 4,    /**< { varint peerId, string nodeId, string endpoints, bytes ticket (only when the member will prove itself with it) } */
    DRN_SESSION_MEMBER_REMOVED  = 5,    /**< { varint peerId, varint reason } */
    DRN_SESSION_MEMBER_LIST     = 6,    /**< { varint count, ( varint peerId, string nodeId, string endpoints )* } */
    DRN_SESSION_CONNECT_TO      = 7,    /**< { varint peerId, string endpoints, bytes ticket (only to a member that said DRN_JOIN_FLAG_MESH_PROOF), varint flags (DRN_CONNECT_TO_FLAG_*, only when there are any, after a ticket that can be empty) } */

    // sessions with a leader election, protocol 2.6, lane 0. The parts of the session handle them (CIDRNSessionPart);
    // the content of each is the class named. Those of 10 to 20 start with the term and the roster version
    DRN_SESSION_ROSTER              = 8,    /**< leader to all: CDRNLeaderRoster */
    DRN_SESSION_ROSTER_ACK          = 9,    /**< { varint term, varint version } */
    DRN_SESSION_SUSPECT             = 10,   /**< CDRNLeaderSuspicion */
    DRN_SESSION_VIEW                = 11,   /**< CDRNLeaderView */
    DRN_SESSION_BALLOT              = 12,   /**< CDRNLeaderBallot */
    DRN_SESSION_NUMBER              = 13,   /**< CDRNLeaderNumber */
    DRN_SESSION_FETCH               = 14,   /**< CDRNLeaderFetch */
    DRN_SESSION_AGGREGATE           = 15,   /**< CDRNLeaderAggregate */
    DRN_SESSION_CHECK               = 16,   /**< CDRNLeaderCheck */
    DRN_SESSION_TAKEOVER            = 17,   /**< winner to all: CDRNLeaderTakeOver */
    DRN_SESSION_TAKEOVER_ACK        = 18,   /**< CDRNLeaderTakeOverAck */
    DRN_SESSION_RESUME              = 19,   /**< new leader to all: { varint term, varint version, CDRNLeaderRoster, varint sessionTime, varint count, CDRNLeadershipBlock* } */
    DRN_SESSION_HAND_OVER           = 20,   /**< leader to all: { varint term, varint version, CDRNLeaderRoster, varint count, CDRNLeadershipBlock* } */
    DRN_SESSION_FORWARDED           = 21,   /**< a message for a member the sender has no link with, passed on by one hop: { varint origin, varint target, u32 run (random, of the origin's session), varint number, varint opcode, bytes payload } */
    DRN_SESSION_CONTACT             = 22,   /**< CDRNMemberContact */
    DRN_SESSION_MEMBER_VOTE         = 23,   /**< { u8 0, CDRNMemberVoteInfo } or { u8 1, CDRNMemberVoteResult }; a result that is not decided: the leader ends the question */
    DRN_SESSION_MEMBER_VOTE_CAST    = 24,   /**< CDRNMemberVoteCast; choice 0xFFFFFFFF: the sender holds no result of the question */
    DRN_SESSION_FIGURES             = 25    /**< CDRNLeaderFigures */
};

/*-------------------------------------------------------------------------*/

enum TDRNReplOpcode
{
    DRN_REPL_ITEM_ANNOUNCE      = 1,
    DRN_REPL_ITEM_REMOVED       = 2,
    DRN_REPL_SUBSCRIBE          = 3,
    DRN_REPL_UNSUBSCRIBE        = 4,
    DRN_REPL_SNAPSHOT_BEGIN     = 5,
    DRN_REPL_SNAPSHOT_END       = 6,
    DRN_REPL_KEY_DEFINE         = 7,
    DRN_REPL_GRID_DELTA         = 8,
    DRN_REPL_GRID_ACK           = 9,
    DRN_REPL_GRID_PROPOSE       = 10,
    DRN_REPL_PROPOSE_RESULT     = 11,
    DRN_REPL_VOTE_START         = 12,
    DRN_REPL_VOTE_CAST          = 13,
    DRN_REPL_VOTE_END           = 14,

    /**
     *  Only sent in sessions with a leader election: every item the sender has, for its own ones (a member) or all of
     *  the session (the host). In parts: { own peer id, 0, the item the part begins after, whether it is the last part,
     *  count, { owner peer id, item id } in ascending order }
     */
    DRN_REPL_ITEM_LIST          = 15
};

/*-------------------------------------------------------------------------*/

enum TDRNStreamOpcode
{
    DRN_STREAM_ENTRIES          = 1,
    DRN_STREAM_CREDIT           = 2
};

/*-------------------------------------------------------------------------*/

enum TDRNBulkOpcode
{
    DRN_BULK_OFFER              = 1,
    DRN_BULK_ACCEPT             = 2,
    DRN_BULK_CHUNK              = 3,
    DRN_BULK_DONE               = 4,
    DRN_BULK_CANCEL             = 5,

    /** The receiver has everything before an offset: { offset } */
    DRN_BULK_PROGRESS           = 6
};

/*-------------------------------------------------------------------------*/

enum TDRNRelayOpcode
{
    DRN_RELAY_BIND              = 1,
    DRN_RELAY_FORWARD           = 2,
    DRN_RELAY_UNBIND            = 3
};

/*-------------------------------------------------------------------------*/

enum TDRNAppOpcode
{
    DRN_APP_MESSAGE             = 1     /**< { varint fromPeer, varint toPeer, u8 flags, bytes } */
};

/** Flags of an APP message */
static const UInt8 DRN_APP_FLAG_FORWARD = 0x01;   /**< the receiving sequencer passes the message on to its addressee(s) */
static const UInt8 DRN_APP_FLAG_TO_ALL  = 0x02;   /**< sent to all members, routed to this one member through the sequencer */

/*-------------------------------------------------------------------------*/

/** Lockstep messages (DRN_MSGCLASS_LOCKSTEP, lane 0, between a member and the sequencer) */
enum TDRNLockstepOpcode
{
    DRN_LOCKSTEP_HELLO          = 1,    /**< member to sequencer: { varint version, varint turnItemId (the turn stream of the run), string contentId, string name, bytes rejoinToken } */
    DRN_LOCKSTEP_WELCOME        = 2,    /**< sequencer to member: { varint turnItemId, varint memberId, bytes rejoinToken, settings } */
    DRN_LOCKSTEP_REFUSED        = 3,    /**< sequencer to member: { varint turnItemId, u8 code (TDRNLockstepRefusal), string text } */
    DRN_LOCKSTEP_WANT_TURNS     = 4,    /**< new host to a member that is further: { varint firstTurn } */
    DRN_LOCKSTEP_TURNS          = 5     /**< its answer: { varint count, count times bytes turn } */
};

/*-------------------------------------------------------------------------*/

/**
 *  RPC messages (DRN_MSGCLASS_RPC, lane 0, direct links only). The opcode names the RPC channel between the two
 *  members: ( channel << 1 ) | DRN_RPC_OPCODE_FROM_ACCEPTOR, the channel number given by the member that opened it
 *  (from 1). The payload is one RPC frame, unchanged; an empty payload closes the channel. Opcode DRN_RPC_OPCODE_OPEN
 *  opens a channel: { varint channel }, sent by the member that opens it before its first frame; the receiver's
 *  listener accepts it or closes it.
 */
static const UInt32 DRN_RPC_OPCODE_OPEN             = 0x00;   /**< { varint channel }: the sender opened the channel */
static const UInt32 DRN_RPC_OPCODE_FROM_ACCEPTOR    = 0x01;   /**< sent by the member that did not open the channel */

inline UInt32 DRNRpcOpcode( UInt32 channel, bool fromAcceptor ) { return ( channel << 1 ) | ( fromAcceptor ? DRN_RPC_OPCODE_FROM_ACCEPTOR : 0 ); }
inline UInt32 DRNRpcChannel( UInt32 opcode ) { return opcode >> 1; }
inline bool DRNRpcIsFromAcceptor( UInt32 opcode ) { return 0 != ( opcode & DRN_RPC_OPCODE_FROM_ACCEPTOR ); }

/*-------------------------------------------------------------------------*/

/**
 *  Resource transfer messages (DRN_MSGCLASS_RESOURCE, direct links only). R is the requesting member, S the serving one.
 *  Handles are chosen by R, unique per link; read ids per handle. Credit is counted in chunks of DRN_RESOURCE_CHUNK_SIZE.
 */
enum TDRNResourceOpcode
{
    DRN_RES_OPEN                = 1,    /**< R to S, lane 0: { varint handle, string provider, string name, varint flags, string expectedRevision } */
    DRN_RES_READ                = 2,    /**< R to S, lane 0: { varint handle, varint readId, varint64 firstChunk, varint64 chunkCount, varint credit } */
    DRN_RES_CREDIT              = 3,    /**< R to S, lane 0: { varint handle, varint readId, varint chunks } */
    DRN_RES_CANCEL              = 4,    /**< R to S, lane 0: { varint handle, varint readId } */
    DRN_RES_CLOSE               = 5,    /**< R to S, lane 0: { varint handle } */
    DRN_RES_INFO                = 6,    /**< S to R, lane 0: { varint handle, varint status, string message [, varint64 size, varint64 modifiedUtcMs, string revision, varint chunkSize, u8 digestFlags, bytes32 sha256?, bytes32 treeRoot?] } */
    DRN_RES_DATA                = 7,    /**< S to R, lane 1: { varint handle, varint readId, varint64 chunk, u8 pathLength, bytes32 path*, bytes data } */
    DRN_RES_READ_END            = 8     /**< S to R, lane 0: { varint handle, varint readId, varint status, string message }: a read that failed */
};

/**
 *  Namespace messages of DRN_MSGCLASS_RESOURCE (protocol 2.3): browsing what a provider shares (shares, stat, list)
 *  without opening anything. R is the requesting member, S the serving one; every message is on lane 0 and every
 *  request carries a varint requestId chosen by R, unique per member and run, which the answer repeats.
 *
 *  The numbers 16 to 63 belong to the namespace operations: 16 to 23 requests that read, 24 to 31 their answers, 32 to 47
 *  requests that change (reserved, a serving side answers them READ_ONLY), 48 and 49 open and close an archive file as a
 *  folder (protocol 2.4), 50 to 63 for later (watches, versions).
 */
enum TDRNResourceNamespaceOpcode
{
    DRN_RES_NS_HELLO            = 16,   /**< R to S: { varint requestId, varint maxVersion, varint clientCaps } */
    DRN_RES_NS_SHARES           = 17,   /**< R to S: { varint requestId } */
    DRN_RES_NS_STAT             = 18,   /**< R to S: { varint requestId, string share, varint count, ( string path, string ifRevisionNot )* count } */
    DRN_RES_NS_LIST             = 19,   /**< R to S: { varint requestId, string share, string dir, bytes cursor, varint maxEntries, string ifRevisionNot } */
    DRN_RES_NS_ANSWER           = 24,   /**< S to R: { varint requestId, varint kind (the opcode answered), varint status, string message, body of the kind (status OK, for LIST also UNCHANGED) } */

    DRN_RES_NS_MUTATION_FIRST   = 32,   /**< first opcode of the range reserved for requests that change a share (create, write, delete, rename, make directory) */
    DRN_RES_NS_MUTATION_LAST    = 47,
    DRN_RES_NS_OPEN_ARCHIVE     = 48,   /**< R to S (protocol 2.4): { varint requestId, string share, string path, string expectedRevision }: opens the archive file as a folder, answered with the updated entry of the file; not a change of the share, allowed on read-only shares */
    DRN_RES_NS_CLOSE_ARCHIVE    = 49,   /**< R to S (protocol 2.4): { varint requestId, string share, string path }: gives up the lease on an opened archive file, answered with the updated entry of the file */
    DRN_RES_NS_RESERVED_FIRST   = 50,   /**< reserved: watch, unwatch, changes, list versions */
    DRN_RES_NS_RESERVED_LAST    = 63
};

/** The version of the namespace protocol this build speaks, negotiated in NS_HELLO (the lower of both sides) */
static const UInt32 DRN_NS_VERSION                  = 1;

/**
 *  Capabilities of a share (CIDRNResourceProvider::GetNamespaceCapabilities(), per share in the SHARES answer) and of a
 *  serving side (NS_HELLO answer). A requester asks only for what a share advertises.
 */
static const UInt32 DRN_NS_CAP_READ                 = 0x0001;   /**< resources can be opened by name (OPEN) */
static const UInt32 DRN_NS_CAP_LIST                 = 0x0002;
static const UInt32 DRN_NS_CAP_STAT                 = 0x0004;
static const UInt32 DRN_NS_CAP_WATCH                = 0x0008;   /**< reserved: changes are pushed */
static const UInt32 DRN_NS_CAP_VERSIONS             = 0x0010;   /**< reserved: older revisions are kept and can be read */
static const UInt32 DRN_NS_CAP_OPEN_ARCHIVE         = 0x0020;   /**< archive files can be opened as folders in place (DRN_RES_NS_OPEN_ARCHIVE, DRN_RES_NS_CLOSE_ARCHIVE); in NS_HELLO: the node implements it, per share: the share can */
static const UInt32 DRN_NS_CAP_WRITE                = 0x0100;   /**< reserved */
static const UInt32 DRN_NS_CAP_CREATE               = 0x0200;   /**< reserved */
static const UInt32 DRN_NS_CAP_DELETE               = 0x0400;   /**< reserved */
static const UInt32 DRN_NS_CAP_RENAME               = 0x0800;   /**< reserved */
static const UInt32 DRN_NS_CAP_MKDIR                = 0x1000;   /**< reserved */

/** Flags of a share in the SHARES answer */
static const UInt32 DRN_NS_SHAREFLAG_READ_ONLY      = 0x01;     /**< nothing can be changed through the share (always set in this version) */
static const UInt32 DRN_NS_SHAREFLAG_WEAK_REVISION  = 0x02;     /**< the share has no modification times: a revision is "<size>-0", a change of content at the same size goes unnoticed */

/** What a namespace entry is */
enum TDRNNamespaceEntryKind
{
    DRN_NS_KIND_FILE        = 1,
    DRN_NS_KIND_DIRECTORY   = 2
};

/** Flags of an entry in a STAT or LIST answer */
static const UInt32 DRN_NS_ENTRYFLAG_SHA256         = 0x01;     /**< the provider knows the SHA-256 of the file: it follows the revision */
static const UInt32 DRN_NS_ENTRYFLAG_READ_ONLY      = 0x02;     /**< the entry itself is marked read-only */
static const UInt32 DRN_NS_ENTRYFLAG_HIDDEN         = 0x04;     /**< the file system marks the entry hidden */
static const UInt32 DRN_NS_ENTRYFLAG_WEAK_REVISION  = 0x08;     /**< the revision of the entry holds no modification time */
static const UInt32 DRN_NS_ENTRYFLAG_SUB_ARCHIVE    = 0x10;     /**< the serving side can open this file as a folder (a file that is also a directory once it is opened) */
static const UInt32 DRN_NS_ENTRYFLAG_SUB_ARCHIVE_OPEN = 0x20;   /**< the file is open as a folder now: a listing of its path lists the content of the archive and STAT of paths below it succeeds; always together with SUB_ARCHIVE */

/** Flags of OPEN */
static const UInt32 DRN_RES_OPEN_FLAG_TREE      = 0x01;     /**< the requester wants the hash tree root in INFO and an audit path with every chunk */

/** Digest flags of INFO */
static const UInt8 DRN_RES_DIGEST_SHA256        = 0x01;     /**< the SHA-256 of the whole resource follows */
static const UInt8 DRN_RES_DIGEST_TREE          = 0x02;     /**< the root of the hash tree follows, chunks carry audit paths */

/** The unit of transfer, verification and resume bookkeeping */
static const UInt32 DRN_RESOURCE_CHUNK_SIZE     = 64 * 1024;

/** Statuses of resource transfers, on the wire as a varint. Values are never reused */
enum TDRNResourceStatus
{
    DRN_RESSTATUS_OK                = 0,
    DRN_RESSTATUS_NOT_FOUND         = 1,    /**< no such resource, or one the provider does not expose */
    DRN_RESSTATUS_FORBIDDEN         = 2,    /**< the member may not read from the provider */
    DRN_RESSTATUS_INVALID_NAME      = 3,    /**< the name is not a safe relative name */
    DRN_RESSTATUS_NO_SUCH_PROVIDER  = 4,
    DRN_RESSTATUS_BUSY              = 5,    /**< a limit of the serving side, try again later */
    DRN_RESSTATUS_CHANGED           = 6,    /**< the resource is not the revision that was expected or opened */
    DRN_RESSTATUS_OUT_OF_RANGE      = 7,
    DRN_RESSTATUS_IO_ERROR          = 8,    /**< the serving side could not read */
    DRN_RESSTATUS_DIGEST_MISMATCH   = 9,    /**< what arrived does not match its digest */
    DRN_RESSTATUS_CANCELLED         = 10,
    DRN_RESSTATUS_LINK_LOST         = 11,   /**< the member left, the link or the session closed */
    DRN_RESSTATUS_UNSUPPORTED       = 12,   /**< the member's node does not take resource transfers (protocol below 2.2) */
    DRN_RESSTATUS_INSECURE_LINK     = 13,   /**< the link has no packet protection and the settings require it */
    DRN_RESSTATUS_TIMEOUT           = 14,
    DRN_RESSTATUS_LOCAL_IO_ERROR    = 15,   /**< this side could not write or read its target */
    DRN_RESSTATUS_PROTOCOL_ERROR    = 16,
    DRN_RESSTATUS_TOO_LARGE         = 17,   /**< the resource does not fit the target */
    DRN_RESSTATUS_CLOSED            = 18,   /**< the handle or read is not open (any more) */
    DRN_RESSTATUS_NO_TREE           = 19,   /**< verification by hash tree was required, the serving side has none */

    // namespace operations (protocol 2.3)
    DRN_RESSTATUS_UNCHANGED         = 20,   /**< the revision the requester holds (ifRevisionNot) is the current one: no entries follow */
    DRN_RESSTATUS_CURSOR_EXPIRED    = 21,   /**< the listing cursor is unknown, expired or not the next one: list again from the start */
    DRN_RESSTATUS_NOT_A_DIRECTORY   = 22,   /**< a listing of a file */

    // reserved for writes, nothing produces them yet except READ_ONLY (a request that changes a share)
    DRN_RESSTATUS_READ_ONLY         = 23,   /**< the share cannot be changed */
    DRN_RESSTATUS_CONFLICT          = 24,   /**< reserved: a change against a revision that moved on */
    DRN_RESSTATUS_ALREADY_EXISTS    = 25,   /**< reserved */
    DRN_RESSTATUS_NOT_EMPTY         = 26,   /**< reserved */
    DRN_RESSTATUS_NO_SPACE          = 27,   /**< reserved */

    // opening an archive file as a folder (protocol 2.4)
    DRN_RESSTATUS_NOT_AN_ARCHIVE    = 28,   /**< no archive type of the serving side claims the file */
    DRN_RESSTATUS_ARCHIVE_DAMAGED   = 29,   /**< an archive type claims the file but could not load it */
    DRN_RESSTATUS_LIMIT_REACHED     = 30,   /**< the serving side has as many archives open as it allows and cannot close one to make room: try again later */

    DRN_RESSTATUS_COUNT
};

/*-------------------------------------------------------------------------*/

/** Why a handshake was refused or a link was closed, as carried by REFUSE and CLOSE */
enum TDRNLinkReason
{
    DRN_LINKREASON_NONE                 = 0,
    DRN_LINKREASON_CLOSED_BY_APP        = 1,    /**< the application closed the link */
    DRN_LINKREASON_PROTOCOL_VERSION     = 2,    /**< a different major protocol version */
    DRN_LINKREASON_SERVICE_MISMATCH     = 3,    /**< a different service name */
    DRN_LINKREASON_AUTH_METHOD          = 4,    /**< a different authentication method */
    DRN_LINKREASON_AUTH_FAILED          = 5,    /**< the proof was not accepted */
    DRN_LINKREASON_HANDSHAKE_TIMEOUT    = 6,    /**< a handshake step did not complete in time */
    DRN_LINKREASON_LINK_TIMEOUT         = 7,    /**< nothing was received for too long */
    DRN_LINKREASON_CHANNEL_LOST         = 8,    /**< the channel was disconnected */
    DRN_LINKREASON_CHANNEL_ERROR        = 9,    /**< the channel reported an error */
    DRN_LINKREASON_PROTOCOL_ERROR       = 10,   /**< a malformed or unexpected packet */
    DRN_LINKREASON_REMOTE_CLOSED        = 11,   /**< the peer sent CLOSE */
    DRN_LINKREASON_REFUSED_BY_PEER      = 12,   /**< the peer sent REFUSE */
    DRN_LINKREASON_SHUTDOWN             = 13,   /**< the node is shutting down */
    DRN_LINKREASON_CONNECT_FAILED       = 14,   /**< the channel could not connect */
    DRN_LINKREASON_LIMIT_EXCEEDED       = 15,   /**< the peer went over a limit of the security policy */
    DRN_LINKREASON_BANNED               = 16,   /**< the peer is on the ban list */
    DRN_LINKREASON_POLICY               = 17,   /**< the security policy does not allow it */
    DRN_LINKREASON_LOCAL_ERROR          = 18,   /**< this side cannot continue safely, for example without randomness */
    DRN_LINKREASON_KEY_MISMATCH         = 19    /**< the peer's key is not the one pinned, or it cannot prove its key */
};

/*-------------------------------------------------------------------------*/

/** Session topologies */
enum TDRNTopology
{
    DRN_TOPOLOGY_CLIENT_SERVER  = 0,
    DRN_TOPOLOGY_PEER_TO_PEER   = 1
};

/** Result codes of JOINED */
enum TDRNJoinResult
{
    DRN_JOIN_OK                 = 0,
    DRN_JOIN_NO_SUCH_SESSION    = 1,
    DRN_JOIN_SESSION_FULL       = 2,
    DRN_JOIN_DENIED             = 3,
    DRN_JOIN_NOT_HOSTING        = 4,
    DRN_JOIN_RELAY_ONLY_REFUSED = 5     /**< the session takes no members with DRN_JOIN_FLAG_RELAY_ONLY; sent to such a one only */
};

/** Flags of JOIN / JOINED */
static const UInt32 DRN_JOIN_FLAG_MESH = 0x01;    /**< peer to peer: a member links to another member */
static const UInt32 DRN_JOIN_FLAG_LOCKSTEP = 0x02; /**< JOINED of the host: the session is a lockstep session (CDRNSessionSettings::lockstep), protocol 2.5 */
/**
 *  JOIN of a new member to the host: it can prove its peer id to the members it links with. The host then gives both
 *  members of such a pair the same random ticket, with CONNECT_TO and MEMBER_ADDED. The proof in the mesh JOIN is
 *  HKDF-SHA256( salt = transcript hash of the link, key = ticket, info = "DRN mesh join" ): it holds for that link only
 */
static const UInt32 DRN_JOIN_FLAG_MESH_PROOF = 0x08;
/** JOIN: the node can take part in the election of a leader; JOINED of the host: the session has one. Links of protocol 2.6 only, as the flags below */
static const UInt32 DRN_JOIN_FLAG_LEADER_ELECTION = 0x04;
static const UInt32 DRN_JOIN_FLAG_RELAY_ONLY = 0x10;    /**< JOIN: the member links through relays only (CDRNSessionSettings::relayOnly) */
static const UInt32 DRN_JOIN_FLAG_NOT_ELIGIBLE = 0x20;  /**< JOIN: the member does not become leader (CDRNLeaderElectionSettings::eligible) */
static const UInt32 DRN_JOIN_FLAG_NO_VOTE = 0x40;       /**< JOIN: the member has no vote in member votes (CDRNLeaderElectionSettings::hasMemberVote) */

/** Flags of CONNECT_TO */
static const UInt32 DRN_CONNECT_TO_FLAG_STANDBY = 0x01; /**< CLIENT_SERVER with a leader election: the link carries no data while there is a leader */

static const UInt32 DRN_MESH_TICKET_SIZE = 32;  /**< bytes of a ticket, and of a proof */

/** Members are kept in tables with the peer id as index: a higher one is not accepted from anybody */
static const UInt32 DRN_MAX_PEER_ID = 0xFFFF;

/** Reasons a member left */
enum TDRNLeaveReason
{
    DRN_LEAVE_LEFT              = 0,    /**< the member left */
    DRN_LEAVE_LINK_LOST         = 1,    /**< the link to the member went down */
    DRN_LEAVE_SESSION_CLOSED    = 2,    /**< the host / sequencer ended the session */
    DRN_LEAVE_BY_VOTE           = 3,    /**< the members decided it: the session ended (CDRNSession::GetCloseText() has the name of the choice), or it goes on without the member */
    DRN_LEAVE_FOR_OTHER_SIDE    = 4     /**< the session ends at this node, which joins the side that stays (CDRNSession::OtherSideStaysEvent) */
};

/*-------------------------------------------------------------------------*/

/** What a member says of an aggregate, in CHECK. Codes 1 and 4 everybody can verify */
enum TDRNLeaderCheckCode
{
    DRN_LEADERCHECK_AGREES          = 0,
    DRN_LEADERCHECK_WRONG_RESULT    = 1,    /**< the counts or the winner do not follow from the set */
    DRN_LEADERCHECK_OWN_CHANGED     = 2,    /**< the own list or number is changed */
    DRN_LEADERCHECK_OTHER_CHANGED   = 3,    /**< a list or number differs from the one received directly */
    DRN_LEADERCHECK_BAD_COMMITMENT  = 4,    /**< a number does not fit its commitment */
    DRN_LEADERCHECK_LEFT_OUT        = 5     /**< a participant that should be in the set is not */
};

/** Limits of what a member takes from another one in a session with a leader election */
static const UInt32 DRN_MAX_ROSTER_MEMBERS          = 1024;
static const UInt32 DRN_MAX_LEADERSHIP_USERS        = 32;
static const UInt32 DRN_MAX_LEADERSHIP_NAME         = 64;           /**< bytes of the name of a user of the leadership, a choice or a figure */
static const UInt32 DRN_MAX_CONTRIBUTION_BYTES      = 1024 * 1024;  /**< the most CDRNLeaderElectionSettings::maxContributionBytes can be */
static const UInt32 DRN_MAX_VOTE_CHOICES            = 16;
static const UInt32 DRN_MAX_LEADER_FIGURES          = 8;            /**< figures of the application per node */
static const UInt32 DRN_MAX_LEADER_CHANNEL_TYPES    = 32;

static const UInt32 DRN_LEADER_DIGEST_SIZE          = 32;           /**< SHA-256 */
static const UInt32 DRN_LEADER_VIEW_DIGEST_SIZE     = 8;            /**< of a VIEW in a BALLOT */
static const UInt32 DRN_LEADER_SALT_SIZE            = 16;
static const UInt32 DRN_PROBE_SIZE                  = 8;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Wrap-safe comparison of 32 bit sequence numbers: true if a is newer than b */
inline bool DRNIsNewerSequence( UInt32 a, UInt32 b ) { return (Int32)( a - b ) > 0; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */
