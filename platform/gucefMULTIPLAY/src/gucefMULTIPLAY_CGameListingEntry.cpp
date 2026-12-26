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

#ifndef GUCEF_CORE_CTASK_H
#include "gucefCORE_CTask.h"
#define GUCEF_CORE_CTASK_H
#endif /* GUCEF_CORE_CTASK_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefMULTIPLAY_CGameListingEntry.h"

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

const char* const CGameListingEntry::ExtraStatusText = "statusText";
const char* const CGameListingEntry::ExtraDetailText = "detailText";
const char* const CGameListingEntry::ExtraJoinText = "joinText";
const char* const CGameListingEntry::ExtraCanJoin = "canJoin";
const char* const CGameListingEntry::ExtraCanSpectate = "canSpectate";
const char* const CGameListingEntry::ExtraGroup = "group";
const char* const CGameListingEntry::ExtraAttention = "attention";
const char* const CGameListingEntry::ExtraDeadline = "deadline";
const char* const CGameListingEntry::ExtraLobbyService = "lobbyService";
const char* const CGameListingEntry::ExtraReachedAt = "reachedAt";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGameListingEntry::CGameListingEntry( void )
    : CORE::CIDataNodeSerializable()
    , m_listingId()
    , m_kind( KIND_LOBBY )
    , m_name()
    , m_gameId()
    , m_gameVersion()
    , m_mapName()
    , m_modeName()
    , m_players( 0 )
    , m_maxPlayers( 0 )
    , m_spectators( 0 )
    , m_passworded( false )
    , m_hostName()
    , m_endpoints()
    , m_backendName()
    , m_extra()
    , m_pingMs( -1 )
    , m_lastSeen()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGameListingEntry::CGameListingEntry( const CGameListingEntry& src )
    : CORE::CIDataNodeSerializable( src )
    , m_listingId( src.m_listingId )
    , m_kind( src.m_kind )
    , m_name( src.m_name )
    , m_gameId( src.m_gameId )
    , m_gameVersion( src.m_gameVersion )
    , m_mapName( src.m_mapName )
    , m_modeName( src.m_modeName )
    , m_players( src.m_players )
    , m_maxPlayers( src.m_maxPlayers )
    , m_spectators( src.m_spectators )
    , m_passworded( src.m_passworded )
    , m_hostName( src.m_hostName )
    , m_endpoints( src.m_endpoints )
    , m_backendName( src.m_backendName )
    , m_extra( src.m_extra )
    , m_pingMs( src.m_pingMs )
    , m_lastSeen( src.m_lastSeen )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGameListingEntry::~CGameListingEntry()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGameListingEntry&
CGameListingEntry::operator=( const CGameListingEntry& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_listingId = src.m_listingId;
        m_kind = src.m_kind;
        m_name = src.m_name;
        m_gameId = src.m_gameId;
        m_gameVersion = src.m_gameVersion;
        m_mapName = src.m_mapName;
        m_modeName = src.m_modeName;
        m_players = src.m_players;
        m_maxPlayers = src.m_maxPlayers;
        m_spectators = src.m_spectators;
        m_passworded = src.m_passworded;
        m_hostName = src.m_hostName;
        m_endpoints = src.m_endpoints;
        m_backendName = src.m_backendName;
        m_extra = src.m_extra;
        m_pingMs = src.m_pingMs;
        m_lastSeen = src.m_lastSeen;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CGameListingEntry::HasSameContent( const CGameListingEntry& other ) const
{GUCEF_TRACE;

    if ( m_listingId != other.m_listingId || m_kind != other.m_kind || m_name != other.m_name || m_gameId != other.m_gameId ||
         m_gameVersion != other.m_gameVersion || m_mapName != other.m_mapName || m_modeName != other.m_modeName ||
         m_players != other.m_players || m_maxPlayers != other.m_maxPlayers || m_spectators != other.m_spectators ||
         m_passworded != other.m_passworded || m_hostName != other.m_hostName || m_endpoints != other.m_endpoints ||
         m_backendName != other.m_backendName || m_extra.GetKeyCount() != other.m_extra.GetKeyCount() )
        return false;

    UInt32 keyCount = m_extra.GetKeyCount();
    for ( UInt32 i=0; i<keyCount; ++i )
    {
        CORE::CString key = m_extra.GetKey( i ).AsString();
        if ( !other.m_extra.HasKey( key ) || other.m_extra.GetValueAlways( key ).AsString() != m_extra.GetValueAlways( key ).AsString() )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGameListingEntry::SharesEndpointWith( const CGameListingEntry& other ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_endpoints.size(); ++i )
        for ( size_t n=0; n<other.m_endpoints.size(); ++n )
            if ( m_endpoints[ i ] == other.m_endpoints[ n ] )
                return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGameListingEntry::PutEndpointFirst( CORE::CString::StringVector& endpoints, const CORE::CString& endpoint )
{GUCEF_TRACE;

    const CORE::CString address = endpoint.SubstrToChar( '?', true );
    CORE::CString::StringVector ordered;
    ordered.push_back( endpoint );
    for ( size_t i=0; i<endpoints.size(); ++i )
        if ( endpoints[ i ].SubstrToChar( '?', true ) != address )
            ordered.push_back( endpoints[ i ] );
    endpoints.swap( ordered );
}

/*-------------------------------------------------------------------------*/

void
CGameListingEntry::AddEndpoint( CORE::CString::StringVector& endpoints, const CORE::CString& endpoint )
{GUCEF_TRACE;

    const bool hasParams = endpoint.HasChar( '?' ) >= 0;
    const CORE::CString address = endpoint.SubstrToChar( '?', true );
    for ( size_t i=0; i<endpoints.size(); ++i )
    {
        if ( endpoints[ i ] == endpoint )
            return;
        if ( endpoints[ i ].SubstrToChar( '?', true ) != address )
            continue;
        if ( !hasParams )
            return;
        if ( endpoints[ i ].HasChar( '?' ) < 0 )
        {
            endpoints[ i ] = endpoint;
            return;
        }
    }
    endpoints.push_back( endpoint );
}

/*-------------------------------------------------------------------------*/

bool
CGameListingEntry::IsOnLobbyService( void ) const
{GUCEF_TRACE;

    return !m_extra.GetValueAlways( ExtraLobbyService ).AsString().IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CGameListingEntry::IsFull( void ) const
{GUCEF_TRACE;

    return m_maxPlayers > 0 && m_players >= m_maxPlayers;
}

/*-------------------------------------------------------------------------*/

const char*
CGameListingEntry::KindToString( TKind kind )
{GUCEF_TRACE;

    return KIND_GAME_IN_PROGRESS == kind ? "game" : "lobby";
}

/*-------------------------------------------------------------------------*/

CGameListingEntry::TKind
CGameListingEntry::StringToKind( const CORE::CString& kind )
{GUCEF_TRACE;

    CORE::CString lower = kind.Lowercase();
    if ( "game" == lower || "in-progress" == lower || "game_in_progress" == lower )
        return KIND_GAME_IN_PROGRESS;
    return KIND_LOBBY;
}

/*-------------------------------------------------------------------------*/

bool
CGameListingEntry::ParseEndpoint( const CORE::CString& endpoint ,
                                  CORE::CString& scheme         ,
                                  CORE::CString& host           ,
                                  UInt16& port                  ,
                                  CORE::CString& path           )
{GUCEF_TRACE;

    scheme.Clear();
    host.Clear();
    path.Clear();
    port = 0;

    CORE::CString rest = endpoint;
    Int32 schemeEnd = endpoint.HasSubstr( "://", true );
    if ( schemeEnd >= 0 )
    {
        scheme = endpoint.SubstrToIndex( (UInt32) schemeEnd, true ).Lowercase();
        rest = endpoint.CutChars( (UInt32) schemeEnd + 3, true, 0 );
    }

    Int32 pathStart = rest.HasChar( '/' );
    if ( pathStart >= 0 )
    {
        path = rest.CutChars( (UInt32) pathStart, true, 0 );
        rest = rest.SubstrToIndex( (UInt32) pathStart, true );
    }

    Int32 portStart = rest.HasChar( ':', false );
    if ( portStart <= 0 )
        return false;
    host = rest.SubstrToIndex( (UInt32) portStart, true );
    port = CORE::StringToUInt16( rest.CutChars( (UInt32) portStart + 1, true, 0 ), 0 );
    return 0 != port && !host.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGameListingEntry::MakeEndpoint( const CORE::CString& scheme, const CORE::CString& host, UInt16 port )
{GUCEF_TRACE;

    return scheme + "://" + host + ":" + CORE::UInt16ToString( port );
}

/*-------------------------------------------------------------------------*/

bool
CGameListingEntry::Serialize( CORE::CDataNode& domRootNode                        ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "listingId", m_listingId );
    domRootNode.SetAttribute( "kind", CORE::CString( KindToString( m_kind ) ) );
    domRootNode.SetAttribute( "name", m_name );
    domRootNode.SetAttribute( "gameId", m_gameId );
    domRootNode.SetAttribute( "gameVersion", m_gameVersion );
    domRootNode.SetAttribute( "mapName", m_mapName );
    domRootNode.SetAttribute( "modeName", m_modeName );
    domRootNode.SetAttribute( "players", m_players );
    domRootNode.SetAttribute( "maxPlayers", m_maxPlayers );
    domRootNode.SetAttribute( "spectators", m_spectators );
    domRootNode.SetAttribute( "passworded", m_passworded );
    domRootNode.SetAttribute( "hostName", m_hostName );
    domRootNode.SetAttribute( "backendName", m_backendName );
    domRootNode.SetAttribute( "pingMs", m_pingMs );
    domRootNode.SetAttribute( "lastSeen", m_lastSeen.ToIso8601DateTimeString( true, true ) );
    domRootNode.SetValuesOfChildByName( "endpoints", m_endpoints );
    domRootNode.SetAttributesOfChildByName( "extra", m_extra );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGameListingEntry::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_listingId = domRootNode.GetAttributeValueOrChildValueByName( "listingId" ).AsString( CORE::CString::Empty, true );
    m_kind = StringToKind( domRootNode.GetAttributeValueOrChildValueByName( "kind" ).AsString( CORE::CString::Empty, true ) );
    m_name = domRootNode.GetAttributeValueOrChildValueByName( "name" ).AsString( CORE::CString::Empty, true );
    m_gameId = domRootNode.GetAttributeValueOrChildValueByName( "gameId" ).AsString( CORE::CString::Empty, true );
    m_gameVersion = domRootNode.GetAttributeValueOrChildValueByName( "gameVersion" ).AsString( CORE::CString::Empty, true );
    m_mapName = domRootNode.GetAttributeValueOrChildValueByName( "mapName" ).AsString( CORE::CString::Empty, true );
    m_modeName = domRootNode.GetAttributeValueOrChildValueByName( "modeName" ).AsString( CORE::CString::Empty, true );
    m_players = domRootNode.GetAttributeValueOrChildValueByName( "players" ).AsUInt32( 0, true );
    m_maxPlayers = domRootNode.GetAttributeValueOrChildValueByName( "maxPlayers" ).AsUInt32( 0, true );
    m_spectators = domRootNode.GetAttributeValueOrChildValueByName( "spectators" ).AsUInt32( 0, true );
    m_passworded = domRootNode.GetAttributeValueOrChildValueByName( "passworded" ).AsBool( false, true );
    m_hostName = domRootNode.GetAttributeValueOrChildValueByName( "hostName" ).AsString( CORE::CString::Empty, true );
    m_backendName = domRootNode.GetAttributeValueOrChildValueByName( "backendName" ).AsString( CORE::CString::Empty, true );
    m_pingMs = domRootNode.GetAttributeValueOrChildValueByName( "pingMs" ).AsInt32( -1, true );
    CORE::CString seen = domRootNode.GetAttributeValueOrChildValueByName( "lastSeen" ).AsString( CORE::CString::Empty, true );
    if ( !seen.IsNULLOrEmpty() )
        m_lastSeen.FromIso8601DateTimeString( seen );
    domRootNode.GetValuesOfChildByName( "endpoints", m_endpoints );
    domRootNode.GetAttributesOfChildByName( "extra", m_extra );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CGameListingEntry::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CGameListingEntry( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGameListingEntry::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::MULTIPLAY::CGameListingEntry";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

CGameListingList::CGameListingList( void )
    : CORE::CICloneable()
    , listings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGameListingList::CGameListingList( const CGameListingList& src )
    : CORE::CICloneable( src )
    , listings( src.listings )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGameListingList::~CGameListingList()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGameListingList&
CGameListingList::operator=( const CGameListingList& src )
{GUCEF_TRACE;

    if ( &src != this )
        listings = src.listings;
    return *this;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CGameListingList::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CGameListingList( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CGameListingList::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CGameListingList::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::MULTIPLAY::CGameListingList";
}

/*-------------------------------------------------------------------------*/

bool
CGameListingList::TryGetFromFuture( const CORE::CFutureResult& future, CGameListingList& list )
{GUCEF_TRACE;

    if ( future.HasNoFuture() || !future.IsReady() )
        return false;
    CORE::CTaskPtr task = future.GetResult();
    if ( task.IsNULL() || CORE::TASKSTATUS_FINISHED != task->GetTaskStatus() )
        return false;
    const CGameListingList* data = CORE::CICloneable::CloneableAs< CGameListingList >( task->GetTaskData() );
    if ( GUCEF_NULL == data )
        return false;
    list = *data;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
