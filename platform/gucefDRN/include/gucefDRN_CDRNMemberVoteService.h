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

#ifndef GUCEF_DRN_CDRNMEMBERVOTESERVICE_H
#define GUCEF_DRN_CDRNMEMBERVOTESERVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CIDRNSESSIONPART_H
#include "gucefDRN_CIDRNSessionPart.h"
#define GUCEF_DRN_CIDRNSESSIONPART_H
#endif /* GUCEF_DRN_CIDRNSESSIONPART_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERVOTE_H
#include "gucefDRN_CDRNMemberVote.h"
#define GUCEF_DRN_CDRNMEMBERVOTE_H
#endif /* GUCEF_DRN_CDRNMEMBERVOTE_H ? */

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

class CDRNLeaderRoster;
class CDRNSession;

/**
 *  Asks the members what to do about missing ones, or a question of the application, and carries out what a majority
 *  decides (messages MEMBER_VOTE and MEMBER_VOTE_CAST): with CDRNRosterService::DropMembers() or CDRNSession::CloseByVote().
 *
 *  The leader opens the questions, one at a time, and every member counts the votes itself. A question about missing members
 *  is opened when one of them is missing for askAfterMs and names all who are missing then. It ends without a result when the
 *  missing members or the voters are others, or after askAgainMs; the next one is opened when voters that could decide it
 *  confirmed that they hold no result of it (a MEMBER_VOTE_CAST with NoResultChoice answers a MEMBER_VOTE that is not
 *  decided). A result counts when this member counted it, when the leader tells it, or when so many voters tell it that they
 *  could have decided it.
 *
 *  Without a leader (OnElectionFailed(), or the other one of two members leading) every member asks by itself, without the
 *  choices that drop. Each side that no majority is possible in for undecidedAfterMs carries out undecidedChoice.
 *
 *  Of two members with a vote of which one is missing the vote of the other one suffices. With TWOMEMBERS_CONTINUE that one
 *  drops the missing one after askAfterMs, taking over the leadership first when it was the other's.
 *
 *  The effects are carried out in OnPartTick() and OnPartMessage(), so the users of the leadership are called on the thread
 *  that works the node, whatever thread casts the vote.
 */
class GUCEF_DRN_EXPORT_CPP CDRNMemberVoteService : public CIDRNSessionPart
{
    public:

    /** The place of a choice in MEMBER_VOTE_CAST that says: this member holds no result of the question */
    static const UInt32 NoResultChoice = 0xFFFFFFFF;

    /** Set in the id of a question that every member asked by itself, there being no leader */
    static const UInt32 LocalVoteIdFlag = 0x80000000;

    explicit CDRNMemberVoteService( CDRNSession& session );

    virtual ~CDRNMemberVoteService();

    /** Leader: a question of the application. False when another one is open, or it cannot be asked */
    bool Open( const CORE::CString& subject, const TDRNMemberVoteChoiceVector& choices );

    /** The vote of the local member */
    bool Cast( UInt32 voteId, const CORE::CString& choiceName );

    /** There is no leader and no round gives one: the members are asked without the choice to drop */
    void OnElectionFailed( void );

