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

class CDRNSession;

/**
 *  Asks the members what to do about missing ones, or a question of the application, and carries out what a majority
 *  decides (messages MEMBER_VOTE and MEMBER_VOTE_CAST): with CDRNRosterService::DropMembers() or CDRNSession::CloseByVote().
 */
class GUCEF_DRN_EXPORT_CPP CDRNMemberVoteService : public CIDRNSessionPart
{
    public:

    explicit CDRNMemberVoteService( CDRNSession& session );

    virtual ~CDRNMemberVoteService();

    /** Leader: a question of the application */
    bool Open( const CORE::CString& subject, const TDRNMemberVoteChoiceVector& choices );

    /** The vote of the local member */
    bool Cast( UInt32 voteId, const CORE::CString& choiceName );

    /** There is no leader and no round gives one: the members are asked without the choice to drop */
    void OnElectionFailed( void );

    /** The members that are missing are others than before, from the roster service */
    void OnMissingChanged( void );

    virtual bool OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartTick( UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CDRNMemberVoteService( const CDRNMemberVoteService& src );
    CDRNMemberVoteService& operator=( const CDRNMemberVoteService& src );

    CDRNSession* m_session;
    CDRNMemberVote m_vote;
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
