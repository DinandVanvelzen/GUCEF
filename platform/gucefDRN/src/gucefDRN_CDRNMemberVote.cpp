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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefDRN_CDRNMemberVote.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNMemberVote::CDRNMemberVote( void )
    : m_question()
    , m_voters()
    , m_votes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNMemberVote::~CDRNMemberVote()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVote::Begin( const CDRNMemberVoteInfo& question, const TDRNPeerIdVector& voters )
{GUCEF_TRACE;

    m_question = question;
    m_voters.clear();
    m_votes.clear();
    for ( UInt32 i=0; i<voters.size(); ++i )
    {
        if ( !IsVoter( voters[ i ] ) )
            m_voters.push_back( voters[ i ] );
    }
    UInt32 majority = (UInt32) m_voters.size() / 2 + 1;
    if ( m_question.votesNeeded < majority )
        m_question.votesNeeded = majority;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVote::IsVoter( UInt32 peerId ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_voters.size(); ++i )
    {
        if ( m_voters[ i ] == peerId )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVote::GetVoteOf( UInt32 peerId, UInt32& choice ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_votes.size(); ++i )
    {
        if ( m_votes[ i ].peerId == peerId )
        {
            choice = m_votes[ i ].choice;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVote::Cast( const CDRNMemberVoteCast& vote )
{GUCEF_TRACE;

    if ( vote.voteId != m_question.voteId || vote.choice >= m_question.choices.size() || !IsVoter( vote.peerId ) )
        return false;
    for ( UInt32 i=0; i<m_votes.size(); ++i )
    {
        if ( m_votes[ i ].peerId != vote.peerId )
            continue;
        if ( m_votes[ i ].choice == vote.choice )
            return true;
        if ( CDRNMemberVoteChoice::EFFECT_NONE != m_question.choices[ m_votes[ i ].choice ].effect )
            return false;
        m_votes[ i ].choice = vote.choice;
        return true;
    }
    m_votes.push_back( vote );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVote::GetWinner( UInt32& choice ) const
{GUCEF_TRACE;

    for ( UInt32 c=0; c<m_question.choices.size(); ++c )
    {
        UInt32 count = 0;
        for ( UInt32 i=0; i<m_votes.size(); ++i )
        {
            if ( m_votes[ i ].choice == c )
                ++count;
        }
        if ( count > 0 && count >= m_question.votesNeeded )
        {
            choice = c;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVote::IsDecided( void ) const
{GUCEF_TRACE;

    UInt32 choice = 0;
    return GetWinner( choice );
}

/*-------------------------------------------------------------------------*/

const CDRNMemberVoteInfo&
CDRNMemberVote::GetQuestion( void ) const
{GUCEF_TRACE;

    return m_question;
}

/*-------------------------------------------------------------------------*/

void
CDRNMemberVote::GetResult( CDRNMemberVoteResult& result ) const
{GUCEF_TRACE;

    result = CDRNMemberVoteResult();
    result.voteId = m_question.voteId;
    result.subject = m_question.subject;
    result.votes = m_votes;
    result.votesNeeded = m_question.votesNeeded;
    UInt32 choice = 0;
    result.isDecided = GetWinner( choice );
    if ( result.isDecided )
        result.choice = m_question.choices[ choice ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
