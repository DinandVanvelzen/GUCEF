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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefMULTIPLAY_CLobbyState.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MULTIPLAY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* PhaseNames[] = { "open", "countdown", "launching", "in-game", "closed" };
const char* RoleNames[] = { "boss", "player", "spectator" };
const char* SlotKindNames[] = { "open", "closed", "human", "ai" };
const char* TopologyNames[] = { "client-server", "peer-to-peer" };

int
FindName( const char* const* names, int count, const CORE::CString& name, int defaultIndex )
{GUCEF_TRACE;

    CORE::CString lower = name.Lowercase();
    for ( int i=0; i<count; ++i )
        if ( lower == names[ i ] )
            return i;
    return defaultIndex;
}

}

/*-------------------------------------------------------------------------*/

const char*
LobbyPhaseToString( TLobbyPhase phase )
{GUCEF_TRACE;

    return PhaseNames[ phase ];
}

/*-------------------------------------------------------------------------*/

TLobbyPhase
StringToLobbyPhase( const CORE::CString& phase )
{GUCEF_TRACE;

    return (TLobbyPhase) FindName( PhaseNames, 5, phase, 0 );
}

/*-------------------------------------------------------------------------*/

const char*
LobbyMemberRoleToString( TLobbyMemberRole role )
{GUCEF_TRACE;

    return RoleNames[ role ];
}

/*-------------------------------------------------------------------------*/

TLobbyMemberRole
StringToLobbyMemberRole( const CORE::CString& role )
{GUCEF_TRACE;

    return (TLobbyMemberRole) FindName( RoleNames, 3, role, 1 );
}

/*-------------------------------------------------------------------------*/

const char*
LobbySlotKindToString( TLobbySlotKind kind )
{GUCEF_TRACE;

    return SlotKindNames[ kind ];
}

/*-------------------------------------------------------------------------*/

TLobbySlotKind
StringToLobbySlotKind( const CORE::CString& kind )
{GUCEF_TRACE;

    return (TLobbySlotKind) FindName( SlotKindNames, 4, kind, 0 );
}

/*-------------------------------------------------------------------------*/

const char*
GameTopologyToString( TGameTopology topology )
{GUCEF_TRACE;

    return TopologyNames[ topology ];
}

/*-------------------------------------------------------------------------*/

TGameTopology
StringToGameTopology( const CORE::CString& topology )
{GUCEF_TRACE;

    return (TGameTopology) FindName( TopologyNames, 2, topology, 0 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLobbyMember::CLobbyMember( void )
    : m_id()
    , m_name()
    , m_role( LOBBYMEMBERROLE_PLAYER )
    , m_ready( false )
    , m_slot( -1 )
    , m_latencyMs( -1 )
    , m_joinOrder( 0 )
    , m_relayOnly( false )
    , m_statusText()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLobbyMember::IsSpectator( void ) const
{GUCEF_TRACE;

    return LOBBYMEMBERROLE_SPECTATOR == m_role;
}

/*-------------------------------------------------------------------------*/

void
CLobbyMember::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "id", m_id );
    node.SetAttribute( "name", m_name );
    node.SetAttribute( "role", CORE::CString( LobbyMemberRoleToString( m_role ) ) );
    node.SetAttribute( "ready", m_ready );
    node.SetAttribute( "slot", m_slot );
    node.SetAttribute( "latencyMs", m_latencyMs );
    node.SetAttribute( "joinOrder", m_joinOrder );
    if ( m_relayOnly )
        node.SetAttribute( "relayOnly", m_relayOnly );
    if ( !m_statusText.IsNULLOrEmpty() )
        node.SetAttribute( "statusText", m_statusText );
}

/*-------------------------------------------------------------------------*/

