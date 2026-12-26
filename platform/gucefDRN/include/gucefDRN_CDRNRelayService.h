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

#ifndef GUCEF_DRN_CDRNRELAYSERVICE_H
#define GUCEF_DRN_CDRNRELAYSERVICE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNPEERLINK_H
#include "gucefDRN_CDRNPeerLink.h"
#define GUCEF_DRN_CDRNPEERLINK_H
#endif /* GUCEF_DRN_CDRNPEERLINK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Results of BIND */
enum TDRNRelayBindResult
{
    DRN_RELAY_BIND_OK           = 0,
    DRN_RELAY_BIND_ID_TAKEN     = 1,    /**< another link has the asked for id in the realm */
    DRN_RELAY_BIND_REFUSED      = 2,    /**< the token was not accepted */
    DRN_RELAY_BIND_NO_SERVICE   = 3,    /**< the node does not relay */
    DRN_RELAY_BIND_FULL         = 4     /**< the relay has as many realms as its security policy allows (maxRelayRealms) */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CDRNNode;

/**
 *  Passes packets between peers that cannot reach each other directly. A peer BINDs its link to the relay under an
 *  id in a realm {realm, id (0 = assign one), token}; FORWARD {to id, packet} is passed to the link bound under that
 *  id as FORWARD {from id, packet}, untouched, so the packet header of the end to end link (sequences, times, acks)
 *  stays intact. One binding per link. A cap on the bytes per second per realm keeps a realm from taking it all.
 *  A realm is there as long as something is bound in it, and the security policy limits how many there are.
 *  Packets are passed on unreliably, whatever lane they came on, and dropped for a peer that does not keep up: nothing
 *  piles up in the relay.
 *
 *  A member of a session can bind over the link it has with this node in the session (CDRNRelayClient::BindOverLink()),
 *  under its own peer id of the session only. Such a link can carry bindings both ways, so what goes to the relay has
 *  ToRelayFlag in the peer id of its FORWARD.
 *
 *  With a leader election the members of a session pass packets on for each other, whether relayEnabled is set or not: in
 *  the realm GetMemberRealm() names, over the links they proved themselves on, and without the token of the relay service,
 *  as the link says who it is. Nobody else gets into such a realm.
 *  Run by the node (relayEnabled, or once a member binds), on its thread.
 */
class GUCEF_DRN_EXPORT_CPP CDRNRelayService
{
    public:

    /** In the peer id of a FORWARD over the link of a session: it goes to the relay service, not to its client */
    static const UInt32 ToRelayFlag = 0x10000;

    /** A packet for a peer whose link has more than this waiting to be sent is dropped */
    static const UInt32 MaxForwardBacklogBytes = 1024 * 1024;

    /** The realm the members of a session with a leader election pass packets on for each other in */
    static CORE::CString GetMemberRealm( const CORE::CString& sessionName );

    explicit CDRNRelayService( CDRNNode& node );

    ~CDRNRelayService();

    /** Handles a RELAY message from a link, false if it is not one for the service */
    bool OnLinkMessage( CDRNPeerLink* link, const CDRNLinkMessage& message );

    void OnLinkClosed( CDRNPeerLink* link );

    /** The node relays no longer (relayEnabled): what is left are the members it passes packets on for */
    void UnbindAllButMembers( void );

    void Tick( UInt64 nodeNow );

    UInt32 GetBindingCount( void ) const;

    UInt32 GetRealmCount( void ) const;

    UInt64 GetForwardedBytes( void ) const;

    /** Bytes dropped by the cap per realm or because the addressee is not bound */
    UInt64 GetDroppedBytes( void ) const;

    private:

    class CRealm;

    class CBinding
    {
        public:
        CRealm* realm;
        UInt32 peerId;
        CDRNPeerLink* link;
        CDRNPeerLinkPtr linkPtr;

        CBinding( void );
    };

    typedef GUCEF::vector< CBinding* > TBindingVector;

    class CRealm
    {
        public:
        CORE::CString name;
        TBindingVector bindings;        /**< in ascending order of peer id */
        UInt32 nextPeerId;
        Int64 budget;                   /**< bytes it may still forward, refilled per second */
        UInt64 lastRefill;

        CRealm( void );
    };

    typedef GUCEF::map< CORE::CString, CRealm* > TRealmMap;

    CDRNRelayService( const CDRNRelayService& src );
    CDRNRelayService& operator=( const CDRNRelayService& src );

    void OnBind( CDRNPeerLink* link, CDRNWireReader& reader );
    void OnForward( CDRNPeerLink* link, CDRNWireReader& reader );
    /** The bytes a realm that is made now can forward at once, with a limit per realm */
    Int64 TakeNewRealmBudget( UInt64 now );
    void Unbind( CDRNPeerLink* link );

    /** The place of a peer id in the bindings of a realm, or where it would come */
    static UInt32 FindPlace( const CRealm& realm, UInt32 peerId );

    /** The binding of a peer id in a realm, NULL when it is free */
    static CBinding* FindBinding( const CRealm& realm, UInt32 peerId );

    CRealm* FindRealm( const CORE::CString& realmName ) const;

    /** Whether a link may bind here: one that a peer made, or one of a session */
    static bool MayBind( const CDRNPeerLink& link );

    /**
     *  Whether the link of a binding is gone without the relay having seen it close: closed, or silent for longer
     *  than an alive peer can be, it answers the echoes of the relay. A new bind with valid credentials replaces it
     */
    bool IsBindingStale( const CBinding& binding ) const;
    void SendBindReply( CDRNPeerLink* link, UInt32 result, UInt32 peerId, const CORE::CString& realm );
    CBinding* GetBinding( const CDRNPeerLink* link ) const;
    static bool IsMemberRealm( const CORE::CString& realmName );

    CDRNNode* m_node;
    TRealmMap m_realms;
    TBindingVector m_bindingsByLinkId;  /**< of the links that peers made: this node gave those their ids */
    TBindingVector m_bindingsOfOwnLinks;    /**< of the links that this node made */
    UInt32 m_bindingCount;
    Int64 m_newRealmBudget;             /**< bytes new realms can start with, together: one that is made again and again gets no more */
    UInt64 m_newRealmRefill;
    UInt64 m_forwardedBytes;
    UInt64 m_droppedBytes;
    UInt8 m_header[ 8 ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNRELAYSERVICE_H ? */
