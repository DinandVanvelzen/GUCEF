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
    m_voters = voters;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVote::Cast( const CDRNMemberVoteCast& /* vote */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CDRNMemberVote::IsDecided( void ) const
{GUCEF_TRACE;

    return false;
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
    result.votesNeeded = m_question.votesNeeded;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
