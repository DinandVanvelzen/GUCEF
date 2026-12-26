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

#ifndef GUCEF_DRN_CDRNSESSION_H
#define GUCEF_DRN_CDRNSESSION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSGNOTIFIER_H
#include "CTSGNotifier.h"
#define GUCEF_CORE_CTSGNOTIFIER_H
#endif /* GUCEF_CORE_CTSGNOTIFIER_H ? */

#ifndef GUCEF_DRN_CDRNAPPLICATIONNOTIFIER_H
#include "gucefDRN_CDRNApplicationNotifier.h"
#define GUCEF_DRN_CDRNAPPLICATIONNOTIFIER_H
#endif /* GUCEF_DRN_CDRNAPPLICATIONNOTIFIER_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_DRN_CDRNSESSIONSETTINGS_H
#include "gucefDRN_CDRNSessionSettings.h"
#define GUCEF_DRN_CDRNSESSIONSETTINGS_H
#endif /* GUCEF_DRN_CDRNSESSIONSETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNCONNECTOR_H
#include "gucefDRN_CDRNConnector.h"
#define GUCEF_DRN_CDRNCONNECTOR_H
#endif /* GUCEF_DRN_CDRNCONNECTOR_H ? */

#ifndef GUCEF_DRN_CDRNITEMSLOSTINFO_H
#include "gucefDRN_CDRNItemsLostInfo.h"
#define GUCEF_DRN_CDRNITEMSLOSTINFO_H
#endif /* GUCEF_DRN_CDRNITEMSLOSTINFO_H ? */

#ifndef GUCEF_DRN_CDRNLEADERCHANGEINFO_H
#include "gucefDRN_CDRNLeaderChangeInfo.h"
#define GUCEF_DRN_CDRNLEADERCHANGEINFO_H
#endif /* GUCEF_DRN_CDRNLEADERCHANGEINFO_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSCORE_H
#include "gucefDRN_CDRNLeaderScore.h"
#define GUCEF_DRN_CDRNLEADERSCORE_H
#endif /* GUCEF_DRN_CDRNLEADERSCORE_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSUSPICION_H
#include "gucefDRN_CDRNLeaderSuspicion.h"
#define GUCEF_DRN_CDRNLEADERSUSPICION_H
#endif /* GUCEF_DRN_CDRNLEADERSUSPICION_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERRETURNINFO_H
#include "gucefDRN_CDRNMemberReturnInfo.h"
#define GUCEF_DRN_CDRNMEMBERRETURNINFO_H
#endif /* GUCEF_DRN_CDRNMEMBERRETURNINFO_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERVOTEINFO_H
#include "gucefDRN_CDRNMemberVoteInfo.h"
#define GUCEF_DRN_CDRNMEMBERVOTEINFO_H
#endif /* GUCEF_DRN_CDRNMEMBERVOTEINFO_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERVOTERESULT_H
#include "gucefDRN_CDRNMemberVoteResult.h"
#define GUCEF_DRN_CDRNMEMBERVOTERESULT_H
#endif /* GUCEF_DRN_CDRNMEMBERVOTERESULT_H ? */

#ifndef GUCEF_DRN_CDRNMISSINGMEMBERINFO_H
#include "gucefDRN_CDRNMissingMemberInfo.h"
#define GUCEF_DRN_CDRNMISSINGMEMBERINFO_H
#endif /* GUCEF_DRN_CDRNMISSINGMEMBERINFO_H ? */

#ifndef GUCEF_DRN_CDRNDROPPEDMEMBERINFO_H
#include "gucefDRN_CDRNDroppedMemberInfo.h"
#define GUCEF_DRN_CDRNDROPPEDMEMBERINFO_H
#endif /* GUCEF_DRN_CDRNDROPPEDMEMBERINFO_H ? */

#ifndef GUCEF_DRN_CIDRNLEADERFIGURESOURCE_H
#include "gucefDRN_CIDRNLeaderFigureSource.h"
#define GUCEF_DRN_CIDRNLEADERFIGURESOURCE_H
#endif /* GUCEF_DRN_CIDRNLEADERFIGURESOURCE_H ? */

