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

#ifndef GUCEF_DRN_CDRNRECONNECTOR_H
#define GUCEF_DRN_CDRNRECONNECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CIDRNSESSIONPART_H
#include "gucefDRN_CIDRNSessionPart.h"
#define GUCEF_DRN_CIDRNSESSIONPART_H
#endif /* GUCEF_DRN_CIDRNSESSIONPART_H ? */

#ifndef GUCEF_DRN_CDRNCONNECTOR_H
#include "gucefDRN_CDRNConnector.h"
#define GUCEF_DRN_CDRNCONNECTOR_H
#endif /* GUCEF_DRN_CDRNCONNECTOR_H ? */

#ifndef GUCEF_DRN_CDRNMEMBERCONTACT_H
#include "gucefDRN_CDRNMemberContact.h"
#define GUCEF_DRN_CDRNMEMBERCONTACT_H
#endif /* GUCEF_DRN_CDRNMEMBERCONTACT_H ? */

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

class CDRNEndpointList;
class CDRNSession;

/**
 *  Tries every way to a member that is missing until it has contact or is told to stop, and passes on how a member can be
 *  reached (message CONTACT). The roster service starts and stops it. It links with CDRNMeshLinks::ConnectTo() and hears of
 *  success with OnMemberLinkUp().
 *
 *  The ways, all tried at once: every endpoint known of the member (local, mapped, public, at a relay), those other members
 *  had contact at, and the links of other members that hear both, which pass packets on that they cannot read
 *  (CDRNRelayClient::BindOverLink()). It starts at once and again after CDRNSessionSettings::directLinkRetryMs, twice as long
 *  every time up to directLinkRetryMaxMs; anything new about the member starts it at the first interval again. With
 *  directLinkRetryMs 0 it tries nothing, it does help the others.
 *
 *  CONTACT, a message about a member:
 *  - about its sender: the endpoints the sender has;
 *  - without endpoints and not passed on for: the sender is looking for the member and asks who hears it;
 *  - else: the sender has contact with the member, at these endpoints, and may pass packets on for it.
 *
 *  What another member says of a third one is hearsay: it is tried, with the key the member is known to have, and never
 *  replaces what is known. Whoever answers has to prove to be the member with the ticket of the pair.
 *
 *  Of two members that each went on alone (CDRNLeaderElectionSettings::TWOMEMBERS_CONTINUE) each keeps looking for the other
 *  one, which is no member any more. When they meet, both prove themselves with the ticket they had and tell their progress
 *  (CIDRNLeadershipUser): the higher one stays, equal the lower peer id. Both come to the same result, GetMeeting() has it.
 *  CDRNLeaderService does the rest: the one that ends joins the other one, which knows it by its ticket.
 *  Every function runs under the node lock on the node's thread.
 */
class GUCEF_DRN_EXPORT_CPP CDRNReconnector : public CIDRNSessionPart
{
    public:

    /** Two sides that went on apart met again */
    class GUCEF_DRN_EXPORT_CPP CMeeting
    {
        public:

        UInt32 peerId;                  /**< of the member at the other side */
        UInt64 progress;                /**< of the other side */
        UInt64 ownProgress;
        bool isOwnToEnd;                /**< this side ends and joins the other one, else the other way around */
        CORE::CString endpoints;        /**< where the other one can be reached, by what this one knows */
        CORE::CDynamicBuffer ticket;    /**< the two had, the proof when one joins the other */

        CMeeting( void );
    };

    explicit CDRNReconnector( CDRNSession& session );

    virtual ~CDRNReconnector();

    /** The member is missing: there is no link with it, or there is one and nothing comes over it */
    void Start( UInt32 peerId );

    /** The member is back, dropped or gone */
    void Stop( UInt32 peerId );

    bool IsTrying( UInt32 peerId ) const;

    /** Trying, and no link was made with the member a moment ago: one that is there does not work */
    bool IsWithoutContact( UInt32 peerId ) const;

    /** The result, false while the two did not meet */
    bool GetMeeting( CMeeting& meeting ) const;

    /** A JOIN of one that is no member. True when it is the member this one went on without, and was answered */
    bool OnMeetingJoin( CDRNPeerLink& link, UInt32 peerId, const CORE::CDynamicBuffer& proof, CDRNWireReader& reader );

    /** It is the member this one went on without, by its ticket: it can have its peer id again */
    bool IsApart( const CDRNPeerLink& link, UInt32 peerId, const CORE::CDynamicBuffer& proof ) const;

    /** The member this one went on without is a member again */
    void ForgetApart( UInt32 peerId );

    /** An answer to a JOIN over a link that belongs to no session. False when it is not one of this session */
    bool OnMeetingAnswer( CDRNPeerLink& link, const CDRNLinkMessage& message );

