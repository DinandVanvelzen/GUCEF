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

#ifndef GUCEF_DRN_CDRNREPLICATOR_H
#define GUCEF_DRN_CDRNREPLICATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CIDRNLEADERSHIPUSER_H
#include "gucefDRN_CIDRNLeadershipUser.h"
#define GUCEF_DRN_CIDRNLEADERSHIPUSER_H
#endif /* GUCEF_DRN_CIDRNLEADERSHIPUSER_H ? */

#ifndef GUCEF_DRN_CIDRNSESSIONCOMPONENT_H
#include "gucefDRN_CIDRNSessionComponent.h"
#define GUCEF_DRN_CIDRNSESSIONCOMPONENT_H
#endif /* GUCEF_DRN_CIDRNSESSIONCOMPONENT_H ? */

#include <utility>

#ifndef GUCEF_DRN_CDRNBYTETOKENS_H
#include "gucefDRN_CDRNByteTokens.h"
#define GUCEF_DRN_CDRNBYTETOKENS_H
#endif /* GUCEF_DRN_CDRNBYTETOKENS_H ? */

#ifndef GUCEF_DRN_CDRNDATAGRID_H
#include "gucefDRN_CDRNDataGrid.h"
#define GUCEF_DRN_CDRNDATAGRID_H
#endif /* GUCEF_DRN_CDRNDATAGRID_H ? */

#ifndef GUCEF_DRN_CDRNDATASTREAM_H
#include "gucefDRN_CDRNDataStream.h"
#define GUCEF_DRN_CDRNDATASTREAM_H
#endif /* GUCEF_DRN_CDRNDATASTREAM_H ? */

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

/** Flags of SUBSCRIBE */
static const UInt32 DRN_SUBSCRIBE_FLAG_RESYNC = 0x01;   /**< the subscriber lost track and wants the whole state again */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CDRNSession;

/**
 *  The data grids and streams of a session: the session component of the REPL and STREAM message classes.
 *
 *  Items are addressed on the wire by (owner peer id, item id), every REPL and STREAM message starts with both.
 *  The table of items is indexed by both, so a message reaches its item without a lookup.
 *
 *  Announcing: the owner announces a new item to the sequencer, which passes the announcement on to every member
 *  and tells joining members about every item there is. Subscribing goes upstream: to the owner when there is a
 *  direct link to it, else to the sequencer, which keeps a replica of the item and serves the subscribers from it
 *  (CLIENT_SERVER always works that way). A replica subscribes upstream while the application or another member
 *  wants it and unsubscribes when nobody does, so subscriptions are cheap to change.
 *
 *  With a leader election the replicator is a user of the leadership, "drn.replicator". The grids that belong to the host
 *  (CDRNDataItem::IsHostItem()) go on at a new host, under the ids they have: every member that can become the host keeps
 *  a replica of them, and gives the new host the keys that changed last. What the new host does not have is lost
 *  (CDRNSession::ItemsLostEvent). The items of the members stay theirs: they tell the new host of them, and it serves
 *  them from there on. A member that lost its link with the host does the same when it is linked again.
 *
 *  Every tick the items that are due send, the most starved first (priority accumulators) within the byte budget
 *  of each link; then the received state is handed to the application.
 *  Owned by its session; calls take the node lock.
 */
class GUCEF_DRN_EXPORT_CPP CDRNReplicator : public CIDRNSessionComponent ,
                                            public CIDRNLeadershipUser
{
    public:

    explicit CDRNReplicator( CDRNSession& session );

    virtual ~CDRNReplicator();

    /** Publishes a grid of the local member; HOST and PROPOSAL_VOTE grids only on the sequencer */
    CDRNDataGrid* CreateGrid( const CDRNDataGridSettings& settings );

    /** Publishes a stream of the local member */
    CDRNDataStream* CreateStream( const CDRNDataStreamSettings& settings );

    /** Withdraws an item of the local member; the object stays valid (flagged removed) until the session goes */
    bool RemoveItem( CDRNDataItem* item );

    /**
     *  Longest name of an item in bytes, and the items a member and the host can have at the same time. More are neither
     *  published nor taken from another member. The items a member removed count for the last limit until nothing refers
     *  to them here: see DestroyItem()
     */
    static const UInt32 MaxItemNameLength = 1024;
    static const UInt32 MaxItemsPerMember = 4096;
    static const UInt32 MaxItemsOfHost = 65536;
    static const UInt32 MaxItemObjectsPerOwner = 65536;

    /**
     *  Withdraws an item of the local member as RemoveItem() does and deletes it at once: the pointer is invalid when
     *  this returns, and the application lets go of what refers to it first (a table publisher, a data grid table, its
     *  observers). For a session that lives as long as its process (a service publishing an item per page a terminal
     *  opens): the items that RemoveItem() keeps until the session goes, and their data, would grow without bound.
     *  Item ids are not reused (32 bit, the table of the items is sparse: an id destroyed costs nothing and the ids do
     *  not run out). False for an item that is not an item of the local member here, except for a replica that its
     *  publisher removed: the replicator lets go of that by itself only when the application never got the pointer
     */
    bool DestroyItem( CDRNDataItem* item );

    /** The item objects the replicator holds, removed ones included: published, announced and retired */
    UInt32 GetItemObjectCount( void ) const;

    /**
     *  The application wants the items of this name, of one owner or (ownerPeerId 0) of every owner, also those
     *  announced later. Their replicas fill after SnapshotCompleteEvent.
     */
    bool Subscribe( const CORE::CString& itemName, UInt32 ownerPeerId = 0 );

    /**
     *  As Subscribe( itemName, ownerPeerId ), with where a stream starts: the options are kept with the subscription
     *  and applied to the first subscription of each matching item, also of one announced later. Subscribing again
     *  with the same name and owner replaces the options.
     */
    bool Subscribe( const CORE::CString& itemName, UInt32 ownerPeerId, const CDRNSubscribeOptions& options );

    bool Unsubscribe( const CORE::CString& itemName, UInt32 ownerPeerId = 0 );

    /** Subscribes the application to one announced item */
    bool Subscribe( CDRNDataItem& item );

    bool Unsubscribe( CDRNDataItem& item );

    /** An item by name, the first one found when ownerPeerId is 0 */
    CDRNDataItem* FindItem( const CORE::CString& itemName, UInt32 ownerPeerId = 0 ) const;
    CDRNDataGrid* FindGrid( const CORE::CString& itemName, UInt32 ownerPeerId = 0 ) const;
    CDRNDataStream* FindStream( const CORE::CString& itemName, UInt32 ownerPeerId = 0 ) const;

    CDRNDataItem* GetItem( UInt32 ownerPeerId, UInt32 itemId ) const;

    /** The items known here: published locally or announced */
    void GetItems( TDRNItemInfoVector& items ) const;

    CDRNSession& GetSession( void ) const;

    // component interface, called by the session

    virtual UInt8 GetMessageClass( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSessionMessage( CDRNSession& session, CDRNPeerLink& link, UInt32 fromPeerId, const CDRNLinkMessage& message ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool MayAcceptPacketKind( const CDRNLinkMessage& message ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSessionTick( CDRNSession& session, UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberJoined( CDRNSession& session, UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberLeft( CDRNSession& session, UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;

    // the leadership of the session (user "drn.replicator")

    virtual CORE::CString GetLeadershipUserName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnLeadershipSuspended( CDRNSession& session ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void WriteContribution( CDRNSession& session, CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnLeadershipTaken( CDRNSession& session, const TDRNContributionVector& contributions ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsReadyToLead( const CDRNSession& session ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void WriteResume( CDRNSession& session, CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnLeadershipResumed( CDRNSession& session, CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSessionClosed( CDRNSession& session ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  A member that is no sequencer lost its direct link with another member, or got another link in its place: what
     *  went over it is taken up again, through the sequencer or the new link. Both members do so.
     */
    void OnDirectLinkLost( UInt32 peerId );

    /** The component of the STREAM message class */
    CIDRNSessionComponent* GetStreamComponent( void );

    /** A new run of the session (Host / Join): the items of the previous run are retired */
    void Reset( void );

    // used by the items, on the node's thread

    CDRNPeerLink* GetLinkToPeer( UInt32 peerId ) const;
    UInt32 GetLocalPeerId( void ) const;
    bool IsSequencer( void ) const;
    UInt32 GetSequencerPeerId( void ) const;

    /** The session has a leader election */
    bool CanHostChange( void ) const;

    /** The host is lost or hands over, and there is no new one yet: nothing that belongs to the host is written */
    bool IsSuspended( void ) const;

    /** This member can reach the host, or is it */
    bool HasHost( void ) const;

    /** Host: members that did not tell yet what they have and want, after a change of host */
    bool AreMembersAwaited( void ) const;

    /** The session time at the start of this tick */
    UInt64 GetTickSessionTime( void ) const;

    /** The largest grid or stream message to a member: what fits one datagram on a datagram channel, 16 KB on a stream channel */
    UInt32 GetMessageBudget( UInt32 peerId ) const;

    /** What is left of the byte budget of this tick for the link with a member */
    UInt32 GetLinkBudget( UInt32 peerId ) const;
    void ConsumeLinkBudget( UInt32 peerId, UInt32 bytes );

    /** The replica lost track: subscribe again for the whole state */
    void Resubscribe( CDRNDataItem& item );

    private:

    class CStreamComponent : public CIDRNSessionComponent
    {
        public:
        CDRNReplicator* m_replicator;
        CStreamComponent( void ) : CIDRNSessionComponent(), m_replicator( GUCEF_NULL ) {}
        virtual UInt8 GetMessageClass( void ) const GUCEF_VIRTUAL_OVERRIDE;
        virtual void OnSessionMessage( CDRNSession& session, CDRNPeerLink& link, UInt32 fromPeerId, const CDRNLinkMessage& message ) GUCEF_VIRTUAL_OVERRIDE;
        virtual bool MayAcceptPacketKind( const CDRNLinkMessage& message ) const GUCEF_VIRTUAL_OVERRIDE;
        virtual void OnSessionTick( CDRNSession& session, UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    };

    class CAppSubscription
    {
        public:
        CORE::CString name;
        UInt32 ownerPeerId;
        CDRNSubscribeOptions options;
    };

    typedef GUCEF::vector< CDRNDataItem* > TItemVector;
    typedef GUCEF::map< UInt32, CDRNDataItem* > TOwnerItemMap;     /**< item id -> item: sparse, ids are never given out twice */

    class COwnerItems
    {
        public:
        TOwnerItemMap items;
        UInt32 liveCount;           /**< of them not removed */
        UInt32 retiredCount;        /**< removed objects of the owner in m_retired, whose id another item took */
        COwnerItems( void ) : items(), liveCount( 0 ), retiredCount( 0 ) {}
    };

    typedef GUCEF::map< UInt32, COwnerItems > TItemTable;
    typedef std::pair< UInt32, UInt32 > TItemKey;                   /**< owner peer id, item id */
    typedef GUCEF::set< TItemKey > TItemKeySet;
    typedef GUCEF::set< UInt32 > TPeerIdSet;
    typedef GUCEF::map< UInt32, CDRNPeerLinkPtr > TPeerLinkMap;

    /** A key that a contribution names */
    class CHeldKey
    {
        public:
        UInt64 sendTime;
        UInt32 itemNumber;
        UInt32 keyIndex;
        const CDRNDataGrid* grid;
        CHeldKey( void );
        bool operator<( const CHeldKey& other ) const;
    };
    typedef GUCEF::vector< CHeldKey > THeldKeyVector;
    typedef GUCEF::vector< CAppSubscription > TAppSubscriptionVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< CDRNByteTokens > TByteTokensVector;

    CDRNReplicator( const CDRNReplicator& src );
    CDRNReplicator& operator=( const CDRNReplicator& src );

    void HandleMessage( UInt32 fromPeerId, const CDRNLinkMessage& message );
    bool IsAcceptedPublicData( UInt32 fromPeerId, const CDRNLinkMessage& message ) const;
    void OnComponentMessage( CDRNPeerLink& link, UInt32 fromPeerId, const CDRNLinkMessage& message );
    void HandleAnnounce( UInt32 fromPeerId, UInt32 ownerPeerId, UInt32 itemId, CDRNWireReader& reader );
    void HandleItemRemoved( UInt32 fromPeerId, UInt32 ownerPeerId, UInt32 itemId );
    void HandleSubscribe( UInt32 fromPeerId, CDRNDataItem* item, CDRNWireReader& reader );
    void HandleUnsubscribe( UInt32 fromPeerId, CDRNDataItem* item );

    void HandleItemList( UInt32 fromPeerId, CDRNWireReader& reader );

    CDRNDataItem* LookUp( UInt32 ownerPeerId, UInt32 itemId ) const;
    CDRNDataItem* LookUpByName( const CORE::CString& itemName, UInt32 ownerPeerId, UInt32 kind ) const;
    bool AddItem( CDRNDataItem* item );
    bool HasRoomForItem( UInt32 ownerPeerId, bool isOfHost ) const;
    void SetAppSubscribed( CDRNDataItem& item );
    bool CanPublish( const CORE::CString& name, const char* kind ) const;
    void SetRemoved( CDRNDataItem& item );
    void Forget( size_t listIndex );
    void DeleteUnusedReplicas( void );
    bool IsWanted( const CDRNDataItem& item ) const;
    void KeepWhenNeeded( CDRNDataItem& item );
    void SendAnnounce( UInt32 toPeerId, const CDRNDataItem& item );
    void AnnounceToOthers( const CDRNDataItem& item, UInt32 exceptPeerId );
    void SendItemRemoved( UInt32 toPeerId, UInt32 ownerPeerId, UInt32 itemId );
    void SendItemReference( UInt32 toPeerId, UInt32 opcode, const CDRNDataItem& item );
    void MarkRemoved( CDRNDataItem& item );
    void UpdateUpstream( CDRNDataItem& item );
    void SendSubscribe( CDRNDataItem& item, UInt32 flags );
    UInt32 ChooseUpstream( const CDRNDataItem& item ) const;
    void RepeatSubscription( CDRNDataItem& item, UInt64 nodeNow );
    bool MatchesAppSubscription( const CDRNDataItem& item ) const;
    const CAppSubscription* FindAppSubscription( const CDRNDataItem& item ) const;
    void ApplySubscribeOptions( CDRNDataItem& item, const CDRNSubscribeOptions& options );
    void EmitItemEvent( const CORE::CEvent& eventid, const CDRNDataItem& item );
    void RemoveSubscriberEverywhere( UInt32 peerId );
    void RenewSubscriptionsAt( UInt32 upstreamPeerId );
    void RenewSubscription( CDRNDataItem& item );

    // with a leader election

    void SendItemList( UInt32 toPeerId );
    void AnnounceAllTo( UInt32 peerId );
    void RemoveLostSubscribers( void );
    void CatchUpWithMembers( UInt64 nodeNow );
    bool ReadContribution( const CDRNContribution& contribution, bool doTake );
    void RetireAll( void );

    CDRNSession* m_session;
    CStreamComponent m_streamComponent;
    TItemTable m_items;                         /**< owner peer id -> item id -> item; an item destroyed leaves no entry */
    TItemVector m_itemList;                     /**< every item, for the ticks */
    TItemVector m_retired;                      /**< items of earlier runs of the session, deleted with the replicator */
    TItemVector m_dueItems;
    TAppSubscriptionVector m_appSubscriptions;
    TUInt32Vector m_linkBudgets;                /**< per peer id, this tick */
    TByteTokensVector m_linkTokens;             /**< per peer id, with a limit per second */
    UInt32 m_nextItemId;
    UInt64 m_tickSessionTime;
    CORE::CDynamicBuffer m_txBuffer;
    bool m_hasUnusedReplicas;                   /**< a replica was removed that the application never got */

    // with a leader election
    bool m_isSuspended;
    UInt32 m_lastHostPeerId;                    /**< the host before the one that is taking over */
    TPeerLinkMap m_toldLinks;                   /**< peer id of the host, or of the members on the host -> the link over which it was told what there is */
    TPeerIdSet m_membersToList;                 /**< host: they were told, and get the complete list once nobody is awaited */
    TPeerIdSet m_membersAwaited;                /**< host: they did not tell yet what they have */
    TPeerLinkMap m_listedLinks;             /**< as the host: over which link a member told what it has, that can be before the first tick as the host */
    UInt64 m_awaitedUntil;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNREPLICATOR_H ? */
