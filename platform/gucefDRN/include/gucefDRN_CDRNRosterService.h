/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNROSTERSERVICE_H
#define GUCEF_DRN_CDRNROSTERSERVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CIDRNSESSIONPART_H
#include "gucefDRN_CIDRNSessionPart.h"
#define GUCEF_DRN_CIDRNSESSIONPART_H
#endif /* GUCEF_DRN_CIDRNSESSIONPART_H ? */

#ifndef GUCEF_DRN_CDRNLEADERROSTER_H
#include "gucefDRN_CDRNLeaderRoster.h"
#define GUCEF_DRN_CDRNLEADERROSTER_H
#endif /* GUCEF_DRN_CDRNLEADERROSTER_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERRETURNINFO_H
#include "gucefDRN_CDRNMemberReturnInfo.h"
#define GUCEF_DRN_CDRNMEMBERRETURNINFO_H
#endif /* GUCEF_DRN_CDRNMEMBERRETURNINFO_H ? */

#ifndef GUCEF_DRN_CDRNMISSINGMEMBERINFO_H
#include "gucefDRN_CDRNMissingMemberInfo.h"
#define GUCEF_DRN_CDRNMISSINGMEMBERINFO_H
#endif /* GUCEF_DRN_CDRNMISSINGMEMBERINFO_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CDRNPeerLink;
class CDRNSession;

/**
 *  The roster of a session: who is a member, who is heard, who is missing (messages ROSTER and ROSTER_ACK). The leader
 *  changes it, the others take it over; a change counts when a quorum of the old and of the new version has it.
 *
 *  One version is under way at a time, and it adds or removes one member at most. So a quorum of any version shares a
 *  member with a quorum of the one before and of the one after it, also for who holds a version that does not count yet.
 *  A member that left in good order takes part in nothing any more: it counts as having consented. What the leader of a
 *  roster of one gives out counts at once, as every quorum of a roster of two has the leader in it.
 *
 *  A new member is named with the next version. While one that joined a moment ago is missing the ones after it wait until
 *  they were there for askAfterMs: who joins and vanishes again and again fills no more than one place, as the session
 *  removes only members that no roster names.
 *
 *  Missing is a member that the leader does not hear, for the others by the word of the leader; who does not hear the
 *  leader goes by its own links. A member is not heard when its link is closed, or when nothing came from it for
 *  suspectAfterMs in which this node worked.
 *  It tells the users of the leadership and the application of missing, returned and dropped members
 *  (CDRNSession::NotifyMemberMissing() and the like), and starts and stops CDRNReconnector.
 */
class GUCEF_DRN_EXPORT_CPP CDRNRosterService : public CIDRNSessionPart
{
    public:

    explicit CDRNRosterService( CDRNSession& session );

    virtual ~CDRNRosterService();

    /** The roster that holds. Before the first one: version 0 */
    const CDRNLeaderRoster& GetRoster( void ) const;

    /** Leader: the version that waits for its quorum and that some members can have, NULL for none */
    const CDRNLeaderRoster* GetRosterUnderWay( void ) const;

    /** Makes a roster from the members and the settings the session has here: the next version, in the same term */
    void BuildRoster( CDRNLeaderRoster& roster ) const;

    /**
     *  Whether something came from the member within suspectAfterMs; true for the local member. On a standby link the time
     *  is at least that of StandbyEchoesUntilSilent echoes, as it carries little else
     */
    bool IsHeard( UInt32 peerId ) const;

    /**
     *  The same for a leader, by the clock instead of by the time in which this node worked: the others count on its silence
     *  by theirs. What came in after a pause of this node counts as of before the pause, it can have waited that long.
     *  The way to the member has to work as well: a member that gets no answers holds back what it has to say, also that
     *  it follows another leader, while its packets still arrive
     */
    bool IsHeardByClock( UInt32 peerId, UInt64 nodeNow ) const;

    /** The members heard, the local one included */
    UInt32 GetHeardCount( void ) const;

    /** A quorum of the roster is heard */
    bool HasQuorum( void ) const;

    bool IsMissing( UInt32 peerId ) const;

    /** The member is in the roster that holds or in the version under way */
    bool IsNamed( UInt32 peerId ) const;

    void GetMissing( TDRNMissingMemberInfoVector& missing ) const;

    /**
     *  Leader: gives out a roster made with BuildRoster(). It holds when a quorum of the old and of the new one
     *  acknowledged it. False when a change is under way, no quorum is heard, or it differs by more than one member. The end
     *  of relay-only of a member is kept in that case too: the next version says it
     */
    bool ChangeRoster( const CDRNLeaderRoster& roster );

