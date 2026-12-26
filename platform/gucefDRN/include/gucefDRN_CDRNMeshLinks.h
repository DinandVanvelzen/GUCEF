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

#ifndef GUCEF_DRN_CDRNMESHLINKS_H
#define GUCEF_DRN_CDRNMESHLINKS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNCONNECTOR_H
#include "gucefDRN_CDRNConnector.h"
#define GUCEF_DRN_CDRNCONNECTOR_H
#endif /* GUCEF_DRN_CDRNCONNECTOR_H ? */

#ifndef GUCEF_DRN_CDRNENDPOINT_H
#include "gucefDRN_CDRNEndpoint.h"
#define GUCEF_DRN_CDRNENDPOINT_H
#endif /* GUCEF_DRN_CDRNENDPOINT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CDRNSession;
class CDRNConnector;
class CDRNPeerLink;
class CDRNWireReader;
class CDRNLinkMessage;
class CDRNSessionSettings;

/**
 *  The links between the members of a session: a part of CDRNSession, made and owned by it.
 *
 *  PEER_TO_PEER: the sequencer introduces a new member to the others, giving each pair a ticket, and tells the new one
 *  to link with each (CONNECT_TO). A mesh JOIN over such a link proves the peer id with the ticket. A link that cannot
 *  be made or is lost is tried again by the member that was told to make it.
 *
 *  CLIENT_SERVER with a leader election: the members are introduced the same way, with links that stand by: they carry the
 *  messages of the leadership and no data. When the leader changes they become its links with the members. Up to
 *  CDRNLeaderElectionSettings::maxStandbyMembers members all are linked with each other; in a larger session that many of
 *  them, the leader included, are linked with everybody, and the others with these.
 *
 *  Proof: each end shows a value made of the ticket and the transcript of the link, in the JOIN and in the JOINED, the two
 *  made differently so that neither can be sent back. With a leader election a link without both proofs is refused, and
 *  either member of a pair may make it, the host included: when both do at once, that of the higher peer id stays.
 *  Without one a member of an older node is taken at its word.
 *
 *  A member with CDRNSessionSettings::relayOnly links through the relays its node was told to bind at and through no
 *  others, names no other endpoints as its own, and is not found by who reaches its node in another way.
 *
 *  Until the member at the other end of a link made from here answered with its proof the link is nobody's: what comes over
 *  it on a reliable lane waits for the proof, up to a limit, and the rest is dropped.
 *
 *  Knows what the policy of the session allows to be told about addresses, and writes the messages that carry them.
 *  Every function runs under the node lock on the node's thread.
 */
class GUCEF_DRN_EXPORT_CPP CDRNMeshLinks
{
    public:

    static const UInt32 MaxNodeIdSize = 256;            /**< bytes of the node id of a member */
    static const UInt32 MaxEndpointsSize = 4096;        /**< bytes of the endpoints of a member */

    explicit CDRNMeshLinks( CDRNSession& session );

    ~CDRNMeshLinks();

    /** Ends everything that is under way and forgets the members */
    void Reset( void );

    /** Joins held back, attempts that are due, members that do not answer */
    void Tick( UInt64 nodeNow );

    /** The endpoints of this member that others may learn, with the node's public key */
    CORE::CString GetAdvertisedEndpoints( void ) const;

    /** Whether the session can be hosted or joined with these settings, as far as its links are concerned */
    bool CanHonourSettings( const CDRNSessionSettings& settings, CORE::CString& whyNot ) const;

    /** Whether this member may link over the endpoint: by the security policy of the session and its own relayOnly */
    bool IsEndpointAllowed( const CDRNEndpoint& endpoint ) const;
    static bool IsEndpointAllowed( const CDRNSessionSettings& settings, const CDRNEndpoint& endpoint );

    /** The same for the way a link goes */
    bool IsLinkAllowed( const CDRNPeerLink& link ) const;

    /** Whether who comes over the link may not learn that this member is in the session: it hides its address, and this is one */
    bool IsHiddenFrom( const CDRNPeerLink& link ) const;

    /** Texts another node sent about a member: a node id or endpoints that are too long are left out, and endpoints only the other node can use */
    static void LimitTexts( CORE::CString& nodeId, CORE::CString& endpoints );