#ifndef GUCEF_DRN_CIDRNLEADERSHIPUSER_H
#include "gucefDRN_CIDRNLeadershipUser.h"
#define GUCEF_DRN_CIDRNLEADERSHIPUSER_H
#endif /* GUCEF_DRN_CIDRNLEADERSHIPUSER_H ? */

#ifndef GUCEF_DRN_CIDRNSESSIONCOMPONENT_H
#include "gucefDRN_CIDRNSessionComponent.h"
#define GUCEF_DRN_CIDRNSESSIONCOMPONENT_H
#endif /* GUCEF_DRN_CIDRNSESSIONCOMPONENT_H ? */

#ifndef GUCEF_DRN_CDRNSUBSCRIBEOPTIONS_H
#include "gucefDRN_CDRNSubscribeOptions.h"
#define GUCEF_DRN_CDRNSUBSCRIBEOPTIONS_H
#endif /* GUCEF_DRN_CDRNSUBSCRIBEOPTIONS_H ? */

#ifndef GUCEF_DRN_CDRNSESSIONLIFETIME_H
#include "gucefDRN_CDRNSessionLifetime.h"
#define GUCEF_DRN_CDRNSESSIONLIFETIME_H
#endif /* GUCEF_DRN_CDRNSESSIONLIFETIME_H ? */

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

class CDRNNode;
class CDRNReplicator;
class CDRNBulkTransferManager;
class CDRNResourceSessionComponent;
class CDRNLockstep;
class CDRNDataGrid;
class CDRNDataStream;
class CDRNDataGridSettings;
class CDRNDataStreamSettings;
class CDRNSessionRecorder;
class CDRNMeshLinks;
class CDRNLeadershipUsers;
class CIDRNSessionPart;
class CDRNRosterService;
class CDRNFigureService;
class CDRNReconnector;
class CDRNMemberVoteService;
class CDRNLeaderService;
class CDRNLeaderRoster;
class CIDRNElectionWitness;

/*-------------------------------------------------------------------------*/

/** A member of a session as the application sees it */
class GUCEF_DRN_EXPORT_CPP CDRNSessionMemberInfo
{
    public:

    UInt32 m_peerId;
    CORE::CString m_nodeId;
    CDRNEndpointList m_endpoints;
    bool m_isLocal;
    bool m_isSequencer;
    bool m_hasDirectLink;
    UInt32 m_reason;              /**< MemberLeftEvent: TDRNLeaveReason */

    CDRNSessionMemberInfo( void );
};

typedef CORE::CTCloneableObj< CDRNSessionMemberInfo >   CDRNSessionMemberEventData;
typedef GUCEF::vector< CDRNSessionMemberInfo >           TDRNSessionMemberInfoVector;

/*-------------------------------------------------------------------------*/

/** An application message, event data of AppMessageEvent. The payload is a copy once the event was mailed. */
class GUCEF_DRN_EXPORT_CPP CDRNAppMessage
{
    public:

    UInt32 m_fromPeer;
    UInt32 m_toPeer;              /**< 0 = to all */
    UInt8 m_lane;
    CORE::CDynamicBuffer m_payload;

    CDRNAppMessage( void );
};

typedef CORE::CTCloneableObj< CDRNAppMessage > CDRNAppMessageEventData;

/*-------------------------------------------------------------------------*/

