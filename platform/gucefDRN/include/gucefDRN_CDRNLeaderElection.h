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

#ifndef GUCEF_DRN_CDRNLEADERELECTION_H
#define GUCEF_DRN_CDRNLEADERELECTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNELECTIONOUTPUT_H
#include "gucefDRN_CDRNElectionOutput.h"
#define GUCEF_DRN_CDRNELECTIONOUTPUT_H
#endif /* GUCEF_DRN_CDRNELECTIONOUTPUT_H ? */

#ifndef GUCEF_DRN_CDRNLEADERAGGREGATE_H
#include "gucefDRN_CDRNLeaderAggregate.h"
#define GUCEF_DRN_CDRNLEADERAGGREGATE_H
#endif /* GUCEF_DRN_CDRNLEADERAGGREGATE_H ? */

#ifndef GUCEF_DRN_CDRNLEADERCHECK_H
#include "gucefDRN_CDRNLeaderCheck.h"
#define GUCEF_DRN_CDRNLEADERCHECK_H
#endif /* GUCEF_DRN_CDRNLEADERCHECK_H ? */

#ifndef GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H
#include "gucefDRN_CDRNLeaderElectionSettings.h"
#define GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H
#endif /* GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNLEADERFETCH_H
#include "gucefDRN_CDRNLeaderFetch.h"
#define GUCEF_DRN_CDRNLEADERFETCH_H
#endif /* GUCEF_DRN_CDRNLEADERFETCH_H ? */

#ifndef GUCEF_DRN_CDRNLEADERROSTER_H
#include "gucefDRN_CDRNLeaderRoster.h"
#define GUCEF_DRN_CDRNLEADERROSTER_H
#endif /* GUCEF_DRN_CDRNLEADERROSTER_H ? */

#ifndef GUCEF_DRN_CDRNLEADERVIEW_H
#include "gucefDRN_CDRNLeaderView.h"
#define GUCEF_DRN_CDRNLEADERVIEW_H
#endif /* GUCEF_DRN_CDRNLEADERVIEW_H ? */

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

