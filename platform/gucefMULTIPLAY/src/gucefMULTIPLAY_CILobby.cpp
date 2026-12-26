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

#include "gucefMULTIPLAY_CILobby.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MULTIPLAY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CILobby::LobbyStateChangedEvent = "GUCEF::MULTIPLAY::CILobby::LobbyStateChangedEvent";
const CORE::CEvent CILobby::MemberJoinedEvent = "GUCEF::MULTIPLAY::CILobby::MemberJoinedEvent";
const CORE::CEvent CILobby::MemberLeftEvent = "GUCEF::MULTIPLAY::CILobby::MemberLeftEvent";
const CORE::CEvent CILobby::VoteStartedEvent = "GUCEF::MULTIPLAY::CILobby::VoteStartedEvent";
const CORE::CEvent CILobby::VoteEndedEvent = "GUCEF::MULTIPLAY::CILobby::VoteEndedEvent";
const CORE::CEvent CILobby::CountdownEvent = "GUCEF::MULTIPLAY::CILobby::CountdownEvent";
const CORE::CEvent CILobby::LaunchEvent = "GUCEF::MULTIPLAY::CILobby::LaunchEvent";
const CORE::CEvent CILobby::LobbyClosedEvent = "GUCEF::MULTIPLAY::CILobby::LobbyClosedEvent";
const CORE::CEvent CILobby::RequestRefusedEvent = "GUCEF::MULTIPLAY::CILobby::RequestRefusedEvent";
const CORE::CEvent CILobby::TokenRenewedEvent = "GUCEF::MULTIPLAY::CILobby::TokenRenewedEvent";
const CORE::CEvent CILobby::GameResultEvent = "GUCEF::MULTIPLAY::CILobby::GameResultEvent";
const CORE::CEvent CILobby::GameHostChangedEvent = "GUCEF::MULTIPLAY::CILobby::GameHostChangedEvent";
const CORE::CEvent CILobby::WitnessVoteEvent = "GUCEF::MULTIPLAY::CILobby::WitnessVoteEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLobbyVoteEventData::CLobbyVoteEventData( void )
    : CORE::CICloneable()
    , m_vote()
    , m_passed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyVoteEventData::CLobbyVoteEventData( const CLobbyVote& voteData, bool votePassed )
    : CORE::CICloneable()
    , m_vote( voteData )
    , m_passed( votePassed )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyVoteEventData::~CLobbyVoteEventData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CLobbyVoteEventData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CLobbyVoteEventData( *this );
}

/*-------------------------------------------------------------------------*/

CLobbyRefusalEventData::CLobbyRefusalEventData( void )
    : CORE::CICloneable()
    , m_what()
    , m_reason()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyRefusalEventData::CLobbyRefusalEventData( const CORE::CString& refusedWhat, const CORE::CString& refusalReason )
    : CORE::CICloneable()
    , m_what( refusedWhat )
    , m_reason( refusalReason )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyRefusalEventData::~CLobbyRefusalEventData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CLobbyRefusalEventData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CLobbyRefusalEventData( *this );
}

/*-------------------------------------------------------------------------*/

void
CILobby::RegisterEvents( void )
{GUCEF_TRACE;

    LobbyStateChangedEvent.Initialize();
    MemberJoinedEvent.Initialize();
    MemberLeftEvent.Initialize();
    VoteStartedEvent.Initialize();
    VoteEndedEvent.Initialize();
    CountdownEvent.Initialize();
    LaunchEvent.Initialize();
    LobbyClosedEvent.Initialize();
    RequestRefusedEvent.Initialize();
    TokenRenewedEvent.Initialize();
    GameResultEvent.Initialize();
    GameHostChangedEvent.Initialize();
    WitnessVoteEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CLobbyWitnessVoteEventData::CLobbyWitnessVoteEventData( void )
    : CORE::CICloneable()
    , m_term( 0 )
    , m_digest()
    , m_isGiven( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyWitnessVoteEventData::CLobbyWitnessVoteEventData( UInt32 voteTerm, const CORE::CString& voteDigest, bool given )
    : CORE::CICloneable()
    , m_term( voteTerm )
    , m_digest( voteDigest )
    , m_isGiven( given )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyWitnessVoteEventData::~CLobbyWitnessVoteEventData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CLobbyWitnessVoteEventData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CLobbyWitnessVoteEventData( *this );
}

/*-------------------------------------------------------------------------*/

CLobbyRelayOnlyInfo
CILobby::GetRelayOnlyInfo( void ) const
{GUCEF_TRACE;

    CLobbyRelayOnlyInfo info;
    info.m_reason = "The lobby does not offer relay-only";
    return info;
}

/*-------------------------------------------------------------------------*/

bool
CILobby::SetRelayOnly( bool /* relayOnly */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CILobby::SetRelayOnlyAllowed( bool /* allowed */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CILobby::RenewToken( void )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CILobby::ReportHostChange( const CLobbyHostReport& /* report */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CILobby::ReportMembersDropped( const CORE::CString::StringVector& /* memberIds */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CILobby::ReportGameResult( const CLobbyGameResult& /* result */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CILobby::RequestWitnessVote( UInt32 /* term */, UInt32 /* winnerPeerId */, const UInt8* /* digest */, UInt32 /* leaseMs */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

CILobby::CILobby( void )
    : CORE::CObservingNotifier()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CILobby::~CILobby()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CILobby::IsBoss( void ) const
{GUCEF_TRACE;

    const CORE::CString& localMemberId = GetLocalMemberId();
    return !localMemberId.IsNULLOrEmpty() && GetState().m_bossId == localMemberId;
}

/*-------------------------------------------------------------------------*/

bool
CILobby::Ban( const CORE::CString& /* memberId */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CILobby::ReportPlayer( const CORE::CString& /* memberId */, const CORE::CString& /* reason */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CILobby::Invite( const CORE::CString& /* name */, const CORE::CString& /* contact */, const CORE::CString& /* code */ )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CILobby::Cancel( void )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

CLobbyPresentation
CILobby::GetPresentation( void ) const
{GUCEF_TRACE;

    CLobbyPresentation presentation;
    const CLobbyState& state = GetState();
    const CLobbySettingsSchema& schema = GetSchema();
    const CLobbyMember* me = state.FindMember( GetLocalMemberId() );

    const bool isMember = GUCEF_NULL != me;
    const bool isPlayer = isMember && !me->IsSpectator();
    const bool isBoss = isMember && IsBoss();
    const bool open = LOBBYPHASE_OPEN == state.m_phase;
    const bool countingDown = LOBBYPHASE_COUNTDOWN == state.m_phase;
    const bool voteRuns = state.m_activeVote.IsActive();

    presentation.canChooseFaction = isPlayer && open && !schema.m_factions.empty();
    presentation.canChooseColour = isPlayer && open && !schema.m_colours.empty();
    presentation.canReady = isPlayer && ( open || countingDown );
    presentation.canSpectate = isMember && open;
    presentation.canStart = isBoss && open;
    presentation.canForceStart = isBoss && open;
    presentation.canVoteStart = isPlayer && !isBoss && open && !voteRuns;
    presentation.canLeave = true;
    presentation.canKick = isBoss && open;
    presentation.canBan = isBoss && open;
    presentation.canTransferBoss = isBoss && open;
    presentation.canManageSlots = isBoss && open;
    presentation.canChooseSlot = isPlayer && open;
    return presentation;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