/**
 *  A named scope of replication: one lobby, one game.
 *
 *  The topology is a setting: CLIENT_SERVER (clients link only to the server, which forwards) or PEER_TO_PEER
 *  (every member links to every member, the creator is the sequencer). The application uses the session the same
 *  way for both. Peer ids are given by the host / sequencer, which is peer 1; 0 means "none" or "all".
 *
 *  Joining: JOIN, answered by JOINED and MEMBER_LIST; the others learn about the new member with MEMBER_ADDED.
 *  In PEER_TO_PEER the host sends the joiner a CONNECT_TO for every other member and the joiner links to each.
 *  Until such a direct link exists, messages for that member travel through the sequencer. A link that cannot be made
 *  or is lost is tried again by the member that was told to make it (CDRNSessionSettings::directLinkRetryMs).
 *  Only the sequencer's word counts for who is a member. A member that links with another one proves its peer id with
 *  a ticket the sequencer gave to both; the place of a member of an older node, which has none, is taken once.
 *
 *  The host is the leader of the session. It is lost with the session, unless the leader election is on
 *  (CDRNSessionSettings::leaderElection, protocol 2.6): then a member that is not heard is missing and stays a member until
 *  the members decide otherwise, and when the leader is lost they elect another one. IsSequencer() can change then:
 *  LeaderChangedEvent. What keeps state at the leader takes it over as a CIDRNLeadershipUser. In CLIENT_SERVER the members
 *  have standby links with each other for that, which carry no data.
 *
 *  Events are delivered on the application's pulse generator (see CDRNNode). Created by CDRNNode::CreateSession().
 */
class GUCEF_DRN_EXPORT_CPP CDRNSession : public CDRNApplicationNotifier
{
    public:

    static const CORE::CEvent JoinedEvent;             /**< CORE::TCloneableUInt32: the local peer id */
    static const CORE::CEvent JoinFailedEvent;         /**< CORE::TCloneableString: why */
    static const CORE::CEvent MemberJoinedEvent;       /**< CDRNSessionMemberEventData */
    static const CORE::CEvent MemberLeftEvent;         /**< CDRNSessionMemberEventData */
    static const CORE::CEvent ItemAnnouncedEvent;      /**< CDRNItemInfoEventData: another member published a grid or stream */
    static const CORE::CEvent ItemRemovedEvent;        /**< CDRNItemInfoEventData: an item of another member went away */
    static const CORE::CEvent SessionClosedEvent;      /**< CORE::TCloneableUInt32: TDRNLeaveReason */
    static const CORE::CEvent AppMessageEvent;         /**< CDRNAppMessageEventData */

    // with a leader election

    static const CORE::CEvent LeaderSuspectedEvent;        /**< CDRNLeaderSuspicionEventData: a member does not hear the leader */
    static const CORE::CEvent LeaderElectionStartedEvent;  /**< CORE::TCloneableUInt32: the term of the round */
    static const CORE::CEvent LeaderChangedEvent;          /**< CDRNLeaderChangeInfoEventData: every user of the leadership goes on */
    static const CORE::CEvent LeaderElectionFailedEvent;   /**< CORE::TCloneableUInt32: the last term. The members are asked */
    static const CORE::CEvent MemberMissingEvent;          /**< CDRNMissingMemberInfoEventData */
    static const CORE::CEvent MemberBackEvent;             /**< CDRNMemberReturnInfoEventData: a missing member is heard again */
    static const CORE::CEvent MemberVoteEvent;             /**< CDRNMemberVoteInfoEventData: a question, answered with CastMemberVote() */
    static const CORE::CEvent MemberVoteProgressEvent;     /**< CDRNMemberVoteResultEventData */
    static const CORE::CEvent MemberVoteEndedEvent;        /**< CDRNMemberVoteResultEventData */
    static const CORE::CEvent MemberDroppedEvent;          /**< CDRNDroppedMemberInfoEventData, followed by MemberLeftEvent */
    static const CORE::CEvent MemberReturnedEvent;         /**< CDRNMemberReturnInfoEventData: a dropped member is a member again */
    static const CORE::CEvent OtherSideStaysEvent;         /**< CORE::TCloneableUInt32: the peer id of the other one of two members that each went on alone. It stays: a second after this event the session closes (DRN_LEAVE_FOR_OTHER_SIDE) and joins it, JoinedEvent or JoinFailedEvent follows. What was done alone is lost, and can be saved in that second. Leave() ends the session without joining */
    static const CORE::CEvent ItemsLostEvent;              /**< CDRNItemsLostInfoEventData: grids and streams lost something in a change of leader */

    static void RegisterEvents( void );

    /** The grid in which the sequencer publishes the round trip time (UInt32 microseconds) per peer id (UInt32) */
    static const CORE::CString LatencyGridName;

