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

#ifndef GUCEF_MULTIPLAY_CGAMELISTINGENTRY_H
#define GUCEF_MULTIPLAY_CGAMELISTINGENTRY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_MULTIPLAY_MACROS_H
#include "gucefMULTIPLAY_macros.h"
#define GUCEF_MULTIPLAY_MACROS_H
#endif /* GUCEF_MULTIPLAY_MACROS_H ? */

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
 *  A game or lobby as a listing shows it, whichever provider found it.
 *  The endpoints are URI strings such as tcp://host:port or ws://host:port/path, so listings need no networking
 *  module to be passed around.
 */
class GUCEF_MULTIPLAY_EXPORT_CPP CGameListingEntry : public CORE::CIDataNodeSerializable
{
    public:

    enum EKind
    {
        KIND_LOBBY            = 0 ,
        KIND_GAME_IN_PROGRESS = 1
    };
    typedef enum EKind TKind;

    /**
     *  Keys of 'extra' that a list of games reads when the listing has them: what the status of the row says in words instead of
     *  the kind, a short detail, the text of the join button for this row, and whether the row can be joined or watched at all
     *  (the listings of a lobby service that has rules of its own: "true" or "false")
     */
    static const char* const ExtraStatusText;
    static const char* const ExtraDetailText;
    static const char* const ExtraJoinText;
    static const char* const ExtraCanJoin;
    static const char* const ExtraCanSpectate;

    /**
     *  More keys of 'extra', for a list of games that are played over time (a game by mail): the group the row belongs to (a short word, what the filter on the
     *  group looks for), whether the row needs the player now ("true": it is the player's turn, an answer is waited for) so that the list can put it first and
     *  make it stand out, and when the player's turn ends (the time in ms since the Unix epoch, a number in text) so that the list puts the nearest end first
     */
    static const char* const ExtraGroup;
    static const char* const ExtraAttention;
    static const char* const ExtraDeadline;

    /** Key of 'extra': the lobby service the listing is a lobby of. Its endpoints are those of the service then, which all of its lobbies share */
    static const char* const ExtraLobbyService;

    /** Key of 'extra': the endpoint at which the provider of the listing reached its server. It is known to work from here, which an endpoint that a server announces need not */
    static const char* const ExtraReachedAt;

    CORE::CString m_listingId;
    TKind m_kind;
    CORE::CString m_name;
    CORE::CString m_gameId;
    CORE::CString m_gameVersion;
    CORE::CString m_mapName;
    CORE::CString m_modeName;
    UInt32 m_players;
    UInt32 m_maxPlayers;
    UInt32 m_spectators;
    bool m_passworded;
    CORE::CString m_hostName;
    CORE::CString::StringVector m_endpoints;
    CORE::CString m_backendName;                  /**< the provider that found it */
    CORE::CValueList m_extra;
    Int32 m_pingMs;                               /**< -1 when unknown */
    CORE::CDateTime m_lastSeen;

    CGameListingEntry( void );

    CGameListingEntry( const CGameListingEntry& src );

    virtual ~CGameListingEntry();

    CGameListingEntry& operator=( const CGameListingEntry& src );

    /** Whether the advertised content is the same: everything except the ping and when it was last seen */
    bool HasSameContent( const CGameListingEntry& other ) const;

    /** Whether the two share an endpoint */
    bool SharesEndpointWith( const CGameListingEntry& other ) const;

    /** Puts an endpoint before all others, in the place of the one with the same address when there is one: what is in front is tried first */
    static void PutEndpointFirst( CORE::CString::StringVector& endpoints, const CORE::CString& endpoint );

    /** Adds an endpoint that is not there yet. Of an endpoint with and without its parameters, such as the key of the server, the one with them stays */
    static void AddEndpoint( CORE::CString::StringVector& endpoints, const CORE::CString& endpoint );

    /** Whether it is a lobby of a lobby service: the listing id tells the lobby, the endpoints do not */
    bool IsOnLobbyService( void ) const;

    bool IsFull( void ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* KindToString( TKind kind );

    static TKind StringToKind( const CORE::CString& kind );

    /**
     *  Takes apart an endpoint URI: scheme://host:port/path
     *
     *  @return false when there is no host and port in it
     */
    static bool ParseEndpoint( const CORE::CString& endpoint ,
                               CORE::CString& scheme         ,
                               CORE::CString& host           ,
                               UInt16& port                  ,
                               CORE::CString& path           );

    static CORE::CString MakeEndpoint( const CORE::CString& scheme, const CORE::CString& host, UInt16 port );
};

/*-------------------------------------------------------------------------*/

/**
 *  A list of listings, the result data of CILobbyService::Browse()
 */
class GUCEF_MULTIPLAY_EXPORT_CPP CGameListingList : public CORE::CICloneable
{
    public:

    typedef GUCEF::vector< CGameListingEntry > TGameListingEntryVector;

    TGameListingEntryVector listings;

    CGameListingList( void );

    CGameListingList( const CGameListingList& src );

    virtual ~CGameListingList();

    CGameListingList& operator=( const CGameListingList& src );

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name GetCloneableTypeName() says, see CORE::CICloneable::CloneableAs() */
    static const char* CloneableTypeName( void );

    /** Gets the list out of a ready future that ended well: false when the future has no list as its data */
    static bool TryGetFromFuture( const CORE::CFutureResult& future, CGameListingList& list );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MULTIPLAY_CGAMELISTINGENTRY_H ? */
