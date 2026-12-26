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

#ifndef GUCEF_DRN_CDRNDATAITEM_H
#define GUCEF_DRN_CDRNDATAITEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSGNOTIFIER_H
#include "CTSGNotifier.h"
#define GUCEF_CORE_CTSGNOTIFIER_H
#endif /* GUCEF_CORE_CTSGNOTIFIER_H ? */

#ifndef GUCEF_DRN_CDRNAPPLICATIONNOTIFIER_H
#include "gucefDRN_CDRNApplicationNotifier.h"
#define GUCEF_DRN_CDRNAPPLICATIONNOTIFIER_H
#endif /* GUCEF_DRN_CDRNAPPLICATIONNOTIFIER_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_DRN_CDRNPEERLINK_H
#include "gucefDRN_CDRNPeerLink.h"
#define GUCEF_DRN_CDRNPEERLINK_H
#endif /* GUCEF_DRN_CDRNPEERLINK_H ? */

#ifndef GUCEF_DRN_CDRNDATAGRIDSETTINGS_H
#include "gucefDRN_CDRNDataGridSettings.h"
#define GUCEF_DRN_CDRNDATAGRIDSETTINGS_H
#endif /* GUCEF_DRN_CDRNDATAGRIDSETTINGS_H ? */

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

class CDRNReplicator;
class CDRNSession;

/**
 *  An item that a session replicates: a data grid or a data stream.
 *
 *  An item is published by the member that created it (its owner, the origin) and replicated to the members that
 *  subscribe to it. In CLIENT_SERVER the server keeps a replica of every item a client publishes and passes it on
 *  to the other subscribers. Items are addressed on the wire by (owner peer id, item id).
 *  Items are created and owned by their session; events reach the application as the session's events do.
 *  An item can be dumped to a CDataNode (Serialize) for debugging; it is bound to its session and cannot be cloned.
 */