    virtual bool OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartTick( UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberRemoved( UInt32 peerId, UInt32 reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberLinkUp( UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    // by peer id, which comes from the network and is never an index

    typedef GUCEF::map< UInt32, UInt64 > TMissingTimeMap;
    typedef GUCEF::map< UInt32, CDRNMemberVoteCast > TCastMap;
    typedef GUCEF::map< UInt32, CDRNMemberVoteResult > TResultMap;

    static bool Contains( const TDRNPeerIdVector& peerIds, UInt32 peerId );
    static bool IsOffering( const TDRNMemberVoteChoiceVector& choices, CDRNMemberVoteChoice::TEffect effect );
    static bool AreChoicesValid( const TDRNMemberVoteChoiceVector& choices );
    static void WithoutDrop( const TDRNMemberVoteChoiceVector& choices, TDRNMemberVoteChoiceVector& remaining );

    // what the members are

    const CDRNLeaderRoster& GetRoster( void ) const;
    bool HasVote( UInt32 peerId ) const;
    void GetRosterVoters( TDRNPeerIdVector& voters ) const;
    void GetMissingPeers( TDRNPeerIdVector& peerIds ) const;
    /** Of two members with a vote exactly one is among the given ones */
    bool GetLostVoter( const TDRNPeerIdVector& missing, UInt32& peerId ) const;
    UInt32 GetVotesNeeded( const TDRNPeerIdVector& missing ) const;
    bool IsReachable( UInt32 peerId ) const;
    bool IsMajorityPossible( void ) const;
    bool IsDropPossibleHere( void ) const;
    bool IsBusy( void ) const;
    bool IsMissingLongEnough( UInt32 peerId ) const;

    // the question

    void SyncTerm( void );
    void TrackMissing( UInt64 elapsed );
    UInt32 NextVoteId( void );
    void StartQuestion( const CDRNMemberVoteInfo& question, bool isLocal );
    void GetQuestionHere( CDRNMemberVoteInfo& info ) const;
    void AskAboutMissing( void );
    void AskWithoutLeader( void );
    void UpkeepQuestion( void );
    void Decide( void );
    void Conclude( const CDRNMemberVoteResult& result, bool isToBeTold );
    /** The question ends here without a result */
    void Withdraw( void );
    /** Leader: the question ends without a result, and the next one waits for the members to confirm that */
    void CloseUndecided( void );
    void CheckClosed( void );
    void CheckUndecided( UInt64 elapsed );
    void CarryOutDrop( void );

    // two members

    void CheckTwoMembers( void );
    void StartTakeOver( void );
    void TakeOverRound( void );
    void ContinueTakeOver( void );
    void GiveUpTakeOver( void );

    // messages

    bool OnQuestion( UInt32 fromPeerId, CDRNWireReader& reader );
    bool OnResult( UInt32 fromPeerId, CDRNWireReader& reader );
    bool OnCast( UInt32 fromPeerId, CDRNWireReader& reader );
    bool IsResultSound( const CDRNMemberVoteResult& result, UInt32 votesNeeded ) const;
    void SendQuestion( UInt32 toPeerId );
    void SendResult( UInt32 toPeerId, const CDRNMemberVoteResult& result );
    void SendCast( UInt32 toPeerId, UInt32 voteId, UInt32 choice );
    void Send( UInt32 toPeerId, UInt32 opcode, const CORE::CDynamicBuffer& payload );

    void EmitProgress( void );
    void EmitEnded( const CDRNMemberVoteResult& result );

    CDRNMemberVoteService( const CDRNMemberVoteService& src );
    CDRNMemberVoteService& operator=( const CDRNMemberVoteService& src );

    CDRNSession* m_session;
    UInt32 m_term;                          /**< of the roster, as last seen */
    UInt64 m_workTime;                      /**< microseconds this node worked, a long pause between two ticks does not count */
    UInt64 m_lastTick;
    TMissingTimeMap m_missingFor;           /**< the missing members and for how long */

    CDRNMemberVote m_vote;                  /**< the question, when m_isOpen */
    bool m_isOpen;
    bool m_isLocal;                         /**< asked by this member itself, there being no leader */
    bool m_hasOwnVote;
    UInt32 m_ownChoice;
    UInt64 m_openedAt;
    UInt64 m_resendAt;
    TDRNPeerIdVector m_askedMissing;        /**< the members the question names */
    TDRNPeerIdVector m_askedVoters;         /**< those of the roster when it was opened */
    TDRNPeerIdVector m_reportedMissing;     /**< who the leader last asked about, and is not heard here */
    UInt32 m_reportedVersion;               /**< of the roster there was then */
    UInt32 m_voteCounter;
    TCastMap m_earlyCasts;                  /**< per sender the last vote on a question that is not known yet */
    TResultMap m_assertions;                /**< per sender the last result it told */

    UInt32 m_endedVoteId;                   /**< the last question of a leader that ended here */
    CDRNMemberVoteResult m_endedResult;

    UInt32 m_closingVoteId;                 /**< leader: the question that waits for confirmation, 0 for none */
    CDRNMemberVoteResult m_closingResult;
    TDRNPeerIdVector m_closingMissing;
    TDRNPeerIdVector m_confirmed;
    UInt64 m_closingResendAt;

    UInt64 m_nextAskAt;                     /**< about the same missing members not before this */
    TDRNPeerIdVector m_lastAsked;
    bool m_isElectionFailed;
    UInt64 m_noMajorityTime;

    TDRNPeerIdVector m_toDrop;              /**< decided on, the leader carries it out */
    bool m_isDropGiven;                     /**< the roster service has it */

    UInt64 m_holdAloneUntil;                /**< the application asked about going on alone */
    bool m_isTakingOver;
    bool m_isTaken;                         /**< the users of the leadership took over, they may not be ready */
    bool m_isAloneFailed;
    UInt32 m_oldLeaderPeerId;
    UInt32 m_takeOverRounds;
    UInt64 m_takeOverDeadline;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNMEMBERVOTESERVICE_H ? */
