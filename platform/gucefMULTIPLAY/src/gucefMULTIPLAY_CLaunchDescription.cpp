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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefMULTIPLAY_CLaunchDescription.h"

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

CLaunchMember::CLaunchMember( void )
    : m_id()
    , m_name()
    , m_role( LOBBYMEMBERROLE_PLAYER )
    , m_slot( -1 )
    , m_endpoints()
    , m_publicKey()
    , m_integrity()
    , m_relayOnly( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLaunchMember::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "id", m_id );
    node.SetAttribute( "name", m_name );
    node.SetAttribute( "role", CORE::CString( LobbyMemberRoleToString( m_role ) ) );
    node.SetAttribute( "slot", m_slot );
    node.SetValuesOfChildByName( "endpoints", m_endpoints );
    if ( !m_publicKey.IsNULLOrEmpty() )
        node.SetAttribute( "publicKey", m_publicKey );
    if ( m_integrity.GetKeyCount() > 0 )
        node.SetAttributesOfChildByName( "integrity", m_integrity );
    if ( m_relayOnly )
        node.SetAttribute( "relayOnly", m_relayOnly );
}

/*-------------------------------------------------------------------------*/

void
CLaunchMember::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_id = node.GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty, true );
    m_name = node.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
    m_role = StringToLobbyMemberRole( node.GetAttributeValueOrChildValueByName( "role" ).AsString( CORE::CString::Empty, true ) );
    m_slot = node.GetAttributeValueOrChildValueByName( "slot" ).AsInt32( -1, true );
    node.GetValuesOfChildByName( "endpoints", m_endpoints );
    m_publicKey = node.GetAttributeValueOrChildValueByName( "publicKey" ).AsString( CORE::CString::Empty, true );
    m_integrity.Clear();
    node.GetAttributesOfChildByName( "integrity", m_integrity );
    m_relayOnly = node.GetAttributeValueOrChildValueByName( "relayOnly" ).AsBool( false, true );
}

/*-------------------------------------------------------------------------*/

