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
    if ( m_question.m_votesNeeded < majority )
        m_question.m_votesNeeded = majority;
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
        if ( m_votes[ i ].m_peerId == peerId )
        {
            choice = m_votes[ i ].m_choice;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVote::Cast( const CDRNMemberVoteCast& vote )
{GUCEF_TRACE;

    if ( vote.m_voteId != m_question.m_voteId || vote.m_choice >= m_question.m_choices.size() || !IsVoter( vote.m_peerId ) )
        return false;
    for ( UInt32 i=0; i<m_votes.size(); ++i )
    {
        if ( m_votes[ i ].m_peerId != vote.m_peerId )
            continue;
        if ( m_votes[ i ].m_choice == vote.m_choice )
            return true;
        if ( CDRNMemberVoteChoice::EFFECT_NONE != m_question.m_choices[ m_votes[ i ].m_choice ].m_effect )
            return false;
        m_votes[ i ].m_choice = vote.m_choice;
        return true;
    }
    m_votes.push_back( vote );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVote::GetWinner( UInt32& choice ) const
{GUCEF_TRACE;

    for ( UInt32 c=0; c<m_question.m_choices.size(); ++c )
    {
        UInt32 count = 0;
        for ( UInt32 i=0; i<m_votes.size(); ++i )
        {
            if ( m_votes[ i ].m_choice == c )
                ++count;
        }
        if ( count > 0 && count >= m_question.m_votesNeeded )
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
    result.m_voteId = m_question.m_voteId;
    result.m_subject = m_question.m_subject;
    result.m_votes = m_votes;
    result.m_votesNeeded = m_question.m_votesNeeded;
    UInt32 choice = 0;
    result.m_isDecided = GetWinner( choice );
    if ( result.m_isDecided )
        result.m_choice = m_question.m_choices[ choice ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
