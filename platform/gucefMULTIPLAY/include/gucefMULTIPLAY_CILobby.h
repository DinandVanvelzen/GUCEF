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

#ifndef GUCEF_MULTIPLAY_CILOBBY_H
#define GUCEF_MULTIPLAY_CILOBBY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MULTIPLAY_CLOBBYSTATE_H
#include "gucefMULTIPLAY_CLobbyState.h"
#define GUCEF_MULTIPLAY_CLOBBYSTATE_H
#endif /* GUCEF_MULTIPLAY_CLOBBYSTATE_H ? */

#ifndef GUCEF_MULTIPLAY_CLOBBYPRESENTATION_H
#include "gucefMULTIPLAY_CLobbyPresentation.h"
#define GUCEF_MULTIPLAY_CLOBBYPRESENTATION_H
#endif /* GUCEF_MULTIPLAY_CLOBBYPRESENTATION_H ? */

#ifndef GUCEF_MULTIPLAY_CLOBBYSETTINGSSCHEMA_H
#include "gucefMULTIPLAY_CLobbySettingsSchema.h"
#define GUCEF_MULTIPLAY_CLOBBYSETTINGSSCHEMA_H
#endif /* GUCEF_MULTIPLAY_CLOBBYSETTINGSSCHEMA_H ? */

#ifndef GUCEF_MULTIPLAY_CLAUNCHDESCRIPTION_H
#include "gucefMULTIPLAY_CLaunchDescription.h"
#define GUCEF_MULTIPLAY_CLAUNCHDESCRIPTION_H
#endif /* GUCEF_MULTIPLAY_CLAUNCHDESCRIPTION_H ? */

#ifndef GUCEF_MULTIPLAY_CLOBBYRELAYONLYINFO_H
#include "gucefMULTIPLAY_CLobbyRelayOnlyInfo.h"
#define GUCEF_MULTIPLAY_CLOBBYRELAYONLYINFO_H
#endif /* GUCEF_MULTIPLAY_CLOBBYRELAYONLYINFO_H ? */

#ifndef GUCEF_MULTIPLAY_CLOBBYHOSTREPORT_H
#include "gucefMULTIPLAY_CLobbyHostReport.h"
#define GUCEF_MULTIPLAY_CLOBBYHOSTREPORT_H
#endif /* GUCEF_MULTIPLAY_CLOBBYHOSTREPORT_H ? */

#ifndef GUCEF_MULTIPLAY_CLOBBYGAMERESULT_H
#include "gucefMULTIPLAY_CLobbyGameResult.h"
#define GUCEF_MULTIPLAY_CLOBBYGAMERESULT_H
#endif /* GUCEF_MULTIPLAY_CLOBBYGAMERESULT_H ? */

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

/** The data of VoteStartedEvent and VoteEndedEvent */
class GUCEF_MULTIPLAY_EXPORT_CPP CLobbyVoteEventData : public CORE::CICloneable
{
    public:

    CLobbyVote m_vote;
    bool m_passed;            /**< VoteEndedEvent: whether the vote passed */

    CLobbyVoteEventData( void );

    CLobbyVoteEventData( const CLobbyVote& vote, bool passed );

    virtual ~CLobbyVoteEventData();

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

/** The data of RequestRefusedEvent */
class GUCEF_MULTIPLAY_EXPORT_CPP CLobbyRefusalEventData : public CORE::CICloneable
{
    public:

    CORE::CString m_what;     /**< the request: "setting", "proposal", "vote", "slot", "faction", "colour", "slotKind", "ready", "spectator", "kick", "transferBoss", "start", "forceStart" */
    CORE::CString m_reason;

    CLobbyRefusalEventData( void );

    CLobbyRefusalEventData( const CORE::CString& what, const CORE::CString& reason );

    virtual ~CLobbyRefusalEventData();

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

/** The data of WitnessVoteEvent: the answer of the witness of a game's leader election */
class GUCEF_MULTIPLAY_EXPORT_CPP CLobbyWitnessVoteEventData : public CORE::CICloneable
{
    public:

