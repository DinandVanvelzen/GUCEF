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

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#include "gucefMULTIPLAY_CLobbyCreateParams.h"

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

CLobbyInvitation::CLobbyInvitation( void )
    : m_name()
    , m_contact()
    , m_code()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyInvitation::CLobbyInvitation( const CORE::CString& invitedName, const CORE::CString& invitedContact, const CORE::CString& invitedCode )
    : m_name( invitedName )
    , m_contact( invitedContact )
    , m_code( invitedCode )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLobbyInvitation::operator==( const CLobbyInvitation& other ) const
{GUCEF_TRACE;

    return m_name == other.m_name && m_contact == other.m_contact && m_code == other.m_code;
}

/*-------------------------------------------------------------------------*/

CLobbyCreateParams::CLobbyCreateParams( void )
    : CORE::CIConfigurable()
    , m_name()
    , m_password()
    , m_maxPlayers( 8 )
    , m_allowSpectators( true )
    , m_isPublic( false )
    , m_gameId()
    , m_gameVersion()
    , m_schema()
    , m_initialSettings()
    , m_slots()
    , m_topology( GAMETOPOLOGY_CLIENT_SERVER )
    , m_securityPolicy()
    , m_invitations()
    , m_allowRelayOnly( true )
    , m_leaderElection()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyCreateParams::CLobbyCreateParams( const CLobbyCreateParams& src )
    : CORE::CIConfigurable( src )
    , m_name( src.m_name )
    , m_password( src.m_password )
    , m_maxPlayers( src.m_maxPlayers )
    , m_allowSpectators( src.m_allowSpectators )
    , m_isPublic( src.m_isPublic )
    , m_gameId( src.m_gameId )
    , m_gameVersion( src.m_gameVersion )
    , m_schema( src.m_schema )
    , m_initialSettings( src.m_initialSettings )
    , m_slots( src.m_slots )
    , m_topology( src.m_topology )
    , m_securityPolicy( src.m_securityPolicy )
    , m_invitations( src.m_invitations )
    , m_allowRelayOnly( src.m_allowRelayOnly )
    , m_leaderElection( src.m_leaderElection )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyCreateParams::~CLobbyCreateParams()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLobbyCreateParams&