void
CLobbyMember::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_id = node.GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty, true );
    m_name = node.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
    m_role = StringToLobbyMemberRole( node.GetAttributeValueOrChildValueByName( "role" ).AsString( CORE::CString::Empty, true ) );
    m_ready = node.GetAttributeValueOrChildValueByName( "ready" ).AsBool( false, true );
    m_slot = node.GetAttributeValueOrChildValueByName( "slot" ).AsInt32( -1, true );
    m_latencyMs = node.GetAttributeValueOrChildValueByName( "latencyMs" ).AsInt32( -1, true );
    m_joinOrder = node.GetAttributeValueOrChildValueByName( "joinOrder" ).AsUInt32( 0, true );
    m_relayOnly = node.GetAttributeValueOrChildValueByName( "relayOnly" ).AsBool( false, true );
    m_statusText = node.GetAttributeValueOrChildValueByName( "statusText" ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

CLobbySlot::CLobbySlot( void )
    : m_index( 0 )
    , m_team( 0 )
    , m_faction()
    , m_colour()
    , m_kind( LOBBYSLOTKIND_OPEN )
    , m_aiType()
    , m_memberId()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLobbySlot::IsFree( void ) const
{GUCEF_TRACE;

    return LOBBYSLOTKIND_OPEN == m_kind && m_memberId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CLobbySlot::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "index", m_index );
    node.SetAttribute( "team", m_team );
    node.SetAttribute( "faction", m_faction );
    node.SetAttribute( "colour", m_colour );
    node.SetAttribute( "kind", CORE::CString( LobbySlotKindToString( m_kind ) ) );
    node.SetAttribute( "aiType", m_aiType );
    node.SetAttribute( "memberId", m_memberId );
}

/*-------------------------------------------------------------------------*/

void
CLobbySlot::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_index = node.GetAttributeValueOrChildValueByName( "index" ).AsUInt32( 0, true );
    m_team = node.GetAttributeValueOrChildValueByName( "team" ).AsUInt32( 0, true );
    m_faction = node.GetAttributeValueOrChildValueByName( "faction" ).AsString( CORE::CString::Empty, true );
    m_colour = node.GetAttributeValueOrChildValueByName( "colour" ).AsString( CORE::CString::Empty, true );
    m_kind = StringToLobbySlotKind( node.GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty, true ) );
    m_aiType = node.GetAttributeValueOrChildValueByName( "aiType" ).AsString( CORE::CString::Empty, true );
    m_memberId = node.GetAttributeValueOrChildValueByName( "memberId" ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

CLobbyVote::CLobbyVote( void )
    : m_id()
    , m_what()
    , m_proposer()
    , m_key()
    , m_value()
    , m_yes( 0 )
    , m_no( 0 )
    , m_needed( 0 )
    , m_deadline()
    , m_voters()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLobbyVote::IsActive( void ) const
{GUCEF_TRACE;

    return !m_id.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CLobbyVote::Clear( void )
{GUCEF_TRACE;

    *this = CLobbyVote();
}

/*-------------------------------------------------------------------------*/

void
CLobbyVote::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "id", m_id );
    node.SetAttribute( "what", m_what );
    node.SetAttribute( "proposer", m_proposer );
    node.SetAttribute( "key", m_key );
    node.SetAttribute( "value", m_value );
    node.SetAttribute( "yes", m_yes );
    node.SetAttribute( "no", m_no );
    node.SetAttribute( "needed", m_needed );
    node.SetAttribute( "deadline", m_deadline.ToIso8601DateTimeString( true, true ) );
}

/*-------------------------------------------------------------------------*/

void
CLobbyVote::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_id = node.GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty, true );
    m_what = node.GetAttributeValueOrChildValueByName( "what" ).AsString( CORE::CString::Empty, true );
    m_proposer = node.GetAttributeValueOrChildValueByName( "proposer" ).AsString( CORE::CString::Empty, true );
    m_key = node.GetAttributeValueOrChildValueByName( "key" ).AsString( CORE::CString::Empty, true );
    m_value = node.GetAttributeValueOrChildValueByName( "value" ).AsString( CORE::CString::Empty, true );
    m_yes = node.GetAttributeValueOrChildValueByName( "yes" ).AsUInt32( 0, true );
    m_no = node.GetAttributeValueOrChildValueByName( "no" ).AsUInt32( 0, true );
    m_needed = node.GetAttributeValueOrChildValueByName( "needed" ).AsUInt32( 0, true );
    CORE::CString deadlineStr = node.GetAttributeValueOrChildValueByName( "deadline" ).AsString( CORE::CString::Empty, true );
    if ( !deadlineStr.IsNULLOrEmpty() )
        m_deadline.FromIso8601DateTimeString( deadlineStr );
}