    UInt32 m_term;
    CORE::CString m_digest;       /**< hex, as asked about */
    bool m_isGiven;               /**< whether the witness gave its vote */

    CLobbyWitnessVoteEventData( void );

    CLobbyWitnessVoteEventData( UInt32 term, const CORE::CString& digest, bool isGiven );

    virtual ~CLobbyWitnessVoteEventData();

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

/**
 *  A lobby the local player is a member of, as a lobby service gives it.
 *
 *  The requests return whether they could be made; whether they are granted is up to the host side, which applies
 *  the CLobbyRules. A granted request shows as a LobbyStateChangedEvent, a refused one as a RequestRefusedEvent.
 *  The state is the same for every member.
 */
class GUCEF_MULTIPLAY_EXPORT_CPP CILobby : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent LobbyStateChangedEvent;   /**< TLobbyStateChangedEventData: the changed paths, such as "phase", "boss", "members", "slots", "vote", "settings/<key>" */
    static const CORE::CEvent MemberJoinedEvent;        /**< TMemberEventData: the member id */
    static const CORE::CEvent MemberLeftEvent;          /**< TMemberEventData: the member id */
    static const CORE::CEvent VoteStartedEvent;         /**< CLobbyVoteEventData */
    static const CORE::CEvent VoteEndedEvent;           /**< CLobbyVoteEventData with the outcome */
    static const CORE::CEvent CountdownEvent;           /**< TCountdownEventData: the seconds left, -1 when it was cancelled */
    static const CORE::CEvent LaunchEvent;              /**< CLaunchDescription for the local member */
    static const CORE::CEvent LobbyClosedEvent;         /**< TLobbyClosedEventData: the reason */
    static const CORE::CEvent RequestRefusedEvent;      /**< CLobbyRefusalEventData */
    static const CORE::CEvent TokenRenewedEvent;        /**< TTokenRenewedEventData: the new game token, see RenewToken() */
    static const CORE::CEvent GameResultEvent;          /**< CLobbyGameResultEventData: what the members report, see ReportGameResult() */
    static const CORE::CEvent GameHostChangedEvent;     /**< TMemberEventData: the member id of the host the lobby takes the game's host to be, see ReportHostChange() */
    static const CORE::CEvent WitnessVoteEvent;         /**< CLobbyWitnessVoteEventData, see RequestWitnessVote() */

    typedef CORE::TCloneableStringVector    TLobbyStateChangedEventData;
    typedef CORE::TCloneableString          TMemberEventData;
    typedef CORE::TCloneableInt32           TCountdownEventData;
    typedef CORE::TCloneableString          TLobbyClosedEventData;
    typedef CORE::TCloneableString          TTokenRenewedEventData;
    typedef CLobbyWitnessVoteEventData      TWitnessVoteEventData;

    static void RegisterEvents( void );

    CILobby( void );

    virtual ~CILobby();

    virtual const CLobbyState& GetState( void ) const = 0;

    virtual const CLobbySettingsSchema& GetSchema( void ) const = 0;

    virtual const CORE::CString& GetLocalMemberId( void ) const = 0;

    virtual bool IsBoss( void ) const;

    /** Applies when the change policy of the setting lets the local member, else it becomes a proposal */
    virtual bool SetSetting( const CORE::CString& key, const CORE::CString& value ) = 0;

    virtual bool ProposeSetting( const CORE::CString& key, const CORE::CString& value ) = 0;

    virtual bool Vote( const CORE::CString& voteId, bool yes ) = 0;

    virtual bool SetReady( bool ready ) = 0;

    virtual bool SetSpectator( bool spectate ) = 0;

    virtual bool RequestSlot( UInt32 slotIndex ) = 0;

    virtual bool SetFaction( const CORE::CString& faction ) = 0;

    virtual bool SetColour( const CORE::CString& colour ) = 0;

    /** Boss only */
    virtual bool Kick( const CORE::CString& memberId ) = 0;