    enum TSessionState
    {
        SESSIONSTATE_IDLE       ,
        SESSIONSTATE_JOINING    ,
        SESSIONSTATE_MEMBER     ,
        SESSIONSTATE_HOSTING    ,
        SESSIONSTATE_CLOSED
    };

    /**
     *  Starts the session with this node as its host / sequencer. The node should be listening.
     *  Host() and Join() close the lockstep run of the session before (CDRNLockstep::Close()), so neither works from
     *  within CDRNLockstep::Update().
     */
    bool Host( const CDRNSessionSettings& settings );

    /** Joins the session settings.sessionName hosted at one of the given endpoints, the host decides the topology */
    bool Join( const CDRNEndpointList& host, const CDRNSessionSettings& settings, const CDRNAuthSettings* credentials = GUCEF_NULL );

    /**
     *  Leaves the session; when the host leaves the session ends for everyone. With a leader election the host hands over
     *  first when another member can take the leadership: it stays active until that one leads and closes then
     *  (SessionClosedEvent). A second call leaves at once.
     */
    void Leave( void );

    TSessionState GetState( void ) const;
    bool IsActive( void ) const;
    bool IsSequencer( void ) const;
    TDRNTopology GetTopology( void ) const;
    UInt32 GetLocalPeerId( void ) const;
    UInt32 GetSequencerPeerId( void ) const;
    const CDRNSessionSettings& GetSettings( void ) const;
    const CORE::CString& GetName( void ) const;

    /** The members including the local one, ordered by peer id */
    void GetMembers( TDRNSessionMemberInfoVector& members ) const;
    UInt32 GetMemberCount( void ) const;
    bool HasMember( UInt32 peerId ) const;

    /** Number of members this one has a direct link with */
    UInt32 GetDirectLinkCount( void ) const;

    /**
     *  Sends an application message to one member or (toPeer 0) to all others, on the given lane.
     *  Routed directly or through the sequencer, whatever the topology allows. Without a leader (leader election) a
     *  message on a reliable lane that has to go through it waits for the next one; false when too many wait.
     */
    bool SendAppMessage( UInt32 toPeer, UInt8 lane, const void* data, UInt32 dataSize );

    bool SendAppMessage( UInt32 toPeer, UInt8 lane, const CORE::CDynamicBuffer& data );

    /** The sequencer's clock in microseconds since the session started, estimated on the other members */
    UInt64 GetSessionTime( void ) const;

    /** Publishes a grid of this member, see CDRNReplicator::CreateGrid() */
    CDRNDataGrid* CreateGrid( const CDRNDataGridSettings& settings );

    /** Publishes a stream of this member */
    CDRNDataStream* CreateStream( const CDRNDataStreamSettings& settings );

    /** The application wants the items of this name, of one owner or (0) of every owner */
    bool Subscribe( const CORE::CString& itemName, UInt32 ownerPeerId = 0 );

    /** As Subscribe( itemName, ownerPeerId ), a stream starting where the options say (CDRNReplicator::Subscribe) */
    bool Subscribe( const CORE::CString& itemName, UInt32 ownerPeerId, const CDRNSubscribeOptions& options );

    bool Unsubscribe( const CORE::CString& itemName, UInt32 ownerPeerId = 0 );

    CDRNDataGrid* FindGrid( const CORE::CString& itemName, UInt32 ownerPeerId = 0 ) const;

    CDRNDataStream* FindStream( const CORE::CString& itemName, UInt32 ownerPeerId = 0 ) const;

    /** The grids and streams of the session */
    CDRNReplicator& GetReplicator( void ) const;

    /** Files and blobs sent to members */
    CDRNBulkTransferManager& GetBulkTransfers( void ) const;

    /** Resources served through providers and fetched or read from members (protocol 2.2) */
    CDRNResourceSessionComponent& GetResources( void ) const;

    /** Keeps the members in step when the settings of the session say so (CDRNSessionSettings::lockstep), protocol 2.5 */
    CDRNLockstep& GetLockstep( void ) const;