/*-------------------------------------------------------------------------*/

CLobbyState::CLobbyState( void )
    : CORE::CIDataNodeSerializable()
    , m_lobbyId()
    , m_name()
    , m_phase( LOBBYPHASE_OPEN )
    , m_bossId()
    , m_members()
    , m_slots()
    , m_settings()
    , m_activeVote()
    , m_chatBackend()
    , m_chatChannel()
    , m_allowRelayOnly( true )
    , m_relayAvailable( false )
    , m_relayUnavailableReason()
{GUCEF_TRACE;

    m_settings.SetAllowMultipleValues( false );
}

/*-------------------------------------------------------------------------*/

CLobbyState::CLobbyState( const CLobbyState& src )
    : CORE::CIDataNodeSerializable( src )
    , m_lobbyId( src.m_lobbyId )
    , m_name( src.m_name )
    , m_phase( src.m_phase )
    , m_bossId( src.m_bossId )
    , m_members( src.m_members )
    , m_slots( src.m_slots )
    , m_settings( src.m_settings )
    , m_activeVote( src.m_activeVote )
    , m_chatBackend( src.m_chatBackend )
    , m_chatChannel( src.m_chatChannel )
    , m_allowRelayOnly( src.m_allowRelayOnly )
    , m_relayAvailable( src.m_relayAvailable )
    , m_relayUnavailableReason( src.m_relayUnavailableReason )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyState::~CLobbyState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyState&
