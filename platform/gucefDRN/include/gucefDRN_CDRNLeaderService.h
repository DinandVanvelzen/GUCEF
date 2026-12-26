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

#ifndef GUCEF_DRN_CDRNLEADERSERVICE_H
#define GUCEF_DRN_CDRNLEADERSERVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CIDRNSESSIONPART_H
#include "gucefDRN_CIDRNSessionPart.h"
#define GUCEF_DRN_CIDRNSESSIONPART_H
#endif /* GUCEF_DRN_CIDRNSESSIONPART_H ? */

#ifndef GUCEF_DRN_CDRNCONNECTOR_H
#include "gucefDRN_CDRNConnector.h"
#define GUCEF_DRN_CDRNCONNECTOR_H
#endif /* GUCEF_DRN_CDRNCONNECTOR_H ? */

#ifndef GUCEF_DRN_CDRNLEADERELECTION_H
#include "gucefDRN_CDRNLeaderElection.h"
#define GUCEF_DRN_CDRNLEADERELECTION_H
#endif /* GUCEF_DRN_CDRNLEADERELECTION_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSUSPICION_H
#include "gucefDRN_CDRNLeaderSuspicion.h"
#define GUCEF_DRN_CDRNLEADERSUSPICION_H
#endif /* GUCEF_DRN_CDRNLEADERSUSPICION_H ? */

#ifndef GUCEF_DRN_CDRNLEADERTAKEOVER_H
#include "gucefDRN_CDRNLeaderTakeOver.h"
#define GUCEF_DRN_CDRNLEADERTAKEOVER_H
#endif /* GUCEF_DRN_CDRNLEADERTAKEOVER_H ? */

#ifndef GUCEF_DRN_CDRNLEADERTAKEOVERACK_H
#include "gucefDRN_CDRNLeaderTakeOverAck.h"
#define GUCEF_DRN_CDRNLEADERTAKEOVERACK_H
#endif /* GUCEF_DRN_CDRNLEADERTAKEOVERACK_H ? */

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

class CIDRNElectionWitness;
class CDRNSession;

