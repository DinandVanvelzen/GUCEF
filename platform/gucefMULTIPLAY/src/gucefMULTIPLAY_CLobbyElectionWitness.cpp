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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefMULTIPLAY_CLobbyElectionWitness.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MULTIPLAY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLobbyElectionWitness::CLobbyElectionWitness( CILobby& lobby )
    : DRN::CIDRNElectionWitness()
    , CORE::CObserver()
    , m_lobby( lobby )
    , m_session()
    , m_term( 0 )
{GUCEF_TRACE;

    memset( m_digest, 0, sizeof( m_digest ) );
    CILobby::RegisterEvents();
    TEventCallback callback( this, &CLobbyElectionWitness::OnWitnessVote );
    SubscribeTo( &m_lobby, CILobby::WitnessVoteEvent, callback );
}

/*-------------------------------------------------------------------------*/

CLobbyElectionWitness::~CLobbyElectionWitness()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

void
CLobbyElectionWitness::RequestVote( DRN::CDRNSession& session, UInt32 term, UInt32 winnerPeerId, const UInt8* digest )
{GUCEF_TRACE;

    if ( GUCEF_NULL == digest )
        return;
    m_session = session.GetLifetime();
    m_term = term;
    memcpy( m_digest, digest, sizeof( m_digest ) );
    m_lobby.RequestWitnessVote( term, winnerPeerId, m_digest, session.GetSettings().m_leaderElection.m_suspectAfterMs );
}

/*-------------------------------------------------------------------------*/

void
CLobbyElectionWitness::OnWitnessVote( CORE::CNotifier* notifier    ,
                                      const CORE::CEvent& eventId  ,
                                      CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CILobby::TWitnessVoteEventData* vote = static_cast< const CILobby::TWitnessVoteEventData* >( eventData );
    if ( GUCEF_NULL == vote || m_session.IsNULL() || vote->m_term != m_term ||
         vote->m_digest != CORE::ConvertBytesToLowerHexString( m_digest, sizeof( m_digest ) ) )
        return;

    DRN::CDRNSessionLifetimePtr lifetime = m_session;
    m_session.Unlink();
    DRN::CDRNSession* session = lifetime->Hold();
    if ( GUCEF_NULL != session )
    {
        session->AnswerWitnessVote( m_term, m_digest, vote->m_isGiven );
        lifetime->Release();
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLobbyElectionWitness::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::MULTIPLAY::CLobbyElectionWitness";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
