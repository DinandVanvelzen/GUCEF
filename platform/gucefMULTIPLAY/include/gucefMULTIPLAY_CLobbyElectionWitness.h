/*
 *  gucefMULTIPLAY: GUCEF module providing multiplayer RAD functionality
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

#ifndef GUCEF_MULTIPLAY_CLOBBYELECTIONWITNESS_H
#define GUCEF_MULTIPLAY_CLOBBYELECTIONWITNESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "gucefCORE_CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_DRN_CIDRNELECTIONWITNESS_H
#include "gucefDRN_CIDRNElectionWitness.h"
#define GUCEF_DRN_CIDRNELECTIONWITNESS_H
#endif /* GUCEF_DRN_CIDRNELECTIONWITNESS_H ? */

#ifndef GUCEF_DRN_CDRNSESSIONLIFETIME_H
#include "gucefDRN_CDRNSessionLifetime.h"
#define GUCEF_DRN_CDRNSESSIONLIFETIME_H
#endif /* GUCEF_DRN_CDRNSESSIONLIFETIME_H ? */

#ifndef GUCEF_MULTIPLAY_CILOBBY_H
#include "gucefMULTIPLAY_CILobby.h"
#define GUCEF_MULTIPLAY_CILOBBY_H
#endif /* GUCEF_MULTIPLAY_CILOBBY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MULTIPLAY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The witness of a game's leader election that asks the lobby: give it to CDRNSession::SetElectionWitness() of every
 *  member before Host() or Join(). The lobby server answers, when it is not in the process of a player, with one vote
 *  per term; a lobby that cannot be a witness gives no answer, which counts as no.
 *  The session and the lobby have to be worked on the same thread, the application's: the node of a lobby of CGucefLobbyService
 *  is pulsed by the application's pulse generator.
 */
class GUCEF_MULTIPLAY_EXPORT_CPP CLobbyElectionWitness : public DRN::CIDRNElectionWitness ,
                                                         public CORE::CObserver
{
    public:

    /** @param lobby the lobby of the game, not owned, has to outlive this */
    explicit CLobbyElectionWitness( CILobby& lobby );

    virtual ~CLobbyElectionWitness();

    virtual void RequestVote( DRN::CDRNSession& session, UInt32 term, UInt32 winnerPeerId, const UInt8* digest ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CLobbyElectionWitness > TEventCallback;

    CLobbyElectionWitness( const CLobbyElectionWitness& src );
    CLobbyElectionWitness& operator=( const CLobbyElectionWitness& src );

    void OnWitnessVote( CORE::CNotifier* notifier    ,
                        const CORE::CEvent& eventId  ,
                        CORE::CICloneable* eventData );

    CILobby& m_lobby;
    DRN::CDRNSessionLifetimePtr m_session;      /**< of the request that is open */
    UInt32 m_term;
    UInt8 m_digest[ DRN::DRN_LEADER_DIGEST_SIZE ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MULTIPLAY_CLOBBYELECTIONWITNESS_H ? */