/**
 *  Changes the leader of a session: suspicion, the rounds of the election (CDRNLeaderElection), the hand-over, taking over
 *  and going on (messages SUSPECT to HAND_OVER). It calls the users of the leadership and CDRNSession::BecomeLeader() or
 *  FollowLeader().
 *
 *  What excludes two leaders that both lead:
 *  - A member names one result per term (CDRNLeaderElection) and begins no term twice. A winner goes on only with the
 *    promise (TAKEOVER_ACK) of a quorum of the members, within takeOverTimeoutMs.
 *  - A member that promised follows nobody of a lower term, and promises again only in a higher term, after the time in
 *    which the one it promised to can go on.
 *  - A leader that hears fewer members than CDRNLeaderRoster::GetLeaderMinimum(), of the roster that holds or of the
 *    version under way, suspends the users. It goes on only in a
 *    new term, with the promise of so many members (a TAKEOVER without a digest).
 *  - A new leader waits until the one before has found out that it lost its members. It does not wait for one that said
 *    that it stopped, unless a member that promises had promised another one since: that one can lead as well, in a term
 *    this member knows nothing of. The same goes for a leader that goes on, which needs a quorum then.
 *  - All count on the same times, those of the roster (CDRNLeaderRoster::suspectAfterMs). A leader goes by its clock, not
 *    by the time in which its node worked.
 *  - Who takes part in a later term consents to no roster of the leader before.
 *  - The vote of the witness is a lease: a leader that needs it asks for it again and again, and suspends without it. One
 *    that is elected with it waits until the lease of a leader before it is over.
 *
 *  Who missed a change follows the leader of a later term when enough of the members it knows name that leader: the RESUME
 *  itself is the word of one member only.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeaderService : public CIDRNSessionPart
{
    public:

    explicit CDRNLeaderService( CDRNSession& session );

    virtual ~CDRNLeaderService();

    /** A user of the leadership or the application finds the leader useless */
    void Suspect( const CORE::CString& reason );

    /** Leader: hands the leadership over. False when there is nobody who can take it, or a change is under way */
    bool HandOver( void );

    /** The same, and the session is left when another member leads, or when none does in time */
    bool HandOverAndLeave( void );

    /** A round is under way or the next one is about to begin */
    bool IsElecting( void ) const;

    /** This member is elected and its users prepare */
    bool IsTakingOver( void ) const;

    /** The member is the one this member promised to follow: it may send data, also over a standby link */
    bool IsLeaderToBe( UInt32 peerId ) const;

    /** The leadership goes on with this leader: joining is possible, and what is sent to it is of use */
    bool IsLed( void ) const;

    /** This member took part in a term after that of its roster: it can have promised to follow another leader */
    bool IsPastRoster( void ) const;

    /** The term of the round under way, at least that of the roster */
    UInt32 GetTerm( void ) const;

    /** The link with the leader closed */
    void OnLeaderLinkLost( void );

    /** The leader left in good order. False: nobody takes over, the session ends */
    bool OnLeaderLeft( void );

    /** A member that is not the leader said that it leaves, to this member that does not lead */
    void OnOtherLeft( UInt32 peerId );

    /** The witness of elections, NULL for none. Not owned */
    void SetWitness( CIDRNElectionWitness* witness );
    CIDRNElectionWitness* GetWitness( void ) const;

    void OnWitnessVote( UInt32 term, const UInt8* digest, bool isGiven );

    virtual bool OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartTick( UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberRemoved( UInt32 peerId, UInt32 reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberLinkUp( UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum TState
    {
        STATE_LED = 0       ,   /**< no round: there is a leader, or no quorum that misses it */
        STATE_VOTING        ,   /**< a round is under way */
        STATE_WAITING       ,   /**< another member is elected, its RESUME has to come */
        STATE_TAKING_OVER   ,   /**< this member is elected, or the leader goes on in a new term */
        STATE_PAUSE         ,   /**< between two rounds */
        STATE_FAILED            /**< maxRounds without a result */
    };

    /** What another member said, by its messages of the term of the roster and later ones */
    class CPeer
    {
        public:

        bool isSuspecting;          /**< it does not hear the leader, or takes part in a round */
        bool isLeaderStopped;       /**< it says that the leader stopped by itself */
        UInt32 rosterVersion;       /**< the one it has, 0 = not known */
        UInt32 electionTerm;        /**< the highest term of its messages of a round */
        UInt32 jumps;               /**< rounds that ended here because of a later term of this member */
        UInt32 ledTerm;             /**< the leadership it follows ... */
        UInt32 ledBy;               /**< ... and whose it is */
        bool isDeparted;            /**< leader: it is in a later term than this leadership */
        UInt32 offeredVersion;      /**< of the roster that was sent to it */
        UInt64 resumeSentMs;        /**< when RESUME was sent to it */
        UInt32 knownTerm;           /**< leader: the last term it said that it follows this member in */
        UInt32 heldCount;           /**< its messages in m_held */

        CPeer( void );
    };

    /** A message of a round that did not begin here yet */
    class CHeldMessage
    {
        public:

        UInt32 fromPeerId;
        UInt32 opcode;
        UInt32 term;
        CORE::CDynamicBuffer payload;

        CHeldMessage( void );
    };

    typedef GUCEF::map< UInt32, CPeer > TPeerMap;
    typedef GUCEF::vector< CHeldMessage > THeldMessageVector;

    CDRNLeaderService( const CDRNLeaderService& src );
    CDRNLeaderService& operator=( const CDRNLeaderService& src );

    const CDRNLeaderRoster& GetRoster( void ) const;

    /** There is a roster, kept by the roster service, that names this member */
    bool CanTakePart( void ) const;
    bool HasParts( void ) const;
    bool IsHeard( UInt32 peerId ) const;
    bool IsLeaderHeard( void ) const;
    CPeer* GetPeer( UInt32 peerId );
    const CPeer* FindPeer( UInt32 peerId ) const;
    bool IsPlausibleTerm( UInt32 term ) const;

    void SendSuspicion( UInt32 toPeerId, CDRNLeaderSuspicion::TState state );
    void Refuse( UInt32 toPeerId, UInt32 term );
    void SendRosterTo( UInt32 peerId );
    void SendResumeTo( UInt32 peerId );
    void Say( UInt32 toPeerId, UInt32 opcode, const CORE::CDynamicBuffer& payload );

    bool OnSuspicion( UInt32 fromPeerId, CDRNWireReader& reader );
    bool OnRoundMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader );
    bool OnTakeOver( UInt32 fromPeerId, CDRNWireReader& reader );
    bool OnTakeOverAck( UInt32 fromPeerId, CDRNWireReader& reader );
    bool OnResume( UInt32 fromPeerId, CDRNWireReader& reader );
    bool OnHandOver( UInt32 fromPeerId, CDRNWireReader& reader );
    void OnOfferedRoster( UInt32 fromPeerId, const CDRNLeaderRoster& roster );

    void StartSuspecting( const CORE::CString& reason, bool isStalled );
    void CheckSuspicion( void );
    void CheckLeadership( void );
    void CheckLaterLeadership( void );
    void CheckFollowers( void );
    void SayFollowing( void );
    void CheckRebalance( void );
    void CheckStart( void );
    void CheckNewcomer( void );

    /** The other one of two members that went on apart was met and stays: this one links with it, leaves and joins it */
    void CheckOtherSide( void );
    void EndOtherSide( void );

    /** Whether enough members miss the leader, and the roster their round counts over */
    bool IsRoundWanted( CDRNLeaderRoster& ballotRoster ) const;
    void BeginRound( const CDRNLeaderRoster& ballotRoster, UInt32 term );
    void Hold( UInt32 fromPeerId, UInt32 opcode, UInt32 term, const UInt8* data, UInt32 dataSize );
    void ReleaseHeld( void );
    void Advance( void );
    void FlushElection( void );
    void OnRoundFailed( const char* reason );
    void LeaveOut( UInt32 peerId );
    void EndRounds( void );
    void OnTermOfRoster( UInt32 term );
    void AskWitness( UInt32 term, UInt32 winnerPeerId, const UInt8* digest );

    /** Asks for the same vote again while the leadership needs it */
    void KeepWitnessLease( void );

    /** Suspends the users of this member and says that it follows the winner */
    void Promise( bool isElected );
    void AnswerTakeOver( void );
    void BeginTakeOver( void );
    void BeginRenewal( void );
    void AdvanceTakeOver( void );
    void CompleteTakeOver( void );
    UInt64 GetSafeWaitMs( void ) const;

    /**
     *  Elected, or going on as the leader: nobody else leads any more. The leader before said so or is this member, and no
     *  other one can have been elected since; or the time in which a leader finds out by itself is over
     */
    bool IsOldLeaderDone( UInt64 now ) const;
    bool HasPromisedOther( UInt32 peerId ) const;
    void SayHandOver( UInt32 toPeerId );
    void GetHeard( TDRNPeerIdVector& heard, bool withDeparted ) const;

    /**
     *  Leader: whether these members, and so many votes of the witness, are enough for it to go on; or are a quorum. Also in
     *  the version of the roster under way: members that have it can elect with that one
     */
    bool IsEnough( const TDRNPeerIdVector& peerIds, UInt32 witnessVotes, bool withQuorum ) const;
    bool IsConfirmed( UInt32 term, UInt32 leaderPeerId ) const;
    bool IsWitnessLeaseValid( void ) const;
    void TellChange( UInt32 oldLeaderPeerId, bool wasLeader, bool isPlanned, const CDRNLeaderTakeOver& result );
    void LeaveNow( UInt32 reason );
    UInt64 Random( UInt64 limit ) const;

    CDRNSession* m_session;
    CDRNLeaderElection* m_election;     /**< a new one for every session */
    CIDRNElectionWitness* m_witness;

    TState m_state;
    UInt64 m_nodeNow;                   /**< the clock of the node in microseconds, of the last tick */
    UInt64 m_workUs;                    /**< the time in which this node worked, which the rounds go by */
    UInt64 m_nowMs;                     /**< the same in milliseconds */
    UInt64 m_stateMs;                   /**< since when the state holds */
    UInt64 m_pauseMs;                   /**< the length of STATE_PAUSE */
    UInt32 m_rosterTerm;                /**< of the roster at the last tick: another one can be made by a member vote */
    UInt32 m_term;                      /**< the highest term this member took part in */
    UInt32 m_promisedTerm;              /**< the highest term in which it promised to follow a leader ... */
    UInt32 m_promisedTo;                /**< ... and which one, 0 when that one cannot go on any more */
    TDRNPeerIdVector m_promises;        /**< all this member promised to follow since the term of the roster */
    UInt32 m_rounds;                    /**< without a result, since there was a leader */
    bool m_isNobodyElectable;           /**< a round found nobody that can be elected */

    bool m_isSuspecting;                /**< this member misses the leader */
    bool m_isStalled;                   /**< ... because it is of no use, not because it is not heard */
    CORE::CString m_reason;
    UInt64 m_suspectedMs;
    UInt64 m_nextSuspectMs;
    bool m_isLeaderStopped;             /**< the leader said to this member that it stopped */
    bool m_hasLeaderLeft;               /**< ... and left */
    CDRNLeaderTakeOverAck m_leaderBlocks;   /**< of its HAND_OVER */

    TPeerMap m_peers;
    THeldMessageVector m_held;
    UInt32 m_heldBytes;
    TDRNPeerIdVector m_left;            /**< who left while there was no leader to hear it */
    TDRNPeerIdVector m_leftFollowers;   /**< leader: who left in good order as its follower. They can never follow another one */
    CDRNLeaderRoster m_offeredRoster;   /**< a later roster than this member has, by the word of ... */
    TDRNPeerIdVector m_offeredBy;

    CDRNLeaderRoster m_ballotRoster;    /**< of the round: without a leader that stopped */
    TDRNPeerIdVector m_caught;
    TDRNPeerIdVector m_notElectable;
    TDRNPeerIdVector m_notReady;        /**< elected in a round before, and did not go on */

    CDRNLeaderTakeOver m_takeOver;      /**< the one received or sent */
    bool m_hasTakeOver;                 /**< it came before this member had the result */
    UInt64 m_nextTakeOverMs;            /**< when it goes again to who did not answer */
    bool m_isRenewal;                   /**< the leader itself goes on */
    bool m_isOtherPossible;             /**< who promised this member had promised another one, which can lead */
    bool m_isTaken;                     /**< the users have the contributions */
    UInt64 m_takeOverNodeTime;          /**< the clock of the node when it began: a node that stood still goes on in no old term */
    UInt64 m_enoughNodeTime;            /**< ... since when it has enough promises, 0 = it has not */
    UInt64 m_readyMs;                   /**< when there were enough promises, 0 = not yet */
    TDRNLeaderTakeOverAckVector m_acks;

    bool m_isCut;                       /**< leader: suspended by itself, it does not hear enough members */
    bool m_isRenewalWanted;             /**< leader: a member is in a later term and needs a new one */
    bool m_isHandedOver;                /**< leader: it handed over, and does not lead without a new term */
    bool m_isLeaving;
    UInt64 m_handedOverMs;
    UInt64 m_nextRenewalMs;
    UInt64 m_askedMs;                   /**< leader that stopped: since when it hears enough members again and asked them who leads, 0 = not */
    UInt64 m_lastChangeMs;              /**< of the last change of leader ... */
    bool m_wasChanged;                  /**< ... if there was one */
    UInt64 m_deposedMs;                 /**< when this member stopped to be the leader */
    bool m_wasDeposed;
    UInt64 m_betterSinceMs;             /**< since when another member ranks first, 0 = no */

    UInt64 m_nextRankingMs;
    UInt64 m_nextAskMs;                 /**< for the leadership others are in */
    UInt64 m_nextFollowersMs;
    UInt64 m_laterSinceMs;              /**< since when a later leadership is known that is not followed, 0 = none */
    CDRNConnectorPtr m_otherSideConnector;
    CDRNPeerLinkPtr m_otherSideLink;    /**< with the side that stays, while the application has time to hear of it */
    UInt64 m_otherSideToldMs;           /**< since when the application knows, 0 = it does not */
    UInt64 m_nextOtherSideMs;           /**< when the next link with the side that stays is tried */
    UInt64 m_newcomerSinceMs;           /**< since when a member without a place in the roster has no leader, 0 = no */

    bool m_needsWitness;                /**< the leadership rests on the vote of the witness */
    bool m_isWitnessGiven;
    bool m_isWitnessRefused;            /**< it gave its vote to a later term */
    UInt8 m_witnessDigest[ DRN_LEADER_DIGEST_SIZE ];
    UInt32 m_witnessTerm;               /**< the last request, 0 = none */
    UInt32 m_witnessWinner;
    bool m_isWitnessAsked;              /**< the request is not answered. The times are of the clock of the node: */
    UInt64 m_witnessAskedMs;            /**< the oldest request without an answer */
    UInt64 m_witnessSentMs;             /**< the last request */
    UInt64 m_witnessGivenMs;            /**< the first yes in the term */
    UInt64 m_witnessLeaseMs;            /**< until when its vote holds */

    bool m_hasResume;                   /**< leader: m_resumeBlocks are those of its term */
    TDRNLeadershipBlockVector m_resumeBlocks;   /**< leader: of the last RESUME, for members that missed it */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERSERVICE_H ? */