    /** Called by the node's pulse: flushes what is due, checks the join timeout */
    void Tick( UInt64 nodeNow );

    /** Plugs a component in, not owned. One component per message class. */
    bool RegisterComponent( CIDRNSessionComponent* component );

    void UnregisterComponent( CIDRNSessionComponent* component );

    /** Sends a message over the direct link with a member, false if there is none */
    bool SendToMember( UInt32 peerId, UInt8 lane, UInt8 msgClass, UInt32 opcode, const void* part1, UInt32 size1, const void* part2 = GUCEF_NULL, UInt32 size2 = 0 );

    /** The direct link with a member, NULL if there is none */
    CDRNPeerLinkPtr GetLinkToMember( UInt32 peerId ) const;

    /** What the authentication of the member's direct link established, empty without a direct link */
    const CDRNAuthResult& GetMemberAuthResult( UInt32 peerId ) const;

    /**
     *  A snapshot of the counters per member with a direct link: a child "Member" (peerId, nodeId) per member with
     *  the link's telemetry (CDRNPeerLink::GetTelemetry())
     */
    void GetTelemetry( CORE::CDataNode& telemetry ) const;

    /** The recorder recording the session, NULL if none */
    CDRNSessionRecorder* GetRecorder( void ) const;

    CDRNNode& GetNode( void ) const;

    /** Why the session closed last: TDRNLeaveReason, and for DRN_LEAVE_BY_VOTE the name of the choice. Holds from SessionClosedEvent and CIDRNSessionComponent::OnSessionClosed() until the next Host() or Join() */
    UInt32 GetCloseReason( void ) const;
    const CORE::CString& GetCloseText( void ) const;

    // sessions with a leader election. Everything is false, empty or without effect in others

    /** What takes over with the leadership, not owned. Before Host() or Join(): every member needs the same users. False while the session is active */
    bool AddLeadershipUser( CIDRNLeadershipUser& user );

    /** At any time. A member that lacks a user cannot go on after a change of leader */
    bool RemoveLeadershipUser( CIDRNLeadershipUser& user );

    /** Figures of the application for the ranking, about this node. Not owned, NULL for none */
    void SetLeaderFigureSource( CIDRNLeaderFigureSource* source );

    /** A node outside of the session with a vote in elections, set on every member before Host() or Join(). Not owned, NULL for none */
    void SetElectionWitness( CIDRNElectionWitness* witness );

    /** The answer to CIDRNElectionWitness::RequestVote(), with the digest given there */
    void AnswerWitnessVote( UInt32 term, const UInt8* digest, bool isGiven );

    /** Leader: another member is to be the leader, this one stays a member */
    bool HandOverLeadership( void );

    /** The leader is heard and of no use for the caller. An election begins when a quorum says so */
    void SuspectLeader( const CORE::CString& reason );

    /** Leader: asks the members a question of the application */
    bool OpenMemberVote( const CORE::CString& subject, const TDRNMemberVoteChoiceVector& choices );

    /** The vote of this member on the question of MemberVoteEvent. A vote for a choice with an effect is final */
    bool CastMemberVote( UInt32 voteId, const CORE::CString& choiceName );

    /** Who would become leader by the figures of now, best first */
    void GetLeaderRanking( TDRNLeaderScoreVector& ranking ) const;

    void GetDroppedMembers( TDRNDroppedMemberInfoVector& members ) const;

    bool IsElecting( void ) const;
    bool IsMemberMissing( UInt32 peerId ) const;

    /** The term of the leadership, 1 for the session as created, 0 without an election */
    UInt32 GetTerm( void ) const;

    // members that link through relays only (CDRNSessionSettings::relayOnly), with and without an election

    bool IsMemberRelayOnly( UInt32 peerId ) const;

    /** Gives up relayOnly of this member, by an act of its user. Only while it has contact with no other member */
    bool EndRelayOnly( void );

    /**
     *  The relay between this member and another one, false for a direct link or none.
     *  @param cumulativePingUs     through the relay from one member to the other, 0 while it is not known
     */
    bool GetRelayOfMember( UInt32 peerId, CDRNEndpoint& relay, UInt32& cumulativePingUs ) const;

