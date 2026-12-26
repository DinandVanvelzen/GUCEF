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

#ifndef GUCEF_DRN_CDRNMEMBERVOTE_H
#define GUCEF_DRN_CDRNMEMBERVOTE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNMEMBERVOTEINFO_H
#include "gucefDRN_CDRNMemberVoteInfo.h"
#define GUCEF_DRN_CDRNMEMBERVOTEINFO_H
#endif /* GUCEF_DRN_CDRNMEMBERVOTEINFO_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERVOTERESULT_H
#include "gucefDRN_CDRNMemberVoteResult.h"
#define GUCEF_DRN_CDRNMEMBERVOTERESULT_H
#endif /* GUCEF_DRN_CDRNMEMBERVOTERESULT_H ? */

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
 *  Counts the votes on one question to the members. No network, no clock.
 *
 *  A vote for a choice without effect (EFFECT_NONE) can be changed, one for a choice with an effect is final. A choice is
 *  decided on with votesNeeded votes, which is never less than more than half of the voters: so two choices cannot both be
 *  decided on. Peer ids are searched for and never used as an index, as they come from the network.
 */
class GUCEF_DRN_EXPORT_CPP CDRNMemberVote
{
    public:

    CDRNMemberVote( void );

    ~CDRNMemberVote();

    /**
     *  Starts a question, without any vote
     *
     *  @param voters the members with a vote, the missing ones included. votesNeeded of the question is raised to more than
     *         half of them when it is less
     */
    void Begin( const CDRNMemberVoteInfo& question, const TDRNPeerIdVector& voters );

    /**
     *  False when the vote does not count: another question, no voter, no such choice, or its vote is final. The vote the
     *  member has already is accepted again
     */
    bool Cast( const CDRNMemberVoteCast& vote );

    /** A choice has the votes it needs */
    bool IsDecided( void ) const;

    bool IsVoter( UInt32 peerId ) const;

    /** False when the member did not vote */
    bool GetVoteOf( UInt32 peerId, UInt32& choice ) const;

    /** The question as given to Begin(), with votesNeeded as counted */
    const CDRNMemberVoteInfo& GetQuestion( void ) const;

    void GetResult( CDRNMemberVoteResult& result ) const;

    private:

    CDRNMemberVote( const CDRNMemberVote& src );
    CDRNMemberVote& operator=( const CDRNMemberVote& src );

    /** The place of the choice with the votes it needs, false when there is none */
    bool GetWinner( UInt32& choice ) const;

    CDRNMemberVoteInfo m_question;
    TDRNPeerIdVector m_voters;
    TDRNMemberVoteCastVector m_votes;       /**< one per voter that voted */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNMEMBERVOTE_H ? */