    /** Boss only */
    virtual bool TransferBoss( const CORE::CString& memberId ) = 0;

    /**
     *  Boss only: kicks the member and keeps it out of the lobby. The default implementation: the lobby has no bans.
     */
    virtual bool Ban( const CORE::CString& memberId );

    /**
     *  Reports a member for the people who run the service to look at, with why. The default implementation: the
     *  lobby takes no reports.
     */
    virtual bool ReportPlayer( const CORE::CString& memberId, const CORE::CString& reason );

    /** Boss only: opens, closes or gives an AI a slot */
    virtual bool SetSlotKind( UInt32 slotIndex, TLobbySlotKind kind, const CORE::CString& aiType ) = 0;

    /** The boss starts when the rules allow it, another player starts a vote to start */
    virtual bool RequestStart( void ) = 0;

    /** Boss only, when the rules allow a force start */
    virtual bool ForceStart( void ) = 0;

    virtual bool Leave( void ) = 0;

    /**
     *  Asks another player to take part, for a lobby whose members are not reached through a connection (a game by mail): 'contact' is
     *  how to reach the player, 'code' what identifies the player when the local member knows it already. The default implementation:
     *  the lobby does not invite by name
     */
    virtual bool Invite( const CORE::CString& name, const CORE::CString& contact, const CORE::CString& code );

    /**
     *  Closes the lobby for everybody, or proposes to: the way a lobby is ended that cannot be ended by leaving it (a game by mail, where the members
     *  decide by vote or a boss decides). The default implementation: a lobby on a live connection is ended when its host leaves it (Leave())
     */
    virtual bool Cancel( void );

    /**
     *  What a screen of the lobby shows and offers the local member now. The default implementation is what a member of a lobby on a
     *  live connection is offered, from the state of the lobby and the role of the local member; a lobby with other rules overrides it
     */
    virtual CLobbyPresentation GetPresentation( void ) const;

    // The default implementations of everything below: the lobby does not offer it

    /** Whether the local member can ask to be reached only through relays, and whether it does */
    virtual CLobbyRelayOnlyInfo GetRelayOnlyInfo( void ) const;

    /**
     *  Asks that no other member learns an address of the local member, and that the local member learns none of
     *  theirs: the game then connects through relays only. A member that joins with it on is never listed with an
     *  address; see CILobbyService::SetRelayOnly().
     */
    virtual bool SetRelayOnly( bool relayOnly );

    /** Boss only: whether members of the lobby may be relay-only */
    virtual bool SetRelayOnlyAllowed( bool allowed );

    /** Asks for a new game token for the game the local member is in, answered by TokenRenewedEvent */
    virtual bool RenewToken( void );

    /**
     *  To be made by every member of a game with a leader election when the leader changes, so that the lobby names
     *  the new host to those who join late. The lobby takes it once a quorum of the match reports the same host.
     */
    virtual bool ReportHostChange( const CLobbyHostReport& report );

    /** To be made by every member when the game drops members: they stop counting towards the quorum */
    virtual bool ReportMembersDropped( const CORE::CString::StringVector& memberIds );

    /** To be made by every member when the game ends */
    virtual bool ReportGameResult( const CLobbyGameResult& result );

    /**
     *  Asks the lobby for its vote on the winner of a round of the game's leader election, see CLobbyElectionWitness.
     *  Answered by WitnessVoteEvent; a lobby gives one vote per term.
     *
     *  @param leaseMs  how long a leader counts on the vote after it asked. A later term gets the vote only when nobody asked
     *                  for the one that was given for so long; until then there is no answer
     */
    virtual bool RequestWitnessVote( UInt32 term, UInt32 winnerPeerId, const UInt8* digest, UInt32 leaseMs = 0 );

    private:

    CILobby( const CILobby& src );
    CILobby& operator=( const CILobby& src );
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CILobby, MT::CMutex >    CILobbyPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MULTIPLAY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MULTIPLAY_CILOBBY_H ? */