    /** For what uses the session from other threads: holds it while in use, and tells when it is gone */
    CDRNSessionLifetimePtr GetLifetime( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CDRNNode;
    friend class CDRNReplicator;
    friend class CDRNPeerLink;
    friend class CDRNSessionRecorder;
    friend class CDRNMeshLinks;
    friend class CDRNRosterService;
    friend class CDRNFigureService;
    friend class CDRNReconnector;
    friend class CDRNMemberVoteService;
    friend class CDRNLeaderService;

    /** The test seam of the leadership, defined by the test application only */
    friend class CDRNSessionTestAccess;

    class CMember
    {
        public:
        UInt32 peerId;
        CORE::CString nodeId;
        CORE::CString endpoints;
        CDRNPeerLinkPtr link;           /**< the direct link, if any */
        CDRNPeerLinkPtr standbyLink;    /**< CLIENT_SERVER with a leader election: the link with a member that is not the leader, which carries no data */
        UInt32 joinFlags;               /**< leader: the DRN_JOIN_FLAG_* of its JOIN */
        UInt32 forwardRun;              /**< FORWARDED messages of this member that arrived: the run of its session, ... */
        UInt32 forwardHighest;          /**< ... the highest number ... */
        UInt64 forwardSeen;             /**< ... and which of the 64 before it, itself being bit 0 */
        UInt64 joinedTime;              /**< leader: when it was admitted, 0 when another leader did that */
        UInt64 heardTime;               /**< leader: when the last thing came over a link that closed */
        bool known;                     /**< announced by the sequencer (or the sequencer itself) */
        bool isLocal;

        CMember( void );
    };

    class CInternalObserver : public CORE::CObserver
    {
        public:
        CDRNSession* m_session;
        CInternalObserver( void ) : CORE::CObserver(), m_session( GUCEF_NULL ) {}
        virtual ~CInternalObserver() { SignalUpcomingObserverDestruction(); }
        protected:
        virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;
    };
    friend class CInternalObserver;

    typedef GUCEF::vector< CMember* > TMemberVector;

    /** An application message that waits for a leader */
    class CHeldAppMessage
    {
        public:
        UInt32 toPeer;
        UInt8 flags;
        UInt8 lane;
        CORE::CDynamicBuffer data;

        CHeldAppMessage( void );
    };

    typedef GUCEF::vector< CHeldAppMessage > THeldAppMessageVector;

    explicit CDRNSession( CDRNNode& node );
    virtual ~CDRNSession();
    CDRNSession( const CDRNSession& src );
    CDRNSession& operator=( const CDRNSession& src );

    // called by the node, on the node's thread
    void OnLinkMessage( CDRNPeerLink* link, const CDRNLinkMessage& message );
    void OnJoinRequest( CDRNPeerLink* link, const CDRNLinkMessage& message );
    void OnLinkClosed( CDRNPeerLink* link );
    void Shutdown( void );

    void OnInternalNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata );
    void OnConnectorDone( CDRNConnector* connector, bool succeeded );

    void HandleSessionMessage( CDRNPeerLink* link, const CDRNLinkMessage& message );
    void HandleAppMessage( CDRNPeerLink* link, const CDRNLinkMessage& message );
    void HandleJoined( CDRNPeerLink* link, CDRNWireReader& reader );
    void HandleMemberList( CDRNWireReader& reader );
    void HandleMemberAdded( CDRNWireReader& reader );
    void HandleMemberRemoved( CDRNWireReader& reader );
    void HandleLeave( CDRNPeerLink* link, CDRNWireReader& reader );

    // the leadership, for the parts of the session. Under the node lock

    enum TSessionPart
    {
        PART_ROSTER = 0     ,
        PART_FIGURES        ,
        PART_RECONNECTOR    ,
        PART_MEMBER_VOTES   ,
        PART_LEADER         ,
        PartCount
    };

    bool IsElectionOn( void ) const;