class GUCEF_DRN_EXPORT_CPP CDRNDataItem : public CDRNApplicationNotifier       ,
                                          public CORE::CIDataNodeSerializable
{
    public:

    enum TItemKind
    {
        ITEMKIND_GRID   = 1,
        ITEMKIND_STREAM = 2
    };

    static const CORE::CEvent SnapshotCompleteEvent;   /**< a replica got the whole state of its item */
    static const CORE::CEvent ItemRemovedEvent;        /**< the publisher removed the item or left */

    static void RegisterEvents( void );

    const CORE::CString& GetName( void ) const;
    TItemKind GetKind( void ) const;
    UInt32 GetOwnerPeerId( void ) const;
    UInt32 GetItemId( void ) const;

    /**
     *  True where the item is written: for an item of the local member, and on the host for the items the host of the
     *  session keeps (IsHostItem()). False for a replica
     */
    bool IsOrigin( void ) const;

    /** The item belongs to the host of the session, whoever that is: a grid of HOST or PROPOSAL_VOTE authority */
    virtual bool IsHostItem( void ) const;

    /** The member that decides on the item: the host of the session for its items, else the owner */
    UInt32 GetAuthorityPeerId( void ) const;

    /** A replica whose snapshot arrived */
    bool IsSnapshotComplete( void ) const;

    /** The publisher removed the item or left */
    bool IsRemoved( void ) const;

    /** CONFIDENTIAL, or PUBLIC when declared so and the security policy allows public items; fixed for the item's life */
    TDRNProtectionClass GetProtectionClass( void ) const;

    /** The data that flows from the publisher (or a serving replica) to a subscriber: what a PUBLIC item sends public */
    static bool IsPublicDataMessage( UInt8 msgClass, UInt32 opcode );

    /** Members the item is sent to from here */
    UInt32 GetSubscriberCount( void ) const;

    CDRNSession& GetSession( void ) const;

    /** Items are bound to their session: returns NULL */
    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    friend class CDRNReplicator;

    CDRNDataItem( CDRNReplicator& replicator, TItemKind kind );
    virtual ~CDRNDataItem();

    // the replicator drives the item, on the node's thread

    /**
     *  A member subscribes (or asks for a resync), params has what followed the item reference in SUBSCRIBE.
     *  False, with nothing changed, when that is cut off
     */
    virtual bool OnSubscriberAdded( UInt32 peerId, UInt32 flags, CDRNWireReader& params ) = 0;
    virtual void OnSubscriberRemoved( UInt32 peerId ) = 0;

    /** With a leader election: the link with a subscriber is gone and the member stays one. It subscribes again, here or at a new host */
    virtual void OnSubscriberLost( UInt32 peerId );

    /** The subscribers, the index is below GetSubscriberCount() */
    virtual UInt32 GetSubscriberPeerId( UInt32 index ) const = 0;
    virtual void OnItemMessage( UInt32 fromPeerId, UInt8 msgClass, UInt32 opcode, CDRNWireReader& reader ) = 0;

    /** Sends what is due; returns false when the budget ran out and something stayed behind */
    virtual bool OnSendTick( UInt64 nodeNow ) = 0;

    /** End of the tick: hand received data to the application, acknowledge and grant credit upstream */
    virtual void OnEndOfTick( UInt64 nodeNow ) = 0;

    /** The settings that travel in ITEM_ANNOUNCE. isExtended: in a session with a leader election, with what a new host needs */
    virtual void WriteAnnounceSettings( CDRNWireWriter& writer, bool isExtended ) const = 0;

    /** False when they are cut off or cannot be: there is no such item then */
    virtual bool ReadAnnounceSettings( CDRNWireReader& reader, bool isExtended ) = 0;

    /** What follows the item reference in this replica's SUBSCRIBE */
    virtual void WriteSubscribeParams( CDRNWireWriter& writer );

    /** The upstream changed or must be asked again: the replica starts over */
    virtual void OnResubscribe( void );

    /** The upstream sent something for the last SUBSCRIBE */
    virtual bool IsAnswered( void ) const;

    /**
     *  Whether this item sends a public data message (IsPublicDataMessage) of this class and opcode on this lane, with
     *  what the body says about itself (a delta's flags): the receiving replica refuses a message of a MAC or PLAIN
     *  packet that the item does not send that way. The body reader starts after the item reference.
     */
    virtual bool IsExpectedPublicData( UInt8 lane, UInt8 msgClass, UInt32 opcode, const CDRNWireReader& body ) const;

    /** The item went away at the publisher */
    virtual void OnRemoved( void );

    virtual bool IsDue( UInt64 nodeNow ) const = 0;
    virtual Float32 GetPriority( void ) const = 0;

    /** Tells the application. Without effect while it does not have the item: nobody can observe it */
    void Emit( const CORE::CEvent& eventid, CORE::CICloneable* eventData = GUCEF_NULL );

    /** The priority as it can be used, between 0 and a largest value. False for one that is no number */
    static bool TakePriority( Float32 announced, Float32& priority );

    /**
     *  Sets the protection class and resolves the packet kind of each lane from the node's security policy. A PUBLIC
     *  class under a policy without allowPublicItems becomes CONFIDENTIAL with a warning (fail safe)
     */
    void SetProtectionClass( TDRNProtectionClass protectionClass );


    /** Starts a message to a member: the item reference is written, the rest follows */
    CDRNWireWriter& BeginMessage( void );
    bool SendMessage( UInt32 peerId, UInt8 lane, UInt8 msgClass, UInt32 opcode );

    CDRNReplicator& GetReplicator( void ) const;

    protected:

    CDRNReplicator* m_replicator;
    TItemKind m_kind;
    CORE::CString m_name;
    UInt32 m_ownerPeerId;
    UInt32 m_itemId;
    bool m_isOrigin;
    bool m_isKept;              /**< an item of the host that this member keeps a replica of, to have it when it becomes the host */
    bool m_isHandedOut;         /**< the application got the pointer: the object stays until it lets go of it or the session goes */
    bool m_appSubscribed;       /**< the application asked for this replica */
    bool m_subscribeSent;
    UInt32 m_upstreamPeerId;
    UInt64 m_subscribeRetryTime;    /**< with a leader election: an unanswered SUBSCRIBE is repeated then */
    UInt64 m_subscribeRetryDelay;
    bool m_snapshotComplete;
    bool m_removed;
    Float32 m_priorityAccumulator;
    UInt32 m_subscriberCount;
    TDRNProtectionClass m_protectionClass;
    UInt8 m_laneKinds[ DRN_LANE_COUNT ];    /**< TDRNPacketKind of the public data per lane */
    CORE::CDynamicBuffer m_txBuffer;
    CDRNWireWriter m_txWriter;

    private:

    CDRNDataItem( const CDRNDataItem& src );
    CDRNDataItem& operator=( const CDRNDataItem& src );
};

/*-------------------------------------------------------------------------*/

/** Event data of the item events of a session */
class GUCEF_DRN_EXPORT_CPP CDRNItemInfo
{
    public:

    UInt32 m_ownerPeerId;
    UInt32 m_itemId;
    CORE::CString m_name;
    CDRNDataItem::TItemKind m_kind;

    CDRNItemInfo( void );
};

typedef CORE::CTCloneableObj< CDRNItemInfo >  CDRNItemInfoEventData;
typedef GUCEF::vector< CDRNItemInfo >          TDRNItemInfoVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNDATAITEM_H ? */