/**
 *  One round of the election of a leader, from VIEW to CHECK, as pure logic: messages and the time go in, messages and
 *  a result come out. No session, no network, no clock and no randomness of its own. CDRNLeaderService drives it.
 *
 *  - Every member sends its VIEW, then the BALLOT that follows from the VIEWs it has, then its NUMBER. A step ends when
 *    all members that are heard sent theirs, at the latest one, two and three times gatherMs after Begin(). What a member
 *    lacks and another one has it fetches there.
 *  - Who sent all three is a participant. With S the sum of the numbers of all participants the one with the highest
 *    ( number + S ) modulo 2^32 is the aggregator, of equal ones that with the lowest peer id. Its AGGREGATE fixes the set
 *    of ballots and numbers that count; the result follows from the set, and every member computes it again.
 *  - A member accepts one aggregate, of which its CHECK gives the digest and whether it adds up. There is a winner when a
 *    quorum of the roster accepted the same one. Two members that report a mismatch, or one when there is only one to
 *    check the aggregator, make the round fail, and so does voteTimeoutMs without an aggregate or without a quorum.
 *  - When as many members as could make another quorum, but for one, accepted another aggregate, one vote more than the
 *    quorum is needed: a member that names different aggregates to different members does not make two leaders.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeaderElection
{
    public:

    enum TPhase
    {
        PHASE_IDLE = 0          ,   /**< before Begin() */
        PHASE_VIEWS             ,
        PHASE_BALLOTS           ,
        PHASE_NUMBERS           ,
        PHASE_CHECKS            ,
        PHASE_DONE              ,   /**< there is a winner: GetWinner() */
        PHASE_FAILED                /**< a new round is needed, or the election failed */
    };

    CDRNLeaderElection( void );

    ~CDRNLeaderElection();

    /**
     *  Who may not do what in the rounds from the next one on. This member leaves them out of the members it hears in its
     *  VIEW: who is not heard by a quorum is no candidate, so that the result follows from the aggregate alone also when
     *  not all members exclude the same ones.
     *  @param caught           does not aggregate, is no candidate, its list does not count; its CHECK does
     *  @param notElectable     is no candidate
     */
    void SetExclusions( const TDRNPeerIdVector& caught, const TDRNPeerIdVector& notElectable );

    /**
     *  What follows from this round for the next one, the exclusions of this round included. Caught is the author of an
     *  aggregate that does not add up by itself, and who sent a number that does not fit its commitment. Not electable is
     *  who sent a VIEW and no number.
     */
    void GetNextExclusions( TDRNPeerIdVector& caught, TDRNPeerIdVector& notElectable ) const;

    /**
     *  Begins a round.
     *  @param sessionName  for the commitments
     *  @param ownView      complete but for the commitment
     *  @param number       drawn by the caller, from 1 to 4294967295
     *  @param salt         DRN_LEADER_SALT_SIZE random bytes
     */
    void Begin( const CORE::CString& sessionName            ,
                const CDRNLeaderElectionSettings& settings  ,
                UInt32 localPeerId                          ,
                const CDRNLeaderRoster& roster              ,
                UInt32 term                                 ,
                const CDRNLeaderView& ownView               ,
                UInt32 number                               ,
                const UInt8* salt                           ,
                UInt64 nowMs                                );

    /**
     *  A message VIEW, BALLOT, NUMBER, FETCH, AGGREGATE or CHECK of this term and roster version.
     *  @param fromPeerId   who sent it, also when another member passed it on
     *  @return false when it cannot be: it is of another round, says another thing than the sender said before, or is the
     *          message of a third member that was not asked for
     */
    bool OnMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader, UInt64 nowMs );

    void OnTime( UInt64 nowMs );

    /** The next message to send, until it returns false */
    bool TakeOutput( CDRNElectionOutput& output );

    /**
     *  There is a result that lacks one vote and the witness has one (CDRNLeaderRoster::IsWitnessCounted()). It is so on
     *  every member that accepted the result, and each of them needs the answer. The round waits voteTimeoutMs for it
     */
    bool NeedsWitness( void ) const;

    void OnWitnessVote( UInt32 term, const UInt8* digest, bool isGiven, UInt64 nowMs );

    /** A CHECK that comes late can still turn PHASE_DONE into PHASE_FAILED */
    TPhase GetPhase( void ) const;

    UInt32 GetTerm( void ) const;

    /** 0 before PHASE_DONE */
    UInt32 GetWinner( void ) const;

    /**
     *  The aggregate this node accepted, with the result; or, in PHASE_DONE, the one that a quorum of the others accepted.
     *  Without content before there is one
     */
    const CDRNLeaderAggregate& GetAggregate( void ) const;

    /** The CHECKs for the digest of that aggregate in ascending order of peer id, its own included when it accepted it */
    const TDRNLeaderCheckVector& GetChecks( void ) const;

    private:

    CDRNLeaderElection( const CDRNLeaderElection& src );
    CDRNLeaderElection& operator=( const CDRNLeaderElection& src );

    /** What this member has of a member, itself included */
    class CMember
    {
        public:

        UInt32 peerId;
        bool isHeard;                       /**< the steps wait for it */
        bool isCaught;
        bool hasView;
        bool hasDirectView;                 /**< the member itself sent one, maybe another one than view */
        bool hasBallot;
        bool isBallotDirect;
        bool hasNumber;
        bool isNumberDirect;
        bool isNumberGood;                  /**< it fits the commitment in view */
        bool isNumberFalse;                 /**< the member itself sent one that does not fit the commitment it sent */
        bool wasComplete;                   /**< all three were here when the step of the numbers ended */
        bool hasCheck;
        UInt32 fetchesServed;
        CDRNLeaderView view;
        CDRNLeaderViewReference viewReference;
        CDRNLeaderBallot ballot;
        CDRNLeaderNumber number;
        CDRNLeaderCheck check;
        UInt8 directViewDigest[ DRN_LEADER_DIGEST_SIZE ];

        CMember( void );

        bool IsComplete( void ) const;
    };
    typedef GUCEF::vector< CMember > TMemberVector;

    /** A question for the messages of a member */
    class CFetch
    {
        public:

        UInt32 ofPeerId;
        UInt32 toPeerId;
        bool isAnswered;
        UInt32 count;                       /**< how often it was asked */
        UInt64 askedMs;

        CFetch( void );
    };
    typedef GUCEF::vector< CFetch > TFetchVector;

    /** An aggregate that came in, or that another member was asked for */
    class COffer
    {
        public:

        bool isHere;
        bool isDirect;                      /**< of its author */
        bool doesAddUp;                     /**< by itself */
        UInt8 digest[ DRN_LEADER_DIGEST_SIZE ];
        TDRNPeerIdVector asked;
        CDRNLeaderAggregate aggregate;

        COffer( void );
    };
    typedef GUCEF::vector< COffer > TOfferVector;

    typedef GUCEF::vector< CDRNElectionOutput > TOutputVector;

    CMember* FindMember( UInt32 peerId );
    const CMember* FindMember( UInt32 peerId ) const;

    bool OnView( UInt32 fromPeerId, const CDRNLeaderView& view );
    bool OnBallot( UInt32 fromPeerId, const CDRNLeaderBallot& ballot );
    bool OnNumber( UInt32 fromPeerId, const CDRNLeaderNumber& number );
    bool OnFetch( UInt32 fromPeerId, const CDRNLeaderFetch& fetch );
    bool OnAggregate( UInt32 fromPeerId, const CDRNLeaderAggregate& aggregate );
    bool OnCheck( UInt32 fromPeerId, const CDRNLeaderCheck& check );

    bool IsOfThisRound( UInt32 term, UInt32 rosterVersion ) const;
    bool IsAsked( UInt32 ofPeerId, UInt32 toPeerId ) const;
    void CheckNumber( CMember& member ) const;
    void SetView( CMember& member, const CDRNLeaderView& view ) const;
    bool AreNumbersComplete( UInt64 nowMs );

    /** Goes on as far as the messages and the time allow */
    void Advance( UInt64 nowMs );
    void SendBallot( void );
    void SendNumber( void );
    void EndNumbers( UInt64 nowMs );
    void Resolve( UInt64 nowMs );
    void Fail( const char* reason );

    /** Whether a BALLOT names this VIEW of the member */
    static bool IsViewNamed( const CDRNLeaderBallot& ballot, UInt32 peerId, const CDRNLeaderViewReference* reference );

    /** The VIEW of a member that the most ballots name, NULL when it is the one that is here or none is named */
    const CDRNLeaderViewReference* GetBetterView( const CMember& member ) const;

    /** Whether the holder is known to have messages of the member that this node lacks */
    static bool HasWhatIsMissing( const CMember& holder, const CMember& member, const CDRNLeaderViewReference* betterView );

    bool CanBeFetched( const CMember& member ) const;

    /**
     *  Asks for what is missing, again after a while when the one asked did not have it yet either. False when no answer
     *  can still come
     */
    bool FetchMissing( UInt64 nowMs );
    void FetchAggregates( UInt64 nowMs );

    UInt32 GetAggregator( void ) const;
    static UInt32 GetAggregator( const TDRNLeaderParticipantVector& participants );
    void SendAggregate( UInt64 nowMs );
    bool ComputeResult( const CDRNLeaderAggregate& aggregate, CDRNRunoffResult& result ) const;

    /** Whether an aggregate adds up by itself; code and who is concerned otherwise */
    bool DoesAddUp( const CDRNLeaderAggregate& aggregate, CDRNLeaderCheck& check ) const;

    /** ... and with what this member knows */
    void Examine( const CDRNLeaderAggregate& aggregate, CDRNLeaderCheck& check ) const;

    /** Whether the aggregate has all the members this node could name as participants */
    bool IsCovering( const CDRNLeaderAggregate& aggregate, bool isNumberNeeded ) const;

    COffer* FindOffer( const UInt8* digest );

    /** Whether the author sent the aggregate itself, and before that its number to all as everybody has to */
    bool IsOfferInOrder( const COffer& offer ) const;

    /** The aggregate to accept, NULL while a better one can come */
    COffer* ChooseOffer( UInt64 nowMs );
    void Accept( COffer& offer, UInt64 nowMs );
    void SetResult( const COffer& offer );

    /** Takes the aggregate a quorum of the others accepted when this member accepted another one or none */
    void FollowQuorum( UInt64 nowMs );

    /** Counts the CHECKs for the result */
    void Tally( UInt64 nowMs );
    UInt32 CountVotes( const UInt8* digest ) const;
    bool AreAllChecksHere( void ) const;

    template < class T >
    void Send( UInt32 toPeerId, UInt32 opcode, const T& message );

    CORE::CString m_sessionName;
    CDRNLeaderRoster m_roster;
    UInt32 m_localPeerId;
    UInt32 m_gatherMs;
    UInt32 m_voteTimeoutMs;
    TPhase m_phase;
    UInt32 m_term;
    UInt64 m_beginMs;
    UInt64 m_phaseMs;                       /**< when the phase began */
    UInt64 m_newsMs;                        /**< when the last message with a VIEW, BALLOT or NUMBER came */
    UInt64 m_fetchMs;                       /**< when the first question went out */
    UInt64 m_acceptedMs;
    UInt64 m_witnessMs;                     /**< since when the vote of the witness is needed */
    bool m_isNumbersEnded;
    bool m_hasAccepted;
    bool m_hasResult;
    bool m_isWitnessNeeded;
    bool m_isWitnessAnswered;
    bool m_isWitnessGiven;
    UInt32 m_number;
    UInt8 m_salt[ DRN_LEADER_SALT_SIZE ];
    UInt8 m_digest[ DRN_LEADER_DIGEST_SIZE ];   /**< of m_aggregate */
    TMemberVector m_members;                /**< of the roster, in ascending order of peer id */
    TFetchVector m_fetches;
    TOfferVector m_offers;
    TOutputVector m_outputs;
    UInt32 m_outputsTaken;
    CDRNLeaderAggregate m_aggregate;
    TDRNLeaderCheckVector m_checks;
    TDRNPeerIdVector m_caught;
    TDRNPeerIdVector m_notElectable;
    TDRNPeerIdVector m_roundCaught;         /**< by the aggregates of this round */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERELECTION_H ? */