    /** Sends a message of a part, directly or passed on by the members there are links with. False when nobody can take it */
    bool SendPartMessage( UInt32 toPeerId, UInt32 opcode, const CORE::CDynamicBuffer& payload );

    /** The same to every other member; returns how many it was sent to */
    UInt32 SendPartMessageToAll( UInt32 opcode, const CORE::CDynamicBuffer& payload );

    /**
     *  This member is the leader from here on, or another one. In a simple form: roles, links, clock and roster change, and
     *  nobody else is told. False, with nothing changed, when it cannot be (not a member, or not the one the roster names)
     *  @param sessionTime the time of the session now, in microseconds
     */
    bool BecomeLeader( const CDRNLeaderRoster& roster, UInt64 sessionTime );
    bool FollowLeader( const CDRNLeaderRoster& roster, UInt64 sessionTime );

    /** There is a leader again, this member or another one: what waited for it goes out */
    void OnLeadershipGoesOn( void );

    /** For the roster of a new leader: above the ids the leader before can have given to members nobody else knows yet */
    UInt32 GetNextPeerIdAfterChange( const CDRNLeaderRoster& roster ) const;

    /** While the members vote over a link a better relay is no reason to move it, only one that fails is */
    void SetOnlyRelayFailures( bool isOnlyFailures );

    /** Tells every member there is a link with that this one leaves */
    void SendLeave( void );

    /** Closes the old session, one side of two that went on apart, and joins the other one over this link as the member it was */
    void JoinOtherSide( const CDRNPeerLinkPtr& otherLink, UInt32 otherPeerId, const CORE::CDynamicBuffer& ticket );
    bool StartJoining( const CDRNSessionSettings& settings );
    void NotifyOtherSideStays( UInt32 otherPeerId );

    /** The members decided to end the session: every one closes it by itself */
    void CloseByVote( const CORE::CString& choiceName );

    /** Tell the users of the leadership and the application. A dropped member is removed with RemoveMember() after it */
    void NotifyMemberMissing( const CDRNMissingMemberInfo& info );
    void NotifyMemberBack( const CDRNMemberReturnInfo& info );
    void NotifyMemberDropped( const CDRNDroppedMemberInfo& info );

