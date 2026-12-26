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

#ifndef GUCEF_MULTIPLAY_CLOBBYCREATEPARAMS_H
#define GUCEF_MULTIPLAY_CLOBBYCREATEPARAMS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MULTIPLAY_CLOBBYSTATE_H
#include "gucefMULTIPLAY_CLobbyState.h"
#define GUCEF_MULTIPLAY_CLOBBYSTATE_H
#endif /* GUCEF_MULTIPLAY_CLOBBYSTATE_H ? */

#ifndef GUCEF_DRN_CDRNSECURITYPOLICY_H
#include "gucefDRN_CDRNSecurityPolicy.h"
#define GUCEF_DRN_CDRNSECURITYPOLICY_H
#endif /* GUCEF_DRN_CDRNSECURITYPOLICY_H ? */

#ifndef GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H
#include "gucefDRN_CDRNLeaderElectionSettings.h"
#define GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H
#endif /* GUCEF_DRN_CDRNLEADERELECTIONSETTINGS_H ? */

#ifndef GUCEF_MULTIPLAY_CLOBBYSETTINGSSCHEMA_H
#include "gucefMULTIPLAY_CLobbySettingsSchema.h"
#define GUCEF_MULTIPLAY_CLOBBYSETTINGSSCHEMA_H
#endif /* GUCEF_MULTIPLAY_CLOBBYSETTINGSSCHEMA_H ? */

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
 *  A player the maker of a lobby asks to take part, for a lobby whose members are not reached through a connection (a game by mail):
 *  who they are, how to reach them and optionally the code that identifies them
 */
class GUCEF_MULTIPLAY_EXPORT_CPP CLobbyInvitation
{
    public:

    CORE::CString m_name;
    CORE::CString m_contact;                  /**< how to reach the player, for example a mail address */
    CORE::CString m_code;                     /**< what identifies the player when the maker knows it already (a public key), empty otherwise */

    CLobbyInvitation( void );
    CLobbyInvitation( const CORE::CString& invitedName, const CORE::CString& invitedContact, const CORE::CString& invitedCode = CORE::CString::Empty );

    bool operator==( const CLobbyInvitation& other ) const;
};

typedef GUCEF::vector< CLobbyInvitation > TLobbyInvitationVector;

/*-------------------------------------------------------------------------*/

/**
 *  What a lobby is made with
 */
class GUCEF_MULTIPLAY_EXPORT_CPP CLobbyCreateParams : public CORE::CIConfigurable
{
    public:

    CORE::CString m_name;
    CORE::CString m_password;                 /**< empty for none */
    UInt32 m_maxPlayers;
    bool m_allowSpectators;
    bool m_isPublic;                          /**< listed on the internet, otherwise on the LAN only */
    CORE::CString m_gameId;
    CORE::CString m_gameVersion;
    CLobbySettingsSchema m_schema;
    CORE::CValueList m_initialSettings;       /**< on top of the defaults of the schema */
    CLobbyState::TSlotVector m_slots;
    TGameTopology m_topology;
    DRN::CDRNSecurityPolicy m_securityPolicy;     /**< the game's policy: its nodes, session and tokens; a lobby server refuses one weaker than its minimum */
    TLobbyInvitationVector m_invitations;         /**< the players asked to take part, for a lobby service that invites by name; empty for the others */
    bool m_allowRelayOnly;                        /**< members may ask to be reached through relays only; the server's rule can forbid it for all lobbies */
    DRN::CDRNLeaderElectionSettings m_leaderElection; /**< how the game goes on without its host, off by default */

    CLobbyCreateParams( void );

    CLobbyCreateParams( const CLobbyCreateParams& src );

    virtual ~CLobbyCreateParams();

    CLobbyCreateParams& operator=( const CLobbyCreateParams& src );

    /** The settings the lobby starts with: the defaults of the schema with the initial settings over them */
    void GetStartSettings( CORE::CValueList& settings ) const;

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MULTIPLAY_CLOBBYCREATEPARAMS_H ? */
