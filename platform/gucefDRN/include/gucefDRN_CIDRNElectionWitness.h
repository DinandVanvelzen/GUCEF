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

#ifndef GUCEF_DRN_CIDRNELECTIONWITNESS_H
#define GUCEF_DRN_CIDRNELECTIONWITNESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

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
 *  A node outside of the session that has one vote per term in the election of a leader, when the number of members is
 *  even: a lobby server for instance (CDRNSession::SetElectionWitness()). The application reaches it in its own way.
 *
 *  The vote is on loan. A leader that needs it asks for the same term and digest every quarter of
 *  CDRNLeaderElectionSettings::suspectAfterMs, and counts on the answer for suspectAfterMs from its question. A witness
 *  gives it to a later term when nobody asked for the one it gave for that long, and gives no answer until then: else a
 *  part of the session that cannot reach the leader takes the vote from it again and again.
 */
class GUCEF_DRN_EXPORT_CPP CIDRNElectionWitness
{
    public:

    virtual ~CIDRNElectionWitness();

    /**
     *  Asks for the vote of the witness for the result of a round. The answer comes with
     *  CDRNSession::AnswerWitnessVote(), from any thread, later or from within this call; none is a no.
     *  Called under the node lock on the node's thread: it does not wait for the answer.
     *
     *  @param digest SHA-256 of the aggregate of the round, DRN_LEADER_DIGEST_SIZE bytes, which every voter has to name
     */
    virtual void RequestVote( CDRNSession& session, UInt32 term, UInt32 winnerPeerId, const UInt8* digest ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CIDRNELECTIONWITNESS_H ? */
