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

/** Counts the votes on one question to the members. No network, no clock */
class GUCEF_DRN_EXPORT_CPP CDRNMemberVote
{
    public:

    CDRNMemberVote( void );

    ~CDRNMemberVote();

    /** @param voters the members with a vote, the missing ones included */
    void Begin( const CDRNMemberVoteInfo& question, const TDRNPeerIdVector& voters );

    /** False when the vote does not count: another question, no voter, no such choice, or its vote is final */
    bool Cast( const CDRNMemberVoteCast& vote );

    /** A choice has more than half of all votes */
    bool IsDecided( void ) const;

    const CDRNMemberVoteInfo& GetQuestion( void ) const;

    void GetResult( CDRNMemberVoteResult& result ) const;

    private:

    CDRNMemberVote( const CDRNMemberVote& src );
    CDRNMemberVote& operator=( const CDRNMemberVote& src );

    CDRNMemberVoteInfo m_question;
    TDRNPeerIdVector m_voters;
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