    void HandlePartMessage( CDRNPeerLink* link, UInt32 opcode, CDRNWireReader& reader );
    void HandleForwarded( CDRNPeerLink* link, CDRNWireReader& reader );
    void DispatchPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader );
    CIDRNSessionPart* GetPartOf( UInt32 opcode ) const;
    void ResetParts( void );
    void OnMemberLinkUp( UInt32 peerId );
    void OnMemberLinkLost( UInt32 peerId );
    void OnSequencerLinkLost( void );
    CDRNPeerLink* GetAnyLink( const CMember& member ) const;
    bool IsStandbyLink( const CDRNPeerLink* link ) const;
    UInt32 GetJoinFlags( const CDRNPeerLink& link ) const;

    CMember* GetMember( UInt32 peerId ) const;
    CMember* GetOrAddMember( UInt32 peerId );
    void RemoveMember( UInt32 peerId, UInt32 reason, bool announce );

    bool IsKnownMember( UInt32 peerId ) const;

    /** The application, the components and the parts hear that it joined. False when it is no member any more after that */
    bool TellMemberJoined( UInt32 peerId );

    bool IsFull( void ) const;

    /**
     *  Leader with an election: removes members that no roster names yet and that are lost for askAfterMs
     *  @param isPlaceNeeded  in a full session one of them goes at once, the one that is lost longest
     */
    void RemoveLostNewcomers( bool isPlaceNeeded );
    void BindLink( CDRNPeerLink* link, CMember* member );
    void SendMemberList( CDRNPeerLink* link );
    void SendMemberRemoved( CDRNPeerLink* link, UInt32 peerId, UInt32 reason );
    bool SendAppEnvelope( CDRNPeerLink* link, UInt32 fromPeer, UInt32 toPeer, UInt8 flags, UInt8 lane, const void* data, UInt32 dataSize );
    /** To a member, on behalf of another one: not when it is too slow for what it gets already */
    void ForwardAppMessage( const CMember& member, UInt32 fromPeer, UInt32 toPeer, UInt8 flags, UInt8 lane, const void* data, UInt32 dataSize );
    bool SendOverLeader( UInt32 toPeer, UInt8 flags, UInt8 lane, const void* data, UInt32 dataSize );
    void DeliverAppMessage( UInt32 fromPeer, UInt32 toPeer, UInt8 lane, const UInt8* data, UInt32 dataSize );
    void CloseSession( UInt32 reason, bool notify, const CORE::CString& text = CORE::CString::Empty );
    void FailJoin( const CORE::CString& reason );
    void Emit( const CORE::CEvent& eventid, CORE::CICloneable* eventData = GUCEF_NULL );
    void EmitMemberEvent( const CORE::CEvent& eventid, const CMember& member, UInt32 reason );
    bool IsLinkAllowed( const CDRNPeerLink& link ) const;
    void SetRecorder( CDRNSessionRecorder* recorder );

    /** Every message sent or received over a link of the session, for the recorder */
    void OnLinkTraffic( const CDRNPeerLink& link, bool outgoing, UInt8 lane, UInt8 msgClass, UInt32 opcode,
                        const void* part1, UInt32 size1, const void* part2, UInt32 size2, UInt8 packetKind );
    CDRNPeerLink* GetSequencerLink( void ) const;
    void PublishLatency( UInt64 nodeNow );

    CDRNNode* m_node;
    CInternalObserver m_observer;
    CDRNSessionSettings m_settings;
    TSessionState m_state;
    TDRNTopology m_topology;
    UInt32 m_localPeerId;
    UInt32 m_sequencerPeerId;
    UInt32 m_nextPeerId;
    UInt64 m_sessionEpoch;              /**< the sequencer's node clock when the session started */
    UInt64 m_joinDeadline;
    CDRNConnectorPtr m_joinConnector;
    CDRNPeerLinkPtr m_sequencerLink;
    TMemberVector m_members;            /**< indexed by peer id */
    UInt32 m_memberCount;
    CDRNMeshLinks* m_meshLinks;         /**< the links between members */
    CDRNLeadershipUsers* m_leadershipUsers;
    CDRNRosterService* m_rosterService;
    CDRNFigureService* m_figureService;
    CDRNReconnector* m_reconnector;
    CDRNMemberVoteService* m_memberVoteService;
    CDRNLeaderService* m_leaderService;
    CIDRNSessionPart* m_parts[ PartCount ];     /**< the five above by TSessionPart, for what all of them are told and the messages */
    UInt32 m_forwardRun;                /**< of the FORWARDED messages of this member */
    UInt32 m_forwardNumber;
    UInt64 m_heldSessionTime;           /**< without a link with the leader: the session time when it was lost ... */
    UInt64 m_heldSessionTimeSince;      /**< ... and the node clock then, 0 with a link */
    UInt64 m_sessionTimeFloor;          /**< what the session time was when the leader changed: it does not go back */
    UInt32 m_epochPeerId;               /**< whose clock m_sessionEpoch is of, 0 when it is of no leader yet */
    bool m_hasMemberList;               /**< the host gave the list of members after JOINED */
    THeldAppMessageVector m_heldAppMessages;
    UInt32 m_heldAppBytes;
    UInt32 m_closeReason;
    CORE::CString m_closeText;
    CIDRNSessionComponent* m_components[ DRN_MSGCLASS_COUNT ];
    CDRNReplicator* m_replicator;
    CDRNBulkTransferManager* m_bulkTransfers;
    CDRNResourceSessionComponent* m_resources;
    CDRNLockstep* m_lockstep;
    CDRNDataGrid* m_latencyGrid;
    UInt64 m_nextLatencyPublish;
    CORE::CDynamicBuffer m_txBuffer;
    CDRNAppMessageEventData m_appMessageEvent;
    CDRNSessionRecorder* m_recorder;
    CDRNSessionLifetimePtr m_lifetime;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNSESSION_H ? */