    /** There is a link with the member, of data or standby */
    bool IsLinked( UInt32 peerId ) const;

    /** The member can be reached: the link with it was accepted here */
    bool IsReachedByMember( UInt32 peerId ) const;

    /** Links between this member and that one stand by */
    bool IsStandbyPair( UInt32 peerId ) const;

    /** The links there are take the places they have under the leader the session has */
    void OnLeaderChanged( void );

    /**
     *  Tries to link with a member at the given endpoints, now and until told otherwise, in place of what is known of it.
     *  With an election any member can be named, the leader too, and the leader itself may call it. False when there is a link
     *  that works, one is being made, no endpoint may be used, or there is an election and no ticket for the member.
     *  IsStandbyPair() decides what the link is for. While CDRNReconnector tries the member, all endpoints are tried side by
     *  side, and only it tries again. Among the endpoints can be those of this node over the link of another member
     *  (CDRNRelayClient::GetEndpointOverLink())
     */
    bool ConnectTo( UInt32 peerId, const CDRNEndpointList& endpoints );

    /** More endpoints for the attempt that is under way. False when there is none, or it has them all */
    bool AddWays( UInt32 peerId, const CDRNEndpointList& endpoints );

    /** An attempt is under way: connecting, or waiting for the member to prove itself */
    bool IsConnecting( UInt32 peerId ) const;

    /** There is contact after all: what is still connecting ends, a link that waits for the member to prove itself goes on */
    void StopConnecting( UInt32 peerId );

    /** There is a link with the member, and CDRNReconnector does not try to reach it because nothing comes over it */
    bool HasWorkingLink( UInt32 peerId ) const;

    /** The link was made from here and the member at the other end did not prove itself yet */
    bool IsPendingLink( const CDRNPeerLink& link ) const;

    bool HasTicketFor( UInt32 peerId ) const;

    /** The ticket between this member and that one, empty without */
    CORE::CDynamicBuffer GetTicketFor( UInt32 peerId ) const;

    /**
     *  What shows the member at the other end that a message another member passes on is of this one: 16 bytes for each of the
     *  last tickets between the two, since the one both are known to have. Every change of leader gives new ones, and either
     *  end can miss some while the two do not hear each other. Empty without a ticket
     */
    void GetForwardProof( UInt32 peerId, const void* message, UInt32 messageSize, CORE::CDynamicBuffer& proof ) const;

    /** Whether a message that came from another member is of this one */
    bool IsForwardProofOf( UInt32 peerId, const void* message, UInt32 messageSize, const UInt8* proof, UInt32 proofSize ) const;

    /**
     *  SHA-256 of the ticket between this member and that one. False without a ticket, which leaves the digest as it is.
     *  @param digest   CORE::CSha256::DigestSize bytes
     */
    bool GetTicketHash( UInt32 peerId, UInt8* digest ) const;

    /** Where the member was reached, by the word of this node, for others to try; filtered, and without what only this node can use. False when it was not */
    bool GetWorkingEndpoints( UInt32 peerId, CDRNEndpointList& endpoints ) const;

    bool IsMemberRelayOnly( UInt32 peerId ) const;

    static CORE::CString KeepRelayEndpoints( const CORE::CString& endpoints );

    /** CDRNSession::EndRelayOnly() */
    bool EndRelayOnly( void );

    /** Leaves out what the security policy of the session does not allow */
    CORE::CString FilterEndpoints( const CORE::CString& endpoints ) const;

    /** The endpoints this member may connect to, those at its own relays as its node reaches them */
    void GetUsableEndpoints( const CORE::CString& endpoints, CDRNEndpointList& usable ) const;

    /** What others may be told of the endpoints of a member */
    CORE::CString GetEndpointsOf( UInt32 peerId ) const;

    // messages

    /** @param progress  to a member that was dropped as this one went on alone: how far this side is, see CDRNReconnector */
    void SendJoin( CDRNPeerLink* link, UInt32 peerId, UInt32 flags, const CORE::CDynamicBuffer& ticket, const UInt64* progress = GUCEF_NULL );

    /** The answer to such a JOIN: refused, with the proof and the progress of this side */
    void SendMeetingAnswer( CDRNPeerLink* link, const CORE::CDynamicBuffer& ticket, UInt64 progress );