CLobbyState::operator=( const CLobbyState& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_lobbyId = src.m_lobbyId;
        m_name = src.m_name;
        m_phase = src.m_phase;
        m_bossId = src.m_bossId;
        m_members = src.m_members;
        m_slots = src.m_slots;
        m_settings = src.m_settings;
        m_activeVote = src.m_activeVote;
        m_chatBackend = src.m_chatBackend;
        m_chatChannel = src.m_chatChannel;
        m_allowRelayOnly = src.m_allowRelayOnly;
        m_relayAvailable = src.m_relayAvailable;
        m_relayUnavailableReason = src.m_relayUnavailableReason;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CLobbyMember*
CLobbyState::FindMember( const CORE::CString& memberId )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_members.size(); ++i )
        if ( m_members[ i ].m_id == memberId )
            return &m_members[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CLobbyMember*
CLobbyState::FindMember( const CORE::CString& memberId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_members.size(); ++i )
        if ( m_members[ i ].m_id == memberId )
            return &m_members[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CLobbySlot*
CLobbyState::FindSlot( UInt32 index )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_slots.size(); ++i )
        if ( m_slots[ i ].m_index == index )
            return &m_slots[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CLobbySlot*
CLobbyState::FindSlot( UInt32 index ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_slots.size(); ++i )
        if ( m_slots[ i ].m_index == index )
            return &m_slots[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CLobbySlot*
CLobbyState::FindSlotOfMember( const CORE::CString& memberId )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_slots.size(); ++i )
        if ( m_slots[ i ].m_memberId == memberId && !memberId.IsNULLOrEmpty() )
            return &m_slots[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CLobbySlot*
CLobbyState::FindSlotOfMember( const CORE::CString& memberId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_slots.size(); ++i )
        if ( m_slots[ i ].m_memberId == memberId && !memberId.IsNULLOrEmpty() )
            return &m_slots[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CLobbyState::GetPlayerCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_members.size(); ++i )
        if ( !m_members[ i ].IsSpectator() )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CLobbyState::GetSpectatorCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_members.size() - GetPlayerCount();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLobbyState::GetSetting( const CORE::CString& key ) const
{GUCEF_TRACE;

    return m_settings.GetValueAlways( key ).AsString();
}

/*-------------------------------------------------------------------------*/

void
CLobbyState::SetSetting( const CORE::CString& key, const CORE::CString& value )
{GUCEF_TRACE;

    m_settings.SetAllowMultipleValues( false );
    m_settings.Set( key, value );
}

/*-------------------------------------------------------------------------*/

bool
CLobbyState::Serialize( CORE::CDataNode& domRootNode                        ,
                        const CORE::CDataNodeSerializableSettings& serializerSettings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "lobbyId", m_lobbyId );
    domRootNode.SetAttribute( "name", m_name );
    domRootNode.SetAttribute( "phase", CORE::CString( LobbyPhaseToString( m_phase ) ) );
    domRootNode.SetAttribute( "bossId", m_bossId );
    domRootNode.SetAttribute( "chatBackend", m_chatBackend );
    domRootNode.SetAttribute( "chatChannel", m_chatChannel );
    domRootNode.SetAttribute( "allowRelayOnly", m_allowRelayOnly );
    domRootNode.SetAttribute( "relayAvailable", m_relayAvailable );
    domRootNode.SetAttribute( "relayUnavailableReason", m_relayUnavailableReason );

    CORE::CDataNode* membersNode = domRootNode.AddChild( "members", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_members.size(); ++i )
        m_members[ i ].Serialize( *membersNode->AddChild( "member", GUCEF_DATATYPE_OBJECT ) );

    CORE::CDataNode* slotsNode = domRootNode.AddChild( "slots", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_slots.size(); ++i )
        m_slots[ i ].Serialize( *slotsNode->AddChild( "slot", GUCEF_DATATYPE_OBJECT ) );

    domRootNode.SetAttributesOfChildByName( "settings", m_settings );
    m_activeVote.Serialize( *domRootNode.AddChild( "activeVote", GUCEF_DATATYPE_OBJECT ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyState::Deserialize( const CORE::CDataNode& domRootNode                  ,
                          const CORE::CDataNodeSerializableSettings& serializerSettings )
{GUCEF_TRACE;

    m_lobbyId = domRootNode.GetAttributeValueOrChildValueByName( "lobbyId" ).AsString( CORE::CString::Empty, true );
    m_name = domRootNode.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
    m_phase = StringToLobbyPhase( domRootNode.GetAttributeValueOrChildValueByName( "phase" ).AsString( CORE::CString::Empty, true ) );
    m_bossId = domRootNode.GetAttributeValueOrChildValueByName( "bossId" ).AsString( CORE::CString::Empty, true );
    m_chatBackend = domRootNode.GetAttributeValueOrChildValueByName( "chatBackend" ).AsString( CORE::CString::Empty, true );
    m_chatChannel = domRootNode.GetAttributeValueOrChildValueByName( "chatChannel" ).AsString( CORE::CString::Empty, true );
    m_allowRelayOnly = domRootNode.GetAttributeValueOrChildValueByName( "allowRelayOnly" ).AsBool( true, true );
    m_relayAvailable = domRootNode.GetAttributeValueOrChildValueByName( "relayAvailable" ).AsBool( false, true );
    m_relayUnavailableReason = domRootNode.GetAttributeValueOrChildValueByName( "relayUnavailableReason" ).AsString( CORE::CString::Empty, true );

    m_members.clear();
    const CORE::CDataNode* membersNode = domRootNode.FindChild( "members" );
    if ( GUCEF_NULL != membersNode )
    {
        CORE::CDataNode::const_iterator i = membersNode->ConstBegin();
        while ( i != membersNode->ConstEnd() )
        {
            m_members.push_back( CLobbyMember() );
            m_members.back().Deserialize( *(*i) );
            ++i;
        }
    }

    m_slots.clear();
    const CORE::CDataNode* slotsNode = domRootNode.FindChild( "slots" );
    if ( GUCEF_NULL != slotsNode )
    {
        CORE::CDataNode::const_iterator i = slotsNode->ConstBegin();
        while ( i != slotsNode->ConstEnd() )
        {
            m_slots.push_back( CLobbySlot() );
            m_slots.back().Deserialize( *(*i) );
            ++i;
        }
    }

    domRootNode.GetAttributesOfChildByName( "settings", m_settings );
    m_settings.SetAllowMultipleValues( false );

    m_activeVote.Clear();
    const CORE::CDataNode* voteNode = domRootNode.FindChild( "activeVote" );
    if ( GUCEF_NULL != voteNode )
        m_activeVote.Deserialize( *voteNode );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CLobbyState::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CLobbyState( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLobbyState::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::MULTIPLAY::CLobbyState";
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