    /**
     *  Leader: takes members out of the roster and keeps a record of each, one after the other as the changes of the
     *  roster get their quorum. The users, the application and the session hear of each when it counts. With REASON_ALONE
     *  it is the other one of two members with a vote, and counts at once. False, and nobody is dropped, when one of them is
     *  no member
     */
    bool DropMembers( const TDRNPeerIdVector& peerIds, CDRNDroppedMemberInfo::TReason reason );

    /** The roster of a new term: it holds at once */
    void AdoptRoster( const CDRNLeaderRoster& roster );

    virtual bool OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartTick( UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberAdmitted( UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberJoined( UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberRemoved( UInt32 peerId, UInt32 reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberLinkUp( UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** What this node knows of another member by its own link, and what it told of it */
    class CMemberState
    {
        public:

        UInt64 lastReceiveTime;             /**< of its link */
        UInt64 heardAtWorkTime;             /**< m_workTime when that changed last */
        UInt64 cameAfter;                   /**< node clock: what was received last can not have come before this, 0 = nothing did */
        bool wasHeard;
        bool isTrying;                      /**< CDRNReconnector was started for it */
        bool isAnnounced;                   /**< the session told that it joined */
        bool isMissing;                     /**< told as missing */
        UInt64 missingSince;                /**< node clock */
        UInt32 timesMissing;

        CMemberState( void );
    };

    typedef GUCEF::map< UInt32, CMemberState > TMemberStateMap;
    typedef GUCEF::vector< CDRNMemberReturnInfo > TReturnVector;

    /** Echoes of a standby link that have to stay out before the member counts as silent */
    static const UInt32 StandbyEchoesUntilSilent = 3;

    static bool Contains( const TDRNPeerIdVector& peerIds, UInt32 peerId );
    static bool HasSameContent( const CDRNLeaderRoster& a, const CDRNLeaderRoster& b );
    const CDRNPeerLink* GetLink( UInt32 peerId ) const;
    CMemberState& GetOrAddState( UInt32 peerId );
    /** The first roster has the times all members count on */
    void TakeTimes( const CDRNLeaderRoster& roster );
    void CheckHeard( UInt64 nodeNow );
    void CheckMissing( UInt64 nodeNow );

    // leader

    UInt32 GetConsentCount( const CDRNLeaderRoster& roster ) const;
    bool MayChange( void ) const;

    /** A member in the roster is missing that was not there for askAfterMs */
    bool IsNewcomerMissing( void ) const;

    /** Whether the next version can name a member that no version names yet */
    bool MayBeNamed( UInt32 peerId, bool isNewcomerMissing ) const;

    /** Members that waited for their place in the roster can have it, and those that are lost meanwhile go */
    void CheckNewcomers( void );
    void KeepEndOfRelayOnly( const CDRNLeaderRoster& roster );
    bool MakeNext( CDRNLeaderRoster& next ) const;
    bool GiveNext( void );
    void Give( const CDRNLeaderRoster& roster );
    bool SendRoster( UInt32 toPeerId, const CDRNLeaderRoster& roster );
    void GiveAgain( UInt64 nodeNow );
    void CheckConsent( void );
    void TakeEffect( void );
    bool OnRosterAck( UInt32 fromPeerId, CDRNWireReader& reader );

    // the others

    bool OnRoster( UInt32 fromPeerId, CDRNWireReader& reader );
    bool HasUsersOf( const CDRNLeaderRoster& roster, CORE::CString& lacking ) const;
    void SendAck( void );

    void CollectChanges( const CDRNLeaderRoster& previous );
    void TellChanges( void );

    CDRNRosterService( const CDRNRosterService& src );
    CDRNRosterService& operator=( const CDRNRosterService& src );

    CDRNSession* m_session;
    CDRNLeaderRoster m_roster;              /**< that holds; on a member that does not lead the newest one it got */
    TMemberStateMap m_states;               /**< of the other members */
    UInt64 m_workTime;                      /**< microseconds this node worked, a long pause between two ticks does not count */
    UInt64 m_lastTick;
    UInt64 m_tickBefore;                    /**< the one before m_lastTick */

    CDRNLeaderRoster m_given;               /**< leader: the version under way */
    bool m_isGiven;
    UInt64 m_givenTime;                     /**< node clock */
    TDRNPeerIdVector m_acks;                /**< who acknowledged it */
    TDRNPeerIdVector m_leftMembers;         /**< who left in good order and is in a roster yet */
    TDRNDroppedMemberInfoVector m_toDrop;   /**< decided, waits for its turn */
    TDRNPeerIdVector m_noRelayOnly;         /**< leader: members that ended relay-only, whatever a roster says */
    bool m_isChangeWanted;                  /**< the roster may not be what the session is */

    bool m_isAckOwed;
    TDRNDroppedMemberInfoVector m_untoldDrops;
    TReturnVector m_untoldReturns;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNROSTERSERVICE_H ? */