    virtual bool OnPartMessage( UInt32 fromPeerId, UInt32 opcode, CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartTick( UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPartReset( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberRemoved( UInt32 peerId, UInt32 reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberLinkUp( UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< UInt32, CORE::CString > TEndpointsMap;
    typedef GUCEF::map< UInt32, bool > TCarrierUseMap;

    /** A member that is tried */
    class CTry
    {
        public:

        UInt64 nextRound;
        UInt64 lastRound;
        UInt64 delay;                   /**< from the next round to the one after */
        UInt32 rounds;
        UInt64 contactSince;            /**< a link was made, 0 = none */
        bool isConnectDue;              /**< a round came while the attempt before it was under way */
        bool isSelfToBeTold;            /**< the member is heard elsewhere: it gets the endpoints of this one */
        TEndpointsMap hearsay;          /**< the endpoints others named, by the peer id of who did */
        TCarrierUseMap carriers;        /**< the members that pass packets on for it, true = and the way through it was tried */
        CORE::CString lastWays;         /**< of the last round, and the ticket: what is left when it is dropped */
        CORE::CDynamicBuffer ticket;

        CTry( void );
    };

    /** A member this one is bound at, over the link with it */
    class CCarrier
    {
        public:

        CDRNPeerLinkPtr link;
        UInt64 lastNeeded;

        CCarrier( void );
    };

    /** The member this one went on without */
    class CApart
    {
        public:

        CORE::CString endpoints;
        CORE::CDynamicBuffer ticket;
        CDRNConnectorPtr connector;
        CDRNPeerLinkPtr link;           /**< to it, until it answered */
        UInt64 deadline;                /**< for the answer */
        UInt64 nextTry;
        UInt64 delay;
        bool isProgressSaid;
        UInt64 ownProgress;             /**< as it was said first: with one number both sides come to the same result, however often they meet */
        bool isMet;
        UInt64 progress;                /**< of the other side */

        CApart( void );
    };

    /** When the others are told again of a member the leader misses */
    class CWord
    {
        public:

        UInt64 next;
        UInt64 delay;

        CWord( void );
    };

    typedef GUCEF::map< UInt32, CApart > TApartMap;
    typedef GUCEF::map< UInt32, CWord > TWordMap;
    typedef GUCEF::map< UInt32, CTry > TTryMap;
    typedef GUCEF::map< UInt32, CCarrier > TCarrierMap;
    typedef GUCEF::map< UInt64, UInt64 > TPairTimeMap;
    typedef GUCEF::vector< UInt32 > TPeerIdVector;

    CDRNReconnector( const CDRNReconnector& src );
    CDRNReconnector& operator=( const CDRNReconnector& src );

    void Work( UInt32 peerId, UInt64 nodeNow );
    void CheckCarriers( UInt64 nodeNow );

    /** Who hears a member that the leader misses tells the others, before they vote on it */
    void CheckMissedByLeader( UInt64 nodeNow );
    UInt64 GetLongestDelay( void ) const;

    /** The member is dropped because this one goes on alone: it is looked for from now on, as one that is no member */
    void KeepApart( UInt32 peerId, const CTry& memberTry );
    void LookForApart( UInt64 nodeNow );
    static void EndAttempt( CApart& apart );
    void SayProgress( CApart& apart );
    void OnMet( UInt32 peerId, CApart& apart, UInt64 progress );
    static void OnNews( CTry& memberTry, UInt64 firstDelay );
    UInt64 GetFirstDelay( void ) const;

    /** Every way to the member there is now, the ones this member knows of itself first */
    void GetWays( UInt32 peerId, CDRNEndpointList& ways ) const;

    /** The key the member is known to have, empty when it is not known */
    CORE::CString GetKnownKey( UInt32 peerId ) const;
    static CORE::CString GetKeyIn( const CORE::CString& endpoints );

    /** What this member can say of where another one is reached */
    CORE::CString GetContactEndpoints( UInt32 peerId ) const;

    /** The link with a member that is heard and is not itself passed on by a member, NULL without */
    CDRNPeerLinkPtr GetOwnLink( UInt32 peerId ) const;

    /** This member can pass packets on between the two */
    bool CanCarry( UInt32 peerId, UInt32 otherPeerId ) const;

    void OnOwnWord( UInt32 fromPeerId, const CORE::CString& endpoints );
    void OnRequest( UInt32 fromPeerId, UInt32 peerId );
    void OnHearsay( UInt32 fromPeerId, const CDRNMemberContact& contact );
    void BindAt( UInt32 carrierPeerId );

    void SendContact( UInt32 toPeerId, UInt32 aboutPeerId, const CORE::CString& endpoints, bool passesOn );
    void SendRequests( UInt32 peerId );
    void SendSelf( UInt32 toPeerId );
    void SpreadContact( UInt32 peerId );
    void GetHeardMembers( UInt32 exceptPeerId, TPeerIdVector& peerIds ) const;

    CDRNSession* m_session;
    TTryMap m_tries;                /**< by peer id */
    TEndpointsMap m_working;        /**< where this member itself reached others last, by peer id */
    TCarrierMap m_carriers;         /**< by peer id */
    TPairTimeMap m_requests;        /**< when a member asked for another one last */
    TWordMap m_words;               /**< by the peer id of the missed member */
    TApartMap m_apart;              /**< by peer id: one at most */
    UInt64 m_nextUpkeep;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNRECONNECTOR_H ? */