    /** Takes the proof of a JOIN or of its answer, false when there is none */
    static bool ReadTicket( CDRNWireReader& reader, CORE::CDynamicBuffer& ticket );
    static bool IsProofOf( const CDRNPeerLink& link, const CORE::CDynamicBuffer& ticket, bool isAnswer, const CORE::CDynamicBuffer& proof );

    /** The answer to a JOIN. An accepted new member gets the ticket between itself and the host with it, when there is an election */
    void SendJoinedReply( CDRNPeerLink* link, UInt32 result, const CORE::CString& reason, UInt32 peerId, UInt32 flags );
    void SendMemberAdded( CDRNPeerLink* link, UInt32 peerId, const CORE::CDynamicBuffer& ticket );
    void SendConnectTo( CDRNPeerLink* link, UInt32 peerId, const CORE::CDynamicBuffer& ticket, UInt32 flags );

    // sequencer

    /** Makes the tickets of a new member that can prove itself: with every other one, and with an election with the host too */
    void GiveTickets( UInt32 newPeerId );

    /** The others hear of a new member, and it is told whom to link with, each with the ticket of the pair */
    void IntroduceMember( UInt32 newPeerId );

    // what happens to the members, told by the session

    void OnLinkBound( UInt32 peerId );
    void OnMemberAdded( UInt32 peerId, CDRNWireReader& reader );
    void AnswerHeldJoins( UInt32 peerId );
    void OnMemberRemoved( UInt32 peerId );
    void OnMemberLeaves( UInt32 peerId );
    void OnDirectLinkGone( UInt32 peerId );

    /** A link closed: true if it was one that waited for the answer of the member */
    bool OnPendingLinkClosed( CDRNPeerLink* link, UInt32 peerId );

    /** The connector of a member is done */
    void OnConnectorDone( CDRNConnector* connector, bool succeeded );

    // messages of other members and of the sequencer

    /** True when the link waits for the proof of the member: the message is kept until then, or dropped, and is not to be handled */
    bool HoldUntilProven( CDRNPeerLink* link, const CDRNLinkMessage& message );

    void OnMeshJoin( CDRNPeerLink* link, UInt32 peerId, CDRNWireReader& reader );
    void OnMeshJoined( CDRNPeerLink* link, bool isAccepted, UInt32 peerId, CDRNWireReader& reader );

    /** The host accepted this member: what follows the fields of JOINED */
    void OnHostJoined( CDRNWireReader& reader );
    void OnConnectTo( CDRNWireReader& reader );

    private:

    typedef GUCEF::vector< CDRNLinkMessage > TLinkMessageVector;
    typedef GUCEF::vector< CORE::CDynamicBuffer > TTicketVector;

    /** What is kept of a member to link with it */
    class CMemberState
    {
        public:

        CDRNConnectorPtr connector;     /**< connecting to the member */
        CORE::CString givenEndpoints;   /**< by ConnectTo(), until there is a link; empty: those known of the member */
        CORE::CDynamicBuffer ticket;    /**< what proves the peer id between the member and this one, empty without */
        CORE::CDynamicBuffer previousTicket;    /**< the one before: the other end can have missed the new one */
        TTicketVector provingTickets;           /**< the last ones, newest first: GetForwardProof() */
        CORE::CDynamicBuffer pendingTicket;     /**< the JOIN over pendingLink was made with it */
        CDRNPeerLinkPtr pendingLink;    /**< made from here, the member did not answer the JOIN yet */
        UInt64 pendingSince;
        UInt64 pendingDeadline;
        TLinkMessageVector heldMessages;        /**< came over pendingLink before the answer */
        UInt32 heldMessageBytes;
        bool connectsFromHere;          /**< the sequencer told this member to make the link */
        UInt64 nextConnect;             /**< when to try again */
        UInt32 failedConnects;          /**< attempts in a row that gave no lasting link */
        UInt64 linkedSince;

        CMemberState( void );
    };

    /** A mesh JOIN with the peer id of a member the sequencer did not announce yet */
    class CHeldJoin
    {
        public:

