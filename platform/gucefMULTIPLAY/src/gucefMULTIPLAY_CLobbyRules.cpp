/*
 *  gucefMULTIPLAY: GUCEF module providing multiplayer RAD functionality
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefMULTIPLAY_CLobbyRules.h"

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

CLobbyRules::CLobbyRules( void )
    : CORE::CIConfigurable()
    , m_minPlayers( 1 )
    , m_maxPlayers( 0 )
    , m_allowSpectators( true )
    , m_maxSpectators( 0 )
    , m_allowSpectatorsInProgress( true )
    , m_requireAllReady( true )
    , m_allowForceStart( false )
    , m_startByVote( true )
    , m_countdownInSecs( 5 )
    , m_voteDurationInSecs( 30 )
    , m_closeWhenHostLeaves( false )
    , m_allowRelayOnly( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyRules::CLobbyRules( const CLobbyRules& src )
    : CORE::CIConfigurable( src )
    , m_minPlayers( src.m_minPlayers )
    , m_maxPlayers( src.m_maxPlayers )
    , m_allowSpectators( src.m_allowSpectators )
    , m_maxSpectators( src.m_maxSpectators )
    , m_allowSpectatorsInProgress( src.m_allowSpectatorsInProgress )
    , m_requireAllReady( src.m_requireAllReady )
    , m_allowForceStart( src.m_allowForceStart )
    , m_startByVote( src.m_startByVote )
    , m_countdownInSecs( src.m_countdownInSecs )
    , m_voteDurationInSecs( src.m_voteDurationInSecs )
    , m_closeWhenHostLeaves( src.m_closeWhenHostLeaves )
    , m_allowRelayOnly( src.m_allowRelayOnly )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyRules::~CLobbyRules()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyRules&
CLobbyRules::operator=( const CLobbyRules& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_minPlayers = src.m_minPlayers;
        m_maxPlayers = src.m_maxPlayers;
        m_allowSpectators = src.m_allowSpectators;
        m_maxSpectators = src.m_maxSpectators;
        m_allowSpectatorsInProgress = src.m_allowSpectatorsInProgress;
        m_requireAllReady = src.m_requireAllReady;
        m_allowForceStart = src.m_allowForceStart;
        m_startByVote = src.m_startByVote;
        m_countdownInSecs = src.m_countdownInSecs;
        m_voteDurationInSecs = src.m_voteDurationInSecs;
        m_closeWhenHostLeaves = src.m_closeWhenHostLeaves;
        m_allowRelayOnly = src.m_allowRelayOnly;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const CLobbySettingDef*
CLobbyRules::FindSettingDef( const CLobbySettingsSchema& schema, const CORE::CString& key, CORE::CString& ownerId )
{GUCEF_TRACE;

    ownerId.Clear();
    const CLobbySettingDef* def = schema.FindSetting( key );
    if ( GUCEF_NULL != def )
        return def;

    // A per member setting: <memberId>/<key of the schema>
    Int32 slash = key.HasChar( '/', true );
    if ( slash <= 0 )
        return GUCEF_NULL;
    def = schema.FindSetting( key.CutChars( (UInt32) slash + 1, true ) );
    if ( GUCEF_NULL == def || CLobbySettingDef::CHANGEPOLICY_OWNER != def->m_changePolicy )
        return GUCEF_NULL;
    ownerId = key.SubstrToIndex( (UInt32) slash, true );
    return def;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckJoin( const CLobbyState& state, bool asSpectator, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( LOBBYPHASE_CLOSED == state.m_phase )
    {
        reason = "The lobby is closed";
        return false;
    }
    if ( asSpectator )
    {
        if ( !m_allowSpectators )
        {
            reason = "The lobby does not allow spectators";
            return false;
        }
        if ( !m_allowSpectatorsInProgress && LOBBYPHASE_OPEN != state.m_phase && LOBBYPHASE_COUNTDOWN != state.m_phase )
        {
            reason = "Spectators may not join while a session is in progress";
            return false;
        }
        if ( 0 != m_maxSpectators && state.GetSpectatorCount() >= m_maxSpectators )
        {
            reason = "The maximum number of spectators has been reached";
            return false;
        }
        return true;
    }
    if ( LOBBYPHASE_OPEN != state.m_phase && LOBBYPHASE_COUNTDOWN != state.m_phase )
    {
        reason = "The game is under way, it can only be joined as a spectator";
        return false;
    }
    if ( 0 != m_maxPlayers && state.GetPlayerCount() >= m_maxPlayers )
    {
        reason = "The lobby is full";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckSetting( const CLobbyState& state                 ,
                           const CLobbySettingsSchema& schema       ,
                           const CORE::CString& memberId            ,
                           const CORE::CString& key                 ,
                           const CORE::CString& value               ,
                           bool& needsVote                          ,
                           CORE::CString& reason                    ) const
{GUCEF_TRACE;

    needsVote = false;
    if ( LOBBYPHASE_OPEN != state.m_phase )
    {
        reason = "Settings can only change while the lobby is open";
        return false;
    }
    const CLobbyMember* member = state.FindMember( memberId );
    if ( GUCEF_NULL == member )
    {
        reason = "Not a member of the lobby";
        return false;
    }
    CORE::CString ownerId;
    const CLobbySettingDef* def = FindSettingDef( schema, key, ownerId );
    if ( GUCEF_NULL == def )
    {
        reason = "There is no setting " + key;
        return false;
    }
    if ( !def->IsValidValue( value, reason ) )
        return false;

    bool isBoss = state.m_bossId == memberId;
    switch ( def->m_changePolicy )
    {
        case CLobbySettingDef::CHANGEPOLICY_ANY:
            return true;
        case CLobbySettingDef::CHANGEPOLICY_OWNER:
        {
            // A member's own setting is tagged with the id of the member: <memberId>/<key>
            if ( ownerId == memberId )
                return true;
            if ( ownerId.IsNULLOrEmpty() )
                reason = "The setting " + key + " is set per member as <memberId>/" + key;
            else
                reason = "The setting " + key + " belongs to another member";
            return false;
        }
        case CLobbySettingDef::CHANGEPOLICY_VOTE:
        {
            if ( isBoss )
                return true;
            if ( member->IsSpectator() )
            {
                reason = "Spectators do not propose settings";
                return false;
            }
            if ( state.m_activeVote.IsActive() )
            {
                reason = "A vote is already running";
                return false;
            }
            needsVote = true;
            return true;
        }
        default:
        {
            if ( isBoss )
                return true;
            reason = "Only the boss changes " + key;
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckProposal( const CLobbyState& state                 ,
                            const CLobbySettingsSchema& schema       ,
                            const CORE::CString& memberId            ,
                            const CORE::CString& key                 ,
                            const CORE::CString& value               ,
                            CORE::CString& reason                    ) const
{GUCEF_TRACE;

    if ( LOBBYPHASE_OPEN != state.m_phase )
    {
        reason = "Proposals can only be made while the lobby is open";
        return false;
    }
    const CLobbyMember* member = state.FindMember( memberId );
    if ( GUCEF_NULL == member || member->IsSpectator() )
    {
        reason = "Only players propose settings";
        return false;
    }
    if ( state.m_activeVote.IsActive() )
    {
        reason = "A vote is already running";
        return false;
    }
    CORE::CString ownerId;
    const CLobbySettingDef* def = FindSettingDef( schema, key, ownerId );
    if ( GUCEF_NULL == def )
    {
        reason = "There is no setting " + key;
        return false;
    }
    if ( CLobbySettingDef::CHANGEPOLICY_OWNER == def->m_changePolicy )
    {
        reason = "The setting " + key + " belongs to a member, it is not voted on";
        return false;
    }
    return def->IsValidValue( value, reason );
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckVote( const CLobbyState& state, const CORE::CString& memberId, const CORE::CString& voteId, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( !state.m_activeVote.IsActive() || state.m_activeVote.m_id != voteId )
    {
        reason = "There is no such vote running";
        return false;
    }
    const CLobbyMember* member = state.FindMember( memberId );
    if ( GUCEF_NULL == member || member->IsSpectator() )
    {
        reason = "Only players vote";
        return false;
    }
    if ( state.m_activeVote.m_voters.find( memberId ) != state.m_activeVote.m_voters.end() )
    {
        reason = "Already voted";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckSlotRequest( const CLobbyState& state, const CORE::CString& memberId, UInt32 slotIndex, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( LOBBYPHASE_OPEN != state.m_phase )
    {
        reason = "Slots can only change while the lobby is open";
        return false;
    }
    const CLobbyMember* member = state.FindMember( memberId );
    if ( GUCEF_NULL == member )
    {
        reason = "Not a member of the lobby";
        return false;
    }
    const CLobbySlot* slot = state.FindSlot( slotIndex );
    if ( GUCEF_NULL == slot )
    {
        reason = "There is no such slot";
        return false;
    }
    if ( slot->m_memberId == memberId )
        return true;
    if ( !slot->IsFree() )
    {
        reason = "The slot is not free";
        return false;
    }
    if ( member->IsSpectator() && 0 != m_maxPlayers && state.GetPlayerCount() >= m_maxPlayers )
    {
        reason = "There is no room for another player";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckFaction( const CLobbyState& state, const CLobbySettingsSchema& schema, const CORE::CString& memberId, const CORE::CString& faction, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( LOBBYPHASE_OPEN != state.m_phase )
    {
        reason = "Factions can only change while the lobby is open";
        return false;
    }
    if ( GUCEF_NULL == state.FindSlotOfMember( memberId ) )
    {
        reason = "Only a member in a slot picks a faction";
        return false;
    }
    if ( schema.m_factions.empty() )
        return true;
    for ( size_t i=0; i<schema.m_factions.size(); ++i )
        if ( schema.m_factions[ i ] == faction )
            return true;
    reason = "\"" + faction + "\" is not a faction of this game";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckColour( const CLobbyState& state, const CLobbySettingsSchema& schema, const CORE::CString& memberId, const CORE::CString& colour, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( LOBBYPHASE_OPEN != state.m_phase )
    {
        reason = "Colours can only change while the lobby is open";
        return false;
    }
    const CLobbySlot* ownSlot = state.FindSlotOfMember( memberId );
    if ( GUCEF_NULL == ownSlot )
    {
        reason = "Only a member in a slot picks a colour";
        return false;
    }
    if ( !schema.m_colours.empty() )
    {
        bool allowed = false;
        for ( size_t i=0; i<schema.m_colours.size() && !allowed; ++i )
            allowed = schema.m_colours[ i ] == colour;
        if ( !allowed )
        {
            reason = "\"" + colour + "\" is not a colour of this game";
            return false;
        }
    }
    if ( schema.m_uniqueColours )
    {
        for ( size_t i=0; i<state.m_slots.size(); ++i )
        {
            if ( state.m_slots[ i ].m_index != ownSlot->m_index && state.m_slots[ i ].m_colour == colour && !state.m_slots[ i ].IsFree() )
            {
                reason = "Another slot has the colour \"" + colour + "\"";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckSlotKind( const CLobbyState& state, const CORE::CString& memberId, UInt32 slotIndex, TLobbySlotKind kind, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( state.m_bossId != memberId )
    {
        reason = "Only the boss changes slots";
        return false;
    }
    if ( LOBBYPHASE_OPEN != state.m_phase )
    {
        reason = "Slots can only change while the lobby is open";
        return false;
    }
    const CLobbySlot* slot = state.FindSlot( slotIndex );
    if ( GUCEF_NULL == slot )
    {
        reason = "There is no such slot";
        return false;
    }
    if ( LOBBYSLOTKIND_HUMAN == kind )
    {
        reason = "A slot becomes human when a member takes it";
        return false;
    }
    if ( !slot->m_memberId.IsNULLOrEmpty() )
    {
        reason = "A member is in the slot";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckRelayOnly( const CLobbyState& state, const CORE::CString& /* memberId */, bool relayOnly, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( LOBBYPHASE_OPEN != state.m_phase && LOBBYPHASE_COUNTDOWN != state.m_phase && !relayOnly )
    {
        reason = "Relay-only can only be turned off while the lobby is open";
        return false;
    }
    if ( !relayOnly )
        return true;
    if ( !state.m_relayAvailable )
    {
        reason = state.m_relayUnavailableReason.IsNULLOrEmpty() ? CORE::CString( "The lobby has no relay" ) : state.m_relayUnavailableReason;
        return false;
    }
    if ( !m_allowRelayOnly || !state.m_allowRelayOnly )
    {
        reason = "The lobby does not allow relay-only";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckReady( const CLobbyState& state, const CORE::CString& memberId, CORE::CString& reason ) const
{GUCEF_TRACE;

    const CLobbyMember* member = state.FindMember( memberId );
    if ( GUCEF_NULL == member )
    {
        reason = "Not a member of the lobby";
        return false;
    }
    if ( member->IsSpectator() )
    {
        reason = "Spectators do not get ready";
        return false;
    }
    if ( LOBBYPHASE_OPEN != state.m_phase && LOBBYPHASE_COUNTDOWN != state.m_phase )
    {
        reason = "The game is already under way";
        return false;
    }
    if ( member->m_relayOnly && !state.m_allowRelayOnly )
    {
        reason = "The lobby does not allow relay-only";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckSpectator( const CLobbyState& state, const CORE::CString& memberId, bool spectate, CORE::CString& reason ) const
{GUCEF_TRACE;

    const CLobbyMember* member = state.FindMember( memberId );
    if ( GUCEF_NULL == member )
    {
        reason = "Not a member of the lobby";
        return false;
    }
    if ( LOBBYPHASE_OPEN != state.m_phase )
    {
        reason = "Roles can only change while the lobby is open";
        return false;
    }
    if ( spectate )
    {
        if ( state.m_bossId == memberId )
        {
            reason = "The boss plays: pass the boss on first";
            return false;
        }
        if ( !m_allowSpectators )
        {
            reason = "The lobby does not allow spectators";
            return false;
        }
        if ( !member->IsSpectator() && 0 != m_maxSpectators && state.GetSpectatorCount() >= m_maxSpectators )
        {
            reason = "The maximum number of spectators has been reached";
            return false;
        }
        return true;
    }
    if ( member->IsSpectator() && 0 != m_maxPlayers && state.GetPlayerCount() >= m_maxPlayers )
    {
        reason = "There is no room for another player";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckKick( const CLobbyState& state, const CORE::CString& memberId, const CORE::CString& targetId, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( state.m_bossId != memberId )
    {
        reason = "Only the boss kicks";
        return false;
    }
    if ( targetId == memberId || GUCEF_NULL == state.FindMember( targetId ) )
    {
        reason = "There is no such other member";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckTransferBoss( const CLobbyState& state, const CORE::CString& memberId, const CORE::CString& targetId, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( state.m_bossId != memberId )
    {
        reason = "Only the boss passes the boss on";
        return false;
    }
    const CLobbyMember* target = state.FindMember( targetId );
    if ( GUCEF_NULL == target || targetId == memberId || target->IsSpectator() )
    {
        reason = "The boss passes to another player";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::IsStartAllowed( const CLobbyState& state, CORE::CString& reason ) const
{GUCEF_TRACE;

    if ( LOBBYPHASE_OPEN != state.m_phase )
    {
        reason = "The lobby is not open";
        return false;
    }
    if ( state.GetPlayerCount() < m_minPlayers )
    {
        reason = "Not enough players";
        return false;
    }
    if ( !state.m_allowRelayOnly )
    {
        for ( size_t i=0; i<state.m_members.size(); ++i )
        {
            if ( state.m_members[ i ].m_relayOnly )
            {
                reason = state.m_members[ i ].m_name + " is relay-only, which the lobby does not allow";
                return false;
            }
        }
    }
    if ( m_requireAllReady )
    {
        for ( size_t i=0; i<state.m_members.size(); ++i )
        {
            const CLobbyMember& member = state.m_members[ i ];
            if ( !member.IsSpectator() && !member.m_ready )
            {
                reason = member.m_name + " is not ready";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::CheckStart( const CLobbyState& state, const CORE::CString& memberId, bool force, bool& needsVote, CORE::CString& reason ) const
{GUCEF_TRACE;

    needsVote = false;
    const CLobbyMember* member = state.FindMember( memberId );
    if ( GUCEF_NULL == member || member->IsSpectator() )
    {
        reason = "Only players start the game";
        return false;
    }
    bool isBoss = state.m_bossId == memberId;

    if ( force )
    {
        if ( !isBoss || !m_allowForceStart )
        {
            reason = "A force start is not allowed";
            return false;
        }
        if ( LOBBYPHASE_OPEN != state.m_phase )
        {
            reason = "The lobby is not open";
            return false;
        }
        for ( size_t i=0; !state.m_allowRelayOnly && i<state.m_members.size(); ++i )
        {
            if ( state.m_members[ i ].m_relayOnly )
            {
                reason = state.m_members[ i ].m_name + " is relay-only, which the lobby does not allow";
                return false;
            }
        }
        return true;
    }

    if ( !IsStartAllowed( state, reason ) )
        return false;
    if ( isBoss )
        return true;
    if ( !m_startByVote )
    {
        reason = "Only the boss starts the game";
        return false;
    }
    if ( state.m_activeVote.IsActive() )
    {
        reason = "A vote is already running";
        return false;
    }
    needsVote = true;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CLobbyRules::GetVotesNeeded( const CLobbyState& state ) const
{GUCEF_TRACE;

    return state.GetPlayerCount() / 2 + 1;
}

/*-------------------------------------------------------------------------*/

CLobbyRules::TVoteOutcome
CLobbyRules::EvaluateVote( const CLobbyState& state ) const
{GUCEF_TRACE;

    const CLobbyVote& vote = state.m_activeVote;
    if ( !vote.IsActive() )
        return VOTEOUTCOME_UNDECIDED;
    if ( vote.m_yes >= vote.m_needed )
        return VOTEOUTCOME_PASSED;

    // It fails once the yes votes that are left cannot reach what is needed
    UInt32 players = state.GetPlayerCount();
    UInt32 notYetVoted = players > ( vote.m_yes + vote.m_no ) ? players - ( vote.m_yes + vote.m_no ) : 0;
    if ( vote.m_yes + notYetVoted < vote.m_needed )
        return VOTEOUTCOME_FAILED;
    return VOTEOUTCOME_UNDECIDED;
}

/*-------------------------------------------------------------------------*/

Int32
CLobbyRules::FindFreeSlot( const CLobbyState& state )
{GUCEF_TRACE;

    for ( size_t i=0; i<state.m_slots.size(); ++i )
        if ( state.m_slots[ i ].IsFree() )
            return (Int32) state.m_slots[ i ].m_index;
    return -1;
}

/*-------------------------------------------------------------------------*/

CLobbyMember&
CLobbyRules::ApplyJoin( CLobbyState& state, const CORE::CString& memberId, const CORE::CString& name, bool asSpectator ) const
{GUCEF_TRACE;

    UInt32 joinOrder = 0;
    for ( size_t i=0; i<state.m_members.size(); ++i )
        if ( state.m_members[ i ].m_joinOrder >= joinOrder )
            joinOrder = state.m_members[ i ].m_joinOrder + 1;

    CLobbyMember member;
    member.m_id = memberId;
    member.m_name = name;
    member.m_joinOrder = joinOrder;
    if ( asSpectator )
        member.m_role = LOBBYMEMBERROLE_SPECTATOR;
    else
    if ( state.m_bossId.IsNULLOrEmpty() )
    {
        member.m_role = LOBBYMEMBERROLE_BOSS;
        state.m_bossId = memberId;
    }
    else
        member.m_role = LOBBYMEMBERROLE_PLAYER;
    state.m_members.push_back( member );

    if ( !asSpectator )
    {
        Int32 freeSlot = FindFreeSlot( state );
        if ( freeSlot >= 0 )
            ApplySlot( state, memberId, (UInt32) freeSlot );
    }
    return *state.FindMember( memberId );
}

/*-------------------------------------------------------------------------*/

void
CLobbyRules::ApplySlot( CLobbyState& state, const CORE::CString& memberId, UInt32 slotIndex ) const
{GUCEF_TRACE;

    CLobbyMember* member = state.FindMember( memberId );
    CLobbySlot* slot = state.FindSlot( slotIndex );
    if ( GUCEF_NULL == member || GUCEF_NULL == slot )
        return;

    CLobbySlot* oldSlot = state.FindSlotOfMember( memberId );
    if ( GUCEF_NULL != oldSlot && oldSlot != slot )
    {
        oldSlot->m_memberId.Clear();
        oldSlot->m_kind = LOBBYSLOTKIND_OPEN;
    }

    slot->m_memberId = memberId;
    slot->m_kind = LOBBYSLOTKIND_HUMAN;
    member->m_slot = (Int32) slotIndex;
    if ( member->IsSpectator() )
        member->m_role = LOBBYMEMBERROLE_PLAYER;
}

/*-------------------------------------------------------------------------*/

void
CLobbyRules::ApplySpectator( CLobbyState& state, const CORE::CString& memberId, bool spectate ) const
{GUCEF_TRACE;

    CLobbyMember* member = state.FindMember( memberId );
    if ( GUCEF_NULL == member )
        return;

    if ( spectate )
    {
        CLobbySlot* slot = state.FindSlotOfMember( memberId );
        if ( GUCEF_NULL != slot )
        {
            slot->m_memberId.Clear();
            slot->m_kind = LOBBYSLOTKIND_OPEN;
        }
        member->m_slot = -1;
        member->m_ready = false;
        member->m_role = LOBBYMEMBERROLE_SPECTATOR;
        return;
    }

    if ( member->IsSpectator() )
    {
        member->m_role = LOBBYMEMBERROLE_PLAYER;
        Int32 freeSlot = FindFreeSlot( state );
        if ( freeSlot >= 0 )
            ApplySlot( state, memberId, (UInt32) freeSlot );
    }
}

/*-------------------------------------------------------------------------*/

void
CLobbyRules::ApplyReady( CLobbyState& state, const CORE::CString& memberId, bool ready, bool& countdownCancelled ) const
{GUCEF_TRACE;

    countdownCancelled = false;
    CLobbyMember* member = state.FindMember( memberId );
    if ( GUCEF_NULL == member )
        return;
    member->m_ready = ready;
    if ( !ready && LOBBYPHASE_COUNTDOWN == state.m_phase )
    {
        state.m_phase = LOBBYPHASE_OPEN;
        countdownCancelled = true;
    }
}

/*-------------------------------------------------------------------------*/

void
CLobbyRules::ApplyTransferBoss( CLobbyState& state, const CORE::CString& targetId ) const
{GUCEF_TRACE;

    CLobbyMember* oldBoss = state.FindMember( state.m_bossId );
    if ( GUCEF_NULL != oldBoss )
        oldBoss->m_role = LOBBYMEMBERROLE_PLAYER;
    CLobbyMember* newBoss = state.FindMember( targetId );
    if ( GUCEF_NULL != newBoss )
    {
        newBoss->m_role = LOBBYMEMBERROLE_BOSS;
        state.m_bossId = targetId;
    }
}

/*-------------------------------------------------------------------------*/

void
CLobbyRules::ApplyLeave( CLobbyState& state, const CORE::CString& memberId, bool isHost, TLeaveOutcome& outcome ) const
{GUCEF_TRACE;

    outcome.lobbyClosed = false;
    outcome.newBossId.Clear();
    outcome.voteCancelled = false;
    outcome.countdownCancelled = false;

    CLobbyMember* member = state.FindMember( memberId );
    if ( GUCEF_NULL == member )
        return;
    bool wasPlayer = !member->IsSpectator();
    bool wasBoss = state.m_bossId == memberId;

    CLobbySlot* slot = state.FindSlotOfMember( memberId );
    if ( GUCEF_NULL != slot )
    {
        slot->m_memberId.Clear();
        slot->m_kind = LOBBYSLOTKIND_OPEN;
    }
    for ( size_t i=0; i<state.m_members.size(); ++i )
    {
        if ( state.m_members[ i ].m_id == memberId )
        {
            state.m_members.erase( state.m_members.begin() + i );
            break;
        }
    }

    // A vote ends with its proposer
    if ( state.m_activeVote.IsActive() && state.m_activeVote.m_proposer == memberId )
    {
        state.m_activeVote.Clear();
        outcome.voteCancelled = true;
    }

    if ( wasPlayer && LOBBYPHASE_COUNTDOWN == state.m_phase )
    {
        state.m_phase = LOBBYPHASE_OPEN;
        outcome.countdownCancelled = true;
    }

    if ( state.m_members.empty() || ( isHost && m_closeWhenHostLeaves ) )
    {
        state.m_phase = LOBBYPHASE_CLOSED;
        outcome.lobbyClosed = true;
        if ( wasBoss )
            state.m_bossId.Clear();
        return;
    }

    if ( wasBoss )
    {
        // To the longest present player, a spectator only when there is no player left
        const CLobbyMember* successor = GUCEF_NULL;
        for ( int pass=0; pass<2 && GUCEF_NULL == successor; ++pass )
        {
            for ( size_t i=0; i<state.m_members.size(); ++i )
            {
                const CLobbyMember& candidate = state.m_members[ i ];
                if ( 0 == pass && candidate.IsSpectator() )
                    continue;
                if ( GUCEF_NULL == successor || candidate.m_joinOrder < successor->m_joinOrder )
                    successor = &candidate;
            }
        }
        state.m_bossId.Clear();
        if ( GUCEF_NULL != successor )
        {
            CORE::CString successorId = successor->m_id;
            ApplyTransferBoss( state, successorId );
            outcome.newBossId = successorId;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    config.SetAttribute( "minPlayers", m_minPlayers );
    config.SetAttribute( "maxPlayers", m_maxPlayers );
    config.SetAttribute( "allowSpectators", m_allowSpectators );
    config.SetAttribute( "maxSpectators", m_maxSpectators );
    config.SetAttribute( "allowSpectatorsInProgress", m_allowSpectatorsInProgress );
    config.SetAttribute( "requireAllReady", m_requireAllReady );
    config.SetAttribute( "allowForceStart", m_allowForceStart );
    config.SetAttribute( "startByVote", m_startByVote );
    config.SetAttribute( "countdownInSecs", m_countdownInSecs );
    config.SetAttribute( "voteDurationInSecs", m_voteDurationInSecs );
    config.SetAttribute( "closeWhenHostLeaves", m_closeWhenHostLeaves );
    config.SetAttribute( "allowRelayOnly", m_allowRelayOnly );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyRules::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    m_minPlayers = config.GetAttributeValueOrChildValueByName( "minPlayers" ).AsUInt32( m_minPlayers, true );
    m_maxPlayers = config.GetAttributeValueOrChildValueByName( "maxPlayers" ).AsUInt32( m_maxPlayers, true );
    m_allowSpectators = config.GetAttributeValueOrChildValueByName( "allowSpectators" ).AsBool( m_allowSpectators, true );
    m_maxSpectators = config.GetAttributeValueOrChildValueByName( "maxSpectators" ).AsUInt32( m_maxSpectators, true );
    m_allowSpectatorsInProgress = config.GetAttributeValueOrChildValueByName( "allowSpectatorsInProgress" ).AsBool( m_allowSpectatorsInProgress, true );
    m_requireAllReady = config.GetAttributeValueOrChildValueByName( "requireAllReady" ).AsBool( m_requireAllReady, true );
    m_allowForceStart = config.GetAttributeValueOrChildValueByName( "allowForceStart" ).AsBool( m_allowForceStart, true );
    m_startByVote = config.GetAttributeValueOrChildValueByName( "startByVote" ).AsBool( m_startByVote, true );
    m_countdownInSecs = config.GetAttributeValueOrChildValueByName( "countdownInSecs" ).AsUInt32( m_countdownInSecs, true );
    m_voteDurationInSecs = config.GetAttributeValueOrChildValueByName( "voteDurationInSecs" ).AsUInt32( m_voteDurationInSecs, true );
    m_closeWhenHostLeaves = config.GetAttributeValueOrChildValueByName( "closeWhenHostLeaves" ).AsBool( m_closeWhenHostLeaves, true );
    m_allowRelayOnly = config.GetAttributeValueOrChildValueByName( "allowRelayOnly" ).AsBool( m_allowRelayOnly, true );
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLobbyRules::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::MULTIPLAY::CLobbyRules";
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