CLaunchDescription::CLaunchDescription( void )
    : CORE::CIDataNodeSerializable()
    , m_gameId()
    , m_gameVersion()
    , m_lobbyId()
    , m_sessionName()
    , m_topology( GAMETOPOLOGY_CLIENT_SERVER )
    , m_serverMemberId()
    , m_sequencerMemberId()
    , m_members()
    , m_settings()
    , m_slots()
    , m_localMemberId()
    , m_token()
    , m_relay()
    , m_spectator( false )
    , m_serverPublicKey()
    , m_securityPolicy()
    , m_relays()
    , m_allowRelayOnly( false )
    , m_leaderElection()
    , m_hostPeerId( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLaunchDescription::CLaunchDescription( const CLaunchDescription& src )
    : CORE::CIDataNodeSerializable( src )
    , m_gameId( src.m_gameId )
    , m_gameVersion( src.m_gameVersion )
    , m_lobbyId( src.m_lobbyId )
    , m_sessionName( src.m_sessionName )
    , m_topology( src.m_topology )
    , m_serverMemberId( src.m_serverMemberId )
    , m_sequencerMemberId( src.m_sequencerMemberId )
    , m_members( src.m_members )
    , m_settings( src.m_settings )
    , m_slots( src.m_slots )
    , m_localMemberId( src.m_localMemberId )
    , m_token( src.m_token )
    , m_relay( src.m_relay )
    , m_spectator( src.m_spectator )
    , m_serverPublicKey( src.m_serverPublicKey )
    , m_securityPolicy( src.m_securityPolicy )
    , m_relays( src.m_relays )
    , m_allowRelayOnly( src.m_allowRelayOnly )
    , m_leaderElection( src.m_leaderElection )
    , m_hostPeerId( src.m_hostPeerId )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLaunchDescription::~CLaunchDescription()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLaunchDescription&
CLaunchDescription::operator=( const CLaunchDescription& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_gameId = src.m_gameId;
        m_gameVersion = src.m_gameVersion;
        m_lobbyId = src.m_lobbyId;
        m_sessionName = src.m_sessionName;
        m_topology = src.m_topology;
        m_serverMemberId = src.m_serverMemberId;
        m_sequencerMemberId = src.m_sequencerMemberId;
        m_members = src.m_members;
        m_settings = src.m_settings;
        m_slots = src.m_slots;
        m_localMemberId = src.m_localMemberId;
        m_token = src.m_token;
        m_relay = src.m_relay;
        m_spectator = src.m_spectator;
        m_serverPublicKey = src.m_serverPublicKey;
        m_securityPolicy = src.m_securityPolicy;
        m_relays = src.m_relays;
        m_allowRelayOnly = src.m_allowRelayOnly;
        m_leaderElection = src.m_leaderElection;
        m_hostPeerId = src.m_hostPeerId;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const CLaunchMember*
CLaunchDescription::FindMember( const CORE::CString& memberId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_members.size(); ++i )
        if ( m_members[ i ].m_id == memberId )
            return &m_members[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescription::GetHostEndpoints( CORE::CString::StringVector& endpoints ) const
{GUCEF_TRACE;

    const CORE::CString& hostId = GAMETOPOLOGY_PEER_TO_PEER == m_topology ? m_sequencerMemberId : m_serverMemberId;
    const CLaunchMember* host = FindMember( hostId );
    if ( GUCEF_NULL == host )
        return false;
    endpoints.insert( endpoints.end(), host->m_endpoints.begin(), host->m_endpoints.end() );
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  Whether an endpoint of a relay-only member can be used as it is: an endpoint of Epic Online Services shows no address,
 *  and whoever is relay-only there has the relays of Epic forced
 */
static bool
IsThroughPlatformRelay( const DRN::CDRNEndpoint& endpoint )
{GUCEF_TRACE;

    return "eos-p2p" == endpoint.GetChannelType();
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescription::IsLocalMemberHost( void ) const
{GUCEF_TRACE;

    const CORE::CString& hostId = GAMETOPOLOGY_PEER_TO_PEER == m_topology ? m_sequencerMemberId : m_serverMemberId;
    return !m_localMemberId.IsNULLOrEmpty() && hostId == m_localMemberId;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescription::IsLocalMemberRelayOnly( void ) const
{GUCEF_TRACE;

    const CLaunchMember* member = FindMember( m_localMemberId );
    return GUCEF_NULL != member && member->m_relayOnly;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescription::GetRelayBinding( DRN::CDRNEndpoint& relayService, CORE::CString& realm, UInt32& relayPeerId ) const
{GUCEF_TRACE;

    if ( m_relay.IsNULLOrEmpty() || !relayService.FromString( m_relay ) )
        return false;
    realm = m_sessionName;
    relayPeerId = m_hostPeerId;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescription::GetRelayBindings( DRN::CDRNEndpointList& relayServices, CORE::CString& realm ) const
{GUCEF_TRACE;

    realm = m_sessionName;
    CORE::CString::StringVector all( m_relays );
    if ( all.empty() && !m_relay.IsNULLOrEmpty() )
        all.push_back( m_relay );

    bool found = false;
    for ( size_t i=0; i<all.size(); ++i )
    {
        DRN::CDRNEndpoint service;
        if ( service.FromString( all[ i ] ) )
        {
            relayServices.Add( service );
            found = true;
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescription::GetHostEndpoints( DRN::CDRNEndpointList& endpoints ) const
{GUCEF_TRACE;

    CORE::CString::StringVector hostEndpoints;
    bool found = GetHostEndpoints( hostEndpoints );
    // a relay-only member does not connect to anyone directly
    const bool relayOnly = IsLocalMemberRelayOnly();
    for ( size_t i=0; i<hostEndpoints.size(); ++i )
    {
        DRN::CDRNEndpoint endpoint;
        if ( endpoint.FromString( hostEndpoints[ i ] ) && ( !relayOnly || IsThroughPlatformRelay( endpoint ) ) )
            endpoints.Add( endpoint );
    }

    DRN::CDRNEndpointList relayServices;
    CORE::CString realm;
    GetRelayBindings( relayServices, realm );
    for ( UInt32 i=0; i<relayServices.GetCount(); ++i )
    {
        const DRN::CDRNEndpoint& relayService = relayServices.Get( i );
        DRN::CDRNEndpoint relayed( "relay://" + relayService.GetAddress() + "/" + realm + "/" + CORE::ToString( m_hostPeerId ) +
                                   "?via=" + DRN::CDRNEndpoint::SchemeForChannelType( relayService.GetChannelType() ) );
        // the link with the relay runs under the relay's policy and pins its key, the game's link over it under the game's
        CORE::CString relayPolicy = relayService.GetParams().GetValueAlways( "policy" ).AsString( CORE::CString::Empty, true );
        CORE::CString relayKey = relayService.GetParams().GetValueAlways( "key" ).AsString( CORE::CString::Empty, true );
        if ( !relayPolicy.IsNULLOrEmpty() )
            relayed.GetParams().Set( "relayPolicy", CORE::CVariant( relayPolicy ) );
        if ( !relayKey.IsNULLOrEmpty() )
            relayed.GetParams().Set( "relayKey", CORE::CVariant( relayKey ) );
        if ( relayed.IsValid() )
            endpoints.Add( relayed );
    }
    return found && !endpoints.IsEmpty();
}

/*-------------------------------------------------------------------------*/

void
CLaunchDescription::MakeSessionSettings( DRN::CDRNSessionSettings& settings ) const
{GUCEF_TRACE;

    settings = DRN::CDRNSessionSettings();
    settings.m_sessionName = m_sessionName;
    settings.m_topology = GAMETOPOLOGY_PEER_TO_PEER == m_topology ? DRN::DRN_TOPOLOGY_PEER_TO_PEER : DRN::DRN_TOPOLOGY_CLIENT_SERVER;
    settings.m_maxMembers = (UInt32) m_members.size();
    settings.m_securityPolicy = m_securityPolicy;
    settings.m_leaderElection = m_leaderElection;
    settings.m_relayOnly = IsLocalMemberRelayOnly();
    settings.m_allowRelayOnlyMembers = m_allowRelayOnly;
}

/*-------------------------------------------------------------------------*/

void
CLaunchDescription::MakeAuthSettings( DRN::CDRNAuthSettings& settings ) const
{GUCEF_TRACE;

    settings = DRN::CDRNAuthSettings();
    settings.authenticatorType = "token";
    settings.SetSetting( "token", CORE::CVariant( m_token ) );
    settings.SetSetting( "expectedSession", CORE::CVariant( m_sessionName ) );
    if ( !m_serverPublicKey.IsNULLOrEmpty() )
        settings.SetSetting( "issuerPublicKey", CORE::CVariant( m_serverPublicKey ) );
}

/*-------------------------------------------------------------------------*/

void
CLaunchDescription::ApplyToNodeSettings( DRN::CDRNNodeSettings& settings ) const
{GUCEF_TRACE;

    settings.m_securityPolicy = m_securityPolicy;
    if ( IsLocalMemberHost() || GAMETOPOLOGY_PEER_TO_PEER == m_topology || m_leaderElection.m_enabled )
        MakeAuthSettings( settings.m_auth );
    if ( IsLocalMemberRelayOnly() )
    {
        DRN::CDRNEndpointList relayed;
        for ( UInt32 i=0; i<settings.m_listenEndpoints.GetCount(); ++i )
            if ( IsThroughPlatformRelay( settings.m_listenEndpoints.Get( i ) ) )
                relayed.Add( settings.m_listenEndpoints.Get( i ) );
        settings.m_listenEndpoints = relayed;
        settings.m_relayEnabled = false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescription::ToJsonString( CORE::CString& json ) const
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryGetJsonCodec( codec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LaunchDescription: No JSON codec is available" );
        return false;
    }

    CORE::CDataNode root( "launch", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings serializerSettings;
    if ( !Serialize( root, serializerSettings ) )
        return false;

    CORE::CDynamicBuffer buffer;
    CORE::CDynamicBufferAccess access( buffer );
    if ( !codec->StoreDataTree( &root, &access ) )
        return false;

    // The codec writes the text without a terminator
    char terminator = '\0';
    buffer.Append( &terminator, 1 );
    json = CORE::CString( buffer.AsConstTypePtr< char >() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescription::FromJsonString( const CORE::CString& json )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryGetJsonCodec( codec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LaunchDescription: No JSON codec is available" );
        return false;
    }

    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( json.ByteSize() > 0 ? json.ByteSize() - 1 : 0, json.C_String() );
    CORE::CDynamicBufferAccess access( buffer );
    CORE::CDataNode root;
    if ( !codec->BuildDataTree( &root, &access ) )
        return false;

    // A codec may give the document as the root or as its only child
    const CORE::CDataNode* node = &root;
    if ( GUCEF_NULL == root.FindChild( "members" ) && 1 == root.GetNrOfChildNodes() )
        node = *root.ConstBegin();

    CORE::CDataNodeSerializableSettings serializerSettings;
    return Deserialize( *node, serializerSettings );
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescription::Serialize( CORE::CDataNode& domRootNode                        ,
                               const CORE::CDataNodeSerializableSettings& serializerSettings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "gameId", m_gameId );
    domRootNode.SetAttribute( "gameVersion", m_gameVersion );
    domRootNode.SetAttribute( "lobbyId", m_lobbyId );
    domRootNode.SetAttribute( "sessionName", m_sessionName );
    domRootNode.SetAttribute( "topology", CORE::CString( GameTopologyToString( m_topology ) ) );
    domRootNode.SetAttribute( "serverMemberId", m_serverMemberId );
    domRootNode.SetAttribute( "sequencerMemberId", m_sequencerMemberId );
    domRootNode.SetAttribute( "localMemberId", m_localMemberId );
    domRootNode.SetAttribute( "token", m_token );
    domRootNode.SetAttribute( "relay", m_relay );
    domRootNode.SetAttribute( "spectator", m_spectator );
    domRootNode.SetAttribute( "serverPublicKey", m_serverPublicKey );
    m_securityPolicy.SaveConfig( *domRootNode.AddChild( "securityPolicy", GUCEF_DATATYPE_OBJECT ) );
    domRootNode.SetValuesOfChildByName( "relays", m_relays );
    domRootNode.SetAttribute( "allowRelayOnly", m_allowRelayOnly );
    domRootNode.SetAttribute( "hostPeerId", m_hostPeerId );
    m_leaderElection.SaveConfig( *domRootNode.AddChild( "LeaderElection", GUCEF_DATATYPE_OBJECT ) );

    CORE::CDataNode* membersNode = domRootNode.AddChild( "members", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_members.size(); ++i )
        m_members[ i ].Serialize( *membersNode->AddChild( "member", GUCEF_DATATYPE_OBJECT ) );

    CORE::CDataNode* slotsNode = domRootNode.AddChild( "slots", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_slots.size(); ++i )
        m_slots[ i ].Serialize( *slotsNode->AddChild( "slot", GUCEF_DATATYPE_OBJECT ) );

    domRootNode.SetAttributesOfChildByName( "settings", m_settings );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLaunchDescription::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                 const CORE::CDataNodeSerializableSettings& serializerSettings )
{GUCEF_TRACE;

    m_gameId = domRootNode.GetAttributeValueOrChildValueByName( "gameId" ).AsString( CORE::CString::Empty, true );
    m_gameVersion = domRootNode.GetAttributeValueOrChildValueByName( "gameVersion" ).AsString( CORE::CString::Empty, true );
    m_lobbyId = domRootNode.GetAttributeValueOrChildValueByName( "lobbyId" ).AsString( CORE::CString::Empty, true );
    m_sessionName = domRootNode.GetAttributeValueOrChildValueByName( "sessionName" ).AsString( CORE::CString::Empty, true );
    m_topology = StringToGameTopology( domRootNode.GetAttributeValueOrChildValueByName( "topology" ).AsString( CORE::CString::Empty, true ) );
    m_serverMemberId = domRootNode.GetAttributeValueOrChildValueByName( "serverMemberId" ).AsString( CORE::CString::Empty, true );
    m_sequencerMemberId = domRootNode.GetAttributeValueOrChildValueByName( "sequencerMemberId" ).AsString( CORE::CString::Empty, true );
    m_localMemberId = domRootNode.GetAttributeValueOrChildValueByName( "localMemberId" ).AsString( CORE::CString::Empty, true );
    m_token = domRootNode.GetAttributeValueOrChildValueByName( "token" ).AsString( CORE::CString::Empty, true );
    m_relay = domRootNode.GetAttributeValueOrChildValueByName( "relay" ).AsString( CORE::CString::Empty, true );
    m_spectator = domRootNode.GetAttributeValueOrChildValueByName( "spectator" ).AsBool( false, true );
    m_serverPublicKey = domRootNode.GetAttributeValueOrChildValueByName( "serverPublicKey" ).AsString( CORE::CString::Empty, true );
    m_securityPolicy = DRN::CDRNSecurityPolicy();
    const CORE::CDataNode* policyNode = domRootNode.FindChild( "securityPolicy" );
    if ( GUCEF_NULL != policyNode && !m_securityPolicy.LoadConfig( *policyNode ) )
        return false;

    m_relays.clear();
    domRootNode.GetValuesOfChildByName( "relays", m_relays );
    if ( m_relays.empty() && !m_relay.IsNULLOrEmpty() )
        m_relays.push_back( m_relay );
    m_allowRelayOnly = domRootNode.GetAttributeValueOrChildValueByName( "allowRelayOnly" ).AsBool( false, true );
    m_hostPeerId = domRootNode.GetAttributeValueOrChildValueByName( "hostPeerId" ).AsUInt32( 1, true );
    m_leaderElection = DRN::CDRNLeaderElectionSettings();
    const CORE::CDataNode* electionNode = domRootNode.FindChild( "LeaderElection" );
    if ( GUCEF_NULL != electionNode && !m_leaderElection.LoadConfig( *electionNode ) )
        return false;

    m_members.clear();
    const CORE::CDataNode* membersNode = domRootNode.FindChild( "members" );
    if ( GUCEF_NULL != membersNode )
    {
        CORE::CDataNode::const_iterator i = membersNode->ConstBegin();
        while ( i != membersNode->ConstEnd() )
        {
            m_members.push_back( CLaunchMember() );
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
    return !m_lobbyId.IsNULLOrEmpty() || !m_members.empty();
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CLaunchDescription::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CLaunchDescription( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLaunchDescription::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::MULTIPLAY::CLaunchDescription";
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