        CDRNPeerLinkPtr link;
        UInt32 peerId;
        CORE::CDynamicBuffer proof;
        UInt64 deadline;

        CHeldJoin( void );
    };

    typedef GUCEF::map< UInt32, CMemberState > TMemberStateMap;
    typedef GUCEF::vector< CHeldJoin > THeldJoinVector;
    typedef GUCEF::map< UInt32, CORE::CDynamicBuffer > TTicketMap;
    typedef GUCEF::set< UInt32 > TPeerIdSet;
    typedef GUCEF::map< UInt64, bool > TPairMap;
    typedef GUCEF::vector< UInt32 > TPeerIdVector;

    CDRNMeshLinks( const CDRNMeshLinks& src );
    CDRNMeshLinks& operator=( const CDRNMeshLinks& src );

    bool IsLinkingMembers( void ) const;
    static bool MakeTicket( CORE::CDynamicBuffer& ticket );
    void AnswerMeshJoin( CDRNPeerLink* link, UInt32 peerId, const CORE::CDynamicBuffer& proof );
    void CheckHeldJoins( UInt64 nodeNow );
    void CheckDirectLinks( UInt64 nodeNow );
    void ConnectToMember( UInt32 peerId );
    void RetryLater( CMemberState& state );

    /** The application can do anything when it hears of a link that closed: whether the member is still the one of the generation */
    bool IsStillMember( UInt32 generation, UInt32 peerId ) const;

    /** Tells the application of the link: the state can be gone afterwards, as with CancelConnector() */
    void DropPendingLink( CMemberState& state, const CORE::CString& why );
    void CancelConnector( CMemberState& state );
    static bool MakeMeshProof( const CDRNPeerLink& link, const CORE::CDynamicBuffer& ticket, bool isAnswer, UInt8* proof );
    static void SetTicket( CMemberState& state, const CORE::CDynamicBuffer& ticket );
    /** Both ends have it: no older one is needed any more */
    static void OnTicketShared( CMemberState& state, const CORE::CDynamicBuffer& ticket );
    void SendMeshJoined( CDRNPeerLink* link, const CORE::CDynamicBuffer& ticket );

    /** The member came or answered over the link and proved itself: over a direct one it hides its address no more */
    void OnMemberProven( UInt32 peerId, const CDRNPeerLink& link );

    /** Standby links are kept alive with few messages, the others as the node settings say */
    void SetEchoIntervalOf( CDRNPeerLink& link, bool isStandby ) const;

    /** A link that another one took the place of */
    void EndReplacedLink( UInt32 peerId, const CDRNPeerLinkPtr& oldLink, const CDRNPeerLink& newLink );

    static bool HasRelayEndpoint( const CORE::CString& endpoints );

    /** A relay bound after the JOIN: the endpoints of this member changed */
    void CheckOwnEndpoints( void );

    // leader, with an election

    static UInt64 GetPairKey( UInt32 peerId, UInt32 otherPeerId );
    bool IsPairToBeLinked( UInt32 peerId, UInt32 otherPeerId ) const;
    bool IsEligible( UInt32 peerId ) const;
    void KeepCore( void );
    void IntroducePairs( void );
    void IntroducePair( UInt32 peerId, UInt32 otherPeerId );

    /** A ticket between the leader and the member that no leader before knows */
    void GiveOwnTicket( UInt32 peerId );

    CDRNSession* m_session;
    UInt32 m_generation;                /**< changes with every Reset() */
    TMemberStateMap m_members;          /**< by peer id */
    THeldJoinVector m_heldJoins;
    TTicketMap m_newTickets;            /**< sequencer: those of the member that is being admitted, by the peer id of the other one */
    TPeerIdSet m_core;                  /**< leader: the members that are linked with everybody, without itself */
    TPairMap m_introduced;              /**< leader: the pairs that know each other, true = and were told to link */
    CDRNEndpoint m_hostRelay;           /**< the relay the host was joined through */
    UInt32 m_endpointsVersion;          /**< CDRNNode::GetEndpointsVersion() the own endpoints were last made at, 0 to make them */
    UInt64 m_nextUpkeep;                /**< when the own endpoints and the pairs are looked at */
    CORE::CDynamicBuffer m_txBuffer;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNMESHLINKS_H ? */
