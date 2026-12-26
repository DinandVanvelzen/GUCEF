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

#ifndef GUCEF_DRN_CDRNLEADERELECTION_H
#include "gucefDRN_CDRNLeaderElection.h"
#define GUCEF_DRN_CDRNLEADERELECTION_H
#endif /* GUCEF_DRN_CDRNLEADERELECTION_H ? */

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
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeaderService : public CIDRNSessionPart
{
    public:

    explicit CDRNLeaderService( CDRNSession& session );

    virtual ~CDRNLeaderService();

    /** A user of the leadership or the application finds the leader useless */
    void Suspect( const CORE::CString& reason );

    /** Leader: hands the leadership over */
    bool HandOver( void );

    bool IsElecting( void ) const;

    /** The link with the leader closed */
    void OnLeaderLinkLost( void );

    /** The leader left in good order. False: nobody takes over, the session ends */
    bool OnLeaderLeft( void );

    /** The witness of elections, NULL for none. Not owned */
    void SetWitness( CIDRNElectionWitness* witness );
    CIDRNElectionWitness* GetWitness( void ) const;

    void OnWitnessVote( UInt32 term, const UInt8* digest, bool isGiven );

    virtual bool OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartTick( UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CDRNLeaderService( const CDRNLeaderService& src );
    CDRNLeaderService& operator=( const CDRNLeaderService& src );

    CDRNSession* m_session;
    CDRNLeaderElection m_election;
    CIDRNElectionWitness* m_witness;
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