CLobbyCreateParams::operator=( const CLobbyCreateParams& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_name = src.m_name;
        m_password = src.m_password;
        m_maxPlayers = src.m_maxPlayers;
        m_allowSpectators = src.m_allowSpectators;
        m_isPublic = src.m_isPublic;
        m_gameId = src.m_gameId;
        m_gameVersion = src.m_gameVersion;
        m_schema = src.m_schema;
        m_initialSettings = src.m_initialSettings;
        m_slots = src.m_slots;
        m_topology = src.m_topology;
        m_securityPolicy = src.m_securityPolicy;
        m_invitations = src.m_invitations;
        m_allowRelayOnly = src.m_allowRelayOnly;
        m_leaderElection = src.m_leaderElection;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CLobbyCreateParams::GetStartSettings( CORE::CValueList& settings ) const
{GUCEF_TRACE;

    settings.DeleteAll();
    settings.SetAllowMultipleValues( false );
    for ( size_t i=0; i<m_schema.m_settings.size(); ++i )
        settings.Set( m_schema.m_settings[ i ].m_key, m_schema.m_settings[ i ].m_defaultValue );
    UInt32 keyCount = m_initialSettings.GetKeyCount();
    for ( UInt32 i=0; i<keyCount; ++i )
        settings.Set( m_initialSettings.GetKey( i ).AsString(), m_initialSettings.GetValueAlways( m_initialSettings.GetKey( i ) ).AsString() );
}

/*-------------------------------------------------------------------------*/

bool
CLobbyCreateParams::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    config.SetAttribute( "name", m_name );
    config.SetAttribute( "password", m_password );
    config.SetAttribute( "maxPlayers", m_maxPlayers );
    config.SetAttribute( "allowSpectators", m_allowSpectators );
    config.SetAttribute( "isPublic", m_isPublic );
    config.SetAttribute( "allowRelayOnly", m_allowRelayOnly );
    m_leaderElection.SaveConfig( *config.AddChild( "LeaderElection", GUCEF_DATATYPE_OBJECT ) );
    config.SetAttribute( "gameId", m_gameId );
    config.SetAttribute( "gameVersion", m_gameVersion );
    config.SetAttribute( "topology", CORE::CString( GameTopologyToString( m_topology ) ) );
    m_schema.SaveConfig( *config.AddChild( "schema", GUCEF_DATATYPE_OBJECT ) );
    m_securityPolicy.SaveConfig( *config.AddChild( "securityPolicy", GUCEF_DATATYPE_OBJECT ) );
    config.SetAttributesOfChildByName( "initialSettings", m_initialSettings );
    CORE::CDataNode* slotsNode = config.AddChild( "slots", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_slots.size(); ++i )
        m_slots[ i ].Serialize( *slotsNode->AddChild( "slot", GUCEF_DATATYPE_OBJECT ) );
    if ( !m_invitations.empty() )
    {
        CORE::CDataNode* invitationsNode = config.AddChild( "invitations", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<m_invitations.size(); ++i )
        {
            CORE::CDataNode* invitation = invitationsNode->AddChild( "invitation", GUCEF_DATATYPE_OBJECT );
            invitation->SetAttribute( "name", m_invitations[ i ].m_name );
            invitation->SetAttribute( "contact", m_invitations[ i ].m_contact );
            invitation->SetAttribute( "code", m_invitations[ i ].m_code );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLobbyCreateParams::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    m_name = config.GetAttributeValueOrChildValueByName( "name" ).AsString( m_name, true );
    m_password = config.GetAttributeValueOrChildValueByName( "password" ).AsString( m_password, true );
    m_maxPlayers = config.GetAttributeValueOrChildValueByName( "maxPlayers" ).AsUInt32( m_maxPlayers, true );
    m_allowSpectators = config.GetAttributeValueOrChildValueByName( "allowSpectators" ).AsBool( m_allowSpectators, true );
    m_isPublic = config.GetAttributeValueOrChildValueByName( "isPublic" ).AsBool( m_isPublic, true );
    m_allowRelayOnly = config.GetAttributeValueOrChildValueByName( "allowRelayOnly" ).AsBool( m_allowRelayOnly, true );
    const CORE::CDataNode* electionNode = config.FindChild( "LeaderElection" );
    if ( GUCEF_NULL != electionNode && !m_leaderElection.LoadConfig( *electionNode ) )
        return false;
    m_gameId = config.GetAttributeValueOrChildValueByName( "gameId" ).AsString( m_gameId, true );
    m_gameVersion = config.GetAttributeValueOrChildValueByName( "gameVersion" ).AsString( m_gameVersion, true );
    m_topology = StringToGameTopology( config.GetAttributeValueOrChildValueByName( "topology" ).AsString( CORE::CString( GameTopologyToString( m_topology ) ), true ) );
    const CORE::CDataNode* schemaNode = config.FindChild( "schema" );
    if ( GUCEF_NULL != schemaNode )
        m_schema.LoadConfig( *schemaNode );
    const CORE::CDataNode* policyNode = config.FindChild( "securityPolicy" );
    if ( GUCEF_NULL != policyNode && !m_securityPolicy.LoadConfig( *policyNode ) )
        return false;
    config.GetAttributesOfChildByName( "initialSettings", m_initialSettings );
    const CORE::CDataNode* slotsNode = config.FindChild( "slots" );
    if ( GUCEF_NULL != slotsNode )
    {
        m_slots.clear();
        CORE::CDataNode::const_iterator i = slotsNode->ConstBegin();
        while ( i != slotsNode->ConstEnd() )
        {
            m_slots.push_back( CLobbySlot() );
            m_slots.back().Deserialize( *(*i) );
            ++i;
        }
    }
    const CORE::CDataNode* invitationsNode = config.FindChild( "invitations" );
    if ( GUCEF_NULL != invitationsNode )
    {
        m_invitations.clear();
        CORE::CDataNode::const_iterator i = invitationsNode->ConstBegin();
        while ( i != invitationsNode->ConstEnd() )
        {
            m_invitations.push_back( CLobbyInvitation( (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true )    ,
                                                     (*i)->GetAttributeValueOrChildValueByName( "contact" ).AsString( CORE::CString::Empty, true ) ,
                                                     (*i)->GetAttributeValueOrChildValueByName( "code" ).AsString( CORE::CString::Empty, true )    ) );
            ++i;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLobbyCreateParams::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::MULTIPLAY::CLobbyCreateParams";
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
