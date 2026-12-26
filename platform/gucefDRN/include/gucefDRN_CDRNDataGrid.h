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

#ifndef GUCEF_DRN_CDRNDATAGRID_H
#define GUCEF_DRN_CDRNDATAGRID_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <utility>

#ifndef GUCEF_DRN_CDRNBYTETOKENS_H
#include "gucefDRN_CDRNByteTokens.h"
#define GUCEF_DRN_CDRNBYTETOKENS_H
#endif /* GUCEF_DRN_CDRNBYTETOKENS_H ? */

#ifndef GUCEF_DRN_CDRNGRIDCHANGELIST_H
#include "gucefDRN_CDRNGridChangeList.h"
#define GUCEF_DRN_CDRNGRIDCHANGELIST_H
#endif /* GUCEF_DRN_CDRNGRIDCHANGELIST_H ? */

#ifndef GUCEF_DRN_CDRNGRIDKEYORDER_H
#include "gucefDRN_CDRNGridKeyOrder.h"
#define GUCEF_DRN_CDRNGRIDKEYORDER_H
#endif /* GUCEF_DRN_CDRNGRIDKEYORDER_H ? */

#ifndef GUCEF_DRN_CDRNDATAITEM_H
#include "gucefDRN_CDRNDataItem.h"
#define GUCEF_DRN_CDRNDATAITEM_H
#endif /* GUCEF_DRN_CDRNDATAITEM_H ? */

#ifndef GUCEF_DRN_CDRNVARIANTCODEC_H
#include "gucefDRN_CDRNVariantCodec.h"
#define GUCEF_DRN_CDRNVARIANTCODEC_H
#endif /* GUCEF_DRN_CDRNVARIANTCODEC_H ? */

#ifndef GUCEF_DRN_CIDRNGRIDSTORE_H
#include "gucefDRN_CIDRNGridStore.h"
#define GUCEF_DRN_CIDRNGRIDSTORE_H
#endif /* GUCEF_DRN_CIDRNGRIDSTORE_H ? */

#ifndef GUCEF_DRN_CDRNLINKRELIABILITY_H
#include "gucefDRN_CDRNLinkReliability.h"
#define GUCEF_DRN_CDRNLINKRELIABILITY_H
#endif /* GUCEF_DRN_CDRNLINKRELIABILITY_H ? */

#ifndef GUCEF_DRN_CIDRNWRITEVALIDATOR_H
#include "gucefDRN_CIDRNWriteValidator.h"
#define GUCEF_DRN_CIDRNWRITEVALIDATOR_H
#endif /* GUCEF_DRN_CIDRNWRITEVALIDATOR_H ? */

#ifndef GUCEF_DRN_CDRNDATAGRIDROW_H
#include "gucefDRN_CDRNDataGridRow.h"
#define GUCEF_DRN_CDRNDATAGRIDROW_H
#endif /* GUCEF_DRN_CDRNDATAGRIDROW_H ? */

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

/** Event data of ProposeResultEvent: how a write proposed by this member went */
class GUCEF_DRN_EXPORT_CPP CDRNProposeResult
{
    public:

    UInt32 m_proposalId;
    bool m_accepted;
    UInt32 m_voteOutcome;         /**< CDRNVotePolicy::TVoteOutcome when the write was put to a vote, else PENDING */
    CORE::CString m_reason;

    CDRNProposeResult( void );
};

typedef CORE::CTCloneableObj< CDRNProposeResult > CDRNProposeResultEventData;

/*-------------------------------------------------------------------------*/

/** Event data of VoteStartedEvent and VoteEndedEvent */
class GUCEF_DRN_EXPORT_CPP CDRNVoteInfo
{
    public:

    UInt32 m_voteId;
    UInt32 m_proposerPeerId;
    CORE::CVariant m_key;
    CORE::CVariant m_value;
    bool m_isRemoval;             /**< the proposal removes the key */
    UInt32 m_timeoutMs;
    UInt32 m_outcome;             /**< CDRNVotePolicy::TVoteOutcome */

    CDRNVoteInfo( void );
};

typedef CORE::CTCloneableObj< CDRNVoteInfo > CDRNVoteEventData;

typedef GUCEF::vector< UInt32 >                     TDRNKeyIndexVector;
typedef GUCEF::vector< CDRNDataGridRow >            TDRNDataGridRowVector;
typedef CORE::CTCloneableObj< TDRNKeyIndexVector >  CDRNGridUpdatedEventData;

/*-------------------------------------------------------------------------*/

/**
 *  A grid of CVariant keys with one CVariant value each, replicated last one wins: the newest value counts and
 *  older ones may be dropped on the way.
 *
 *  Every key is mapped once to a dense index; KEY_DEFINE travels once per subscriber and deltas carry indices.
 *  The values are kept by a store (CIDRNGridStore), chosen once by the plan of the grid and the type of its values
 *  (CDRNDataGridSettings::plan and valueType). It knows which changes each subscriber does not have: a delta holds the
 *  newest values of those, so a lost packet only makes a later delta carry that key again (deltaAgainstAck). A change is
 *  encoded once for all subscribers. When not everything fits, the keys go by weight and by the time they wait. Deltas go
 *  on lane 3 (or lane 0 for reliable grids and reliable keys) and are split to fit a datagram. A receiver applies a
 *  change only when it is newer than the one it has, and hands the changes to the application at the end of the session's
 *  tick, so the application always reads the state of one tick.
 *  Once the grid has its keys no allocation happens for numeric values.
 *
 *  Writes: the publisher writes directly. With HOST or PROPOSAL_VOTE authority a write on a replica becomes a
 *  proposal to the sequencer (ProposeResultEvent tells how it went); with OWNER authority it is refused.
 *
 *  With a leader election a grid of HOST or PROPOSAL_VOTE authority belongs to the host of the session: a new host goes
 *  on with its replica, the object and the item id stay the same on every member (CDRNDataGridSettings::keepOnHostLoss).
 *  While there is no host such a grid refuses writes. Votes end as cancelled then, and a proposal that was not answered
 *  ends with ProposeResultEvent, outcome CANCELLED: it may have been written or not.
 *
 *  A replica takes at most CDRNPolicyLimits::maxGridKeys keys from another member, and a host as many through proposals.
 *  The methods are thread-safe through the lock of the node.
 */
class GUCEF_DRN_EXPORT_CPP CDRNDataGrid : public CDRNDataItem
{
    public:

    static const CORE::CEvent GridKeyChangedEvent;     /**< CORE::TCloneableUInt32: the key index; notify PER_CHANGE */
    static const CORE::CEvent GridUpdatedEvent;        /**< CDRNGridUpdatedEventData: the changed key indices; notify PER_PACKET */
    static const CORE::CEvent ProposeResultEvent;      /**< CDRNProposeResultEventData */
    static const CORE::CEvent VoteStartedEvent;        /**< CDRNVoteEventData: cast a vote with CastVote() */
    static const CORE::CEvent VoteEndedEvent;          /**< CDRNVoteEventData */

    static void RegisterEvents( void );

    static const UInt32 InvalidKeyIndex = 0xFFFFFFFF;

    /** Proposals of one member that can be put to a vote at the same time, further ones are refused */
    static const UInt32 MaxOpenVotesPerMember = 64;

    virtual bool IsHostItem( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The settings; on a replica those that travel in the announcement */
    const CDRNDataGridSettings& GetSettings( void ) const;

    /** How this replica (or origin) tells the application about changes */
    void SetNotifyMode( TDRNNotifyMode mode );

    /**
     *  Writes a value. On a replica of a HOST / PROPOSAL_VOTE grid this proposes the write and returns true when the
     *  proposal went out; on a replica of an OWNER grid it is refused.
     */
    bool SetValue( const CORE::CVariant& key, const CORE::CVariant& value );

    bool GetValue( const CORE::CVariant& key, CORE::CVariant& value ) const;

    bool HasKey( const CORE::CVariant& key ) const;

    bool RemoveKey( const CORE::CVariant& key );

    /** The dense index of a key, InvalidKeyIndex if the grid has no such key */
    UInt32 GetKeyIndex( const CORE::CVariant& key ) const;

    /** The index of a key; on the publisher the key is added when it is new (without a value) */
    UInt32 GetOrAddKeyIndex( const CORE::CVariant& key );

    /** The hot path: no lookup. Publisher only. */
    bool SetValueByIndex( UInt32 index, const CORE::CVariant& value );

    bool GetValueByIndex( UInt32 index, CORE::CVariant& value ) const;

    /** The key of an index, an empty variant for an unknown index */
    CORE::CVariant GetKeyByIndex( UInt32 index ) const;

    UInt32 GetKeyCount( void ) const;

    void GetKeys( GUCEF::vector< CORE::CVariant >& keys ) const;

    /** The key indices are below this */
    UInt32 GetKeyIndexCount( void ) const;

    /**
     *  Copies the rows of indexCount key indices from firstIndex on, in one hold of the lock: all of them are of the
     *  update tick given back. Keys that were never written are left out, removed ones as well unless asked for.
     *  The vector only grows, so that it can be used again without allocations: the first rowCount of it are the rows.
     *
     *  @return whether there are key indices after these
     */
    bool GetRows( UInt32 firstIndex, UInt32 indexCount, bool includeRemoved, TDRNDataGridRowVector& rows, UInt32& rowCount, UInt32& updateTick ) const;

    /** The same for the keys given, from firstKey on, until maxRowCount rows are copied or no key is left. Gives back the first key not looked at */
    UInt32 GetRowsOfKeys( const GUCEF::vector< CORE::CVariant >& keys, UInt32 firstKey, UInt32 maxRowCount, bool includeRemoved, TDRNDataGridRowVector& rows, UInt32& rowCount, UInt32& updateTick ) const;

    UInt32 GetRevision( UInt32 index ) const;

    /** The update tick (see GetUpdateTick) in which the application got the last change of the key */
    UInt32 GetLastChangeTick( UInt32 index ) const;

    /** The session time (microseconds) at which the last change of the key was sent */
    UInt64 GetLastChangeSendTime( UInt32 index ) const;

    /** The member that wrote the last change */
    UInt32 GetLastWriter( UInt32 index ) const;

    /** Counts the ticks in which the application got changes */
    UInt32 GetUpdateTick( void ) const;

    /** The keys whose change the application got after the given update tick (notify POLL) */
    void GetChangedSince( UInt32 updateTick, TDRNKeyIndexVector& indices ) const;

    /** Replica: asks the publisher for the whole state again */
    void RequestResync( void );

    /** Replica: votes on a write proposed to a PROPOSAL_VOTE grid */
    bool CastVote( UInt32 voteId, bool yes );

    /** Publisher: checks proposals before they are applied or put to a vote, NULL = the default (accept), not owned */
    void SetWriteValidator( CIDRNWriteValidator* validator );

    /** Bytes of deltas sent to subscribers */
    UInt64 GetBytesSent( void ) const;

    /** Delta messages sent to subscribers */
    UInt64 GetDeltasSent( void ) const;

    /** Deltas received */
    UInt64 GetDeltasReceived( void ) const;

    /** Times this replica asked for the whole state again */
    UInt32 GetResyncCount( void ) const;

    /**
     *  The number of the last update the publisher sent, 0 = none. It goes up by one with every update that has changes. A
     *  replica knows it when both nodes have DRN_FEATURE_COMMIT_NUMBERS: that of the newest update of which values arrived
     */
    UInt32 GetCommitNumber( void ) const;

    /** The session time (microseconds) of that update */
    UInt64 GetCommitTime( void ) const;

    /** Every key, value, revision and writer; never used on the wire */
    virtual bool Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Publisher only: writes the values of a dump */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    friend class CDRNReplicator;
    friend class CDRNDataGridTestAccess;    /**< of the tests */

    CDRNDataGrid( CDRNReplicator& replicator, const CDRNDataGridSettings& settings );
    virtual ~CDRNDataGrid();

    virtual bool OnSubscriberAdded( UInt32 peerId, UInt32 flags, CDRNWireReader& params ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSubscriberRemoved( UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetSubscriberPeerId( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnItemMessage( UInt32 fromPeerId, UInt8 msgClass, UInt32 opcode, CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnSendTick( UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnEndOfTick( UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void WriteAnnounceSettings( CDRNWireWriter& writer, bool isExtended ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ReadAnnounceSettings( CDRNWireReader& reader, bool isExtended ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void WriteSubscribeParams( CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnResubscribe( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsAnswered( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnRemoved( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsExpectedPublicData( UInt8 lane, UInt8 msgClass, UInt32 opcode, const CDRNWireReader& body ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsDue( UInt64 nodeNow ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual Float32 GetPriority( void ) const GUCEF_VIRTUAL_OVERRIDE;

    // a change of host, for a grid that belongs to the host

    typedef GUCEF::vector< std::pair< UInt64, UInt32 > > TKeyTimeVector;    /**< the session time of a change, the key index */

    /** This member can go on with the grid as the host: it wrote it, or got the whole state once */
    bool HasState( void ) const;

    /** The session time of the last change that is known here, 0 without one */
    UInt64 GetLastChangeTime( void ) const;

    /** The keys that changed at or after a session time, removed ones included */
    void GetKeysChangedSince( UInt64 sessionTime, TKeyTimeVector& keys ) const;

    /** A key as a member has it, for a new host */
    void WriteHeldKey( CDRNWireWriter& writer, UInt32 index ) const;

    /**
     *  Takes a key of WriteHeldKey() into this replica when it is newer than what is here
     *  @param grid         NULL only reads
     *  @param now          the session time: a change from after it is no change
     *  @param isWritten    the member that has it is the host that wrote it
     *  @return false when it cannot be read
     */
    static bool ReadHeldKey( CDRNWireReader& reader, CDRNDataGrid* grid, UInt64 now, bool isWritten );

    /** There is no host: what was proposed or is being voted on here ends */
    void OnHostSuspended( void );

    /** There is a host again. isHost: it is this member, and the grid is written here */
    void OnHostResumed( bool isHost );

    private:

    class CKeySlot
    {
        public:
        CORE::CVariant key;
        CORE::CVariant frontValue;      /**< what the application of a replica reads. The newest value is in the store */
        CDRNQuantisation quantisation;
        UInt64 changeSendTime;
        UInt32 frontRevision;
        UInt32 frontWriter;
        UInt64 frontSendTime;
        UInt32 updateTick;              /**< the update tick in which the application got the change */
        bool used;
        bool isDefined;                 /**< of a replica: the publisher named the key of this index since its snapshot began */
        bool isRefused;                 /**< the publisher uses the index for a key that is not taken here */
        bool frontRemoved;
        bool reliableKey;
        bool frontPending;
        bool isWritten;                 /**< in m_writtenKeys */

        CKeySlot( void );
    };

    class CSubscriber
    {
        public:
        UInt32 peerId;
        UInt32 storeIndex;              /**< in the store, DRN_INVALID_INDEX before the snapshot */
        UInt32 features;                /**< DRN_FEATURE_* of the link when the snapshot went out */
        TDRNGridFormat format;
        bool needsSnapshot;
        UInt32 nextSeq;
        UInt32 lastReliableSeq;
        bool unreliableFirst;           /**< the others got nothing or little of the last pass */
        CDRNByteTokens tokens;
        CDRNGridChangeList defined;     /**< the keys whose KEY_DEFINE was sent */
        UInt32 writtenPosition;         /**< in m_writtenKeys: the keys before it are defined */

        CSubscriber( void );
    };

    class CVote
    {
        public:
        UInt32 voteId;
        UInt32 proposerPeerId;
        UInt32 proposalId;
        CORE::CVariant key;
        CORE::CVariant value;
        bool isRemoval;
        UInt64 deadline;
        GUCEF::vector< UInt32 > voters;
        GUCEF::vector< UInt8 > votes;   /**< 0 = not yet, 1 = yes, 2 = no */

        CVote( void );
    };

    typedef GUCEF::vector< CKeySlot > TKeySlotVector;
    typedef GUCEF::map< CORE::CVariant, UInt32, CDRNGridKeyOrder > TKeyIndexMap;
    typedef GUCEF::vector< CSubscriber* > TSubscriberVector;
    typedef GUCEF::vector< CORE::CDynamicBuffer* > TBufferVector;
    typedef GUCEF::vector< CVote* > TVoteVector;
    typedef GUCEF::set< UInt32 > TNumberSet;

    CDRNDataGrid( const CDRNDataGrid& src );
    CDRNDataGrid& operator=( const CDRNDataGrid& src );

    UInt32 AddKey( const CORE::CVariant& key, UInt32 index, bool reliableKey, const CDRNQuantisation& quantisation );
    void EnsureSlotCount( UInt32 count );

    /** Keys the security policy lets another member add */
    UInt32 GetMaxKeyCount( void ) const;

    /** The key has room here or is known already */
    bool HasRoomForKey( const CORE::CVariant& key ) const;

    /** What arrived does not add up: the whole state again, at once the first time and less often when that does not help */
    void AskForWholeState( void );

    /**
     *  DRN_FEATURE_* that the link with the peer has: none without a link, and none with a peer of an older minor version,
     *  which gets and sends the deltas it knows
     */
    UInt32 GetLinkFeatures( UInt32 peerId ) const;

    /** Makes the store, or moves everything to one for another type of value (DATATABLE_TYPE_UNSUPPORTED = any) */
    void MakeStore( CORE::TDataTableLogicalType valueType );

    /** Without a plan of its own the grid has the default one. @return false then, with the reason */
    bool MakePlan( CORE::CString& refusal );
    CDRNGridKeySettings GetKeySettings( const CKeySlot& slot ) const;
    static CORE::TDataTableLogicalType GetStoreType( CORE::TDataTableLogicalType valueType );

    /** The store does not hold the value: from here on it holds any */
    void TakeAnyValue( void );

    /** Whether a value of another member goes into the store; logs that it does not, not every time */
    bool TakesValueOf( UInt32 peerId, const CORE::CVariant& value, const CDRNQuantisation& quantisation );

    /** The first value that is rounded to the type of the grid is worth a warning */
    void CheckPrecision( UInt32 index, const CORE::CVariant& value );

    /** Whether a message can carry the value; logs the first one that it cannot */
    bool HasMessageRoom( const CORE::CVariant& value );

    /** After a delta: before the sequences get so far apart that they do not compare any more, the old ones are forgotten */
    void AgeSequences( void );

    /** Two keys change places, with everything there is about them */
    void SwapKeys( UInt32 first, UInt32 second );

    /** The key at an index is no longer there */
    void ForgetKey( UInt32 index );

    /** The key has a value for the first time: subscribers need its definition */
    void NoteWritten( UInt32 index );

    /** The change of a key, for the delta or the held key that brought it */
    void TakeChange( UInt32 index, UInt64 sendTime );
    CSubscriber* FindSubscriber( UInt32 peerId ) const;
    void SendSnapshot( CSubscriber& subscriber, UInt64 nodeNow, UInt64 sessionTime );
    /** @return whether nothing stayed behind */
    bool SendDeltas( CSubscriber& subscriber, UInt64 nodeNow, UInt64 sessionTime );
    bool SendChangedKeys( CSubscriber& subscriber, bool reliable, UInt64 nodeNow, UInt64 sessionTime, UInt32& budget );
    void SendAck( void );
    void SendKeyDefines( CSubscriber& subscriber, const TDRNKeyIndexVector& indices );
    CDRNWireWriter& BeginDelta( const CSubscriber& subscriber, UInt32 seq, UInt8 flags, UInt64 sessionTime );
    bool SendDelta( CSubscriber& subscriber, UInt8 lane, UInt32& budget );

    /** An unreliable delta that no datagram holds, by the reliable lane */
    bool SendLargeDelta( CSubscriber& subscriber, UInt32& budget );
    void SendBoundary( UInt32 peerId, UInt32 opcode, UInt32 seq );
    UInt64 GetResendTimeout( UInt32 peerId ) const;
    void OnDelta( CDRNWireReader& reader, bool replay );
    void OnKeyDefine( CDRNWireReader& reader );
    void OnSnapshotBegin( UInt32 seq, CDRNWireReader& reader );
    void OnSnapshotEnd( UInt32 seq );

    /** A replica that had a state before: what the publisher does not have is removed here as well */
    void DropKeysNotInSnapshot( void );

    /** What a delta that names the index does here */
    TDRNGridKeyState GetKeyState( const CKeySlot& slot ) const;
    void OnPropose( UInt32 fromPeerId, CDRNWireReader& reader );
    void OnProposeResult( CDRNWireReader& reader );
    void OnVoteStart( CDRNWireReader& reader );
    void OnVoteCast( UInt32 fromPeerId, CDRNWireReader& reader );
    void OnVoteEnd( CDRNWireReader& reader );
    /** A row as the application sees it; false for a key that was never written, or removed and not asked for. The caller holds the lock and gives a known index */
    bool CopyRow( UInt32 index, bool includeRemoved, CDRNDataGridRow& row ) const;

    bool ApplyWrite( UInt32 index, const CORE::CVariant& value, bool remove, UInt32 writerPeerId );
    bool Propose( const CORE::CVariant& key, const CORE::CVariant& value, bool remove );
    void SendProposeResult( UInt32 proposerPeerId, UInt32 proposalId, bool accepted, UInt32 voteOutcome, const CORE::CString& reason );
    void StartVote( UInt32 proposerPeerId, UInt32 proposalId, const CORE::CVariant& key, const CORE::CVariant& value, bool remove );
    bool EvaluateVote( UInt32 voteSlot, bool timedOut, bool cancel );
    void MarkFrontPending( UInt32 index );

    /** The application of a replica reads the newest value of the key from here on */
    void TakeFrontValue( UInt32 index );
    void ClearBufferedDeltas( void );

    CDRNDataGridSettings m_settings;
    CIDRNWriteValidator* m_validator;
    CDRNDefaultWriteValidator m_defaultValidator;
    CIDRNGridStorePtr m_store;          /**< there as soon as there is a slot or a subscriber; as many keys as slots */
    CDRNGridPlan m_plan;
    TKeySlotVector m_slots;
    TKeyIndexMap m_keyIndex;
    UInt32 m_keyCount;
    TSubscriberVector m_subscribers;

    // publishing
    UInt64 m_nextSendTime;
    bool m_sendPending;                 /**< something stayed behind or a subscriber waits for its snapshot */
    TDRNKeyIndexVector m_defineIndices;
    TDRNKeyIndexVector m_writtenKeys;   /**< keys in the order of their first value, until every subscriber has their definition */
    bool m_hasChanges;                  /**< since the last update */
    UInt32 m_commitNumber;              /**< of the last update */
    UInt64 m_commitTime;
    UInt64 m_bytesSent;
    UInt64 m_deltasSent;
    CORE::CVariant m_txValue;
    bool m_hasLostPrecision;            /**< a value was rounded to the type of the grid, and that was logged */
    bool m_hasRefusedSize;              /**< a value was too large for any message, and that was logged */
    bool m_hasLargeValue;               /**< a value was too large for a datagram, and that was logged */

    // receiving
    CDRNSequenceWindow m_ackWindow;
    bool m_ackDue;
    UInt32 m_deltasSinceAck;
    UInt32 m_startSeq;
    UInt32 m_highestSeqSeen;
    bool m_anySeqSeen;
    UInt32 m_lastReliableSeq;
    bool m_inSnapshot;
    bool m_snapshotJustCompleted;
    bool m_hasSnapshotBegun;            /**< SNAPSHOT_BEGIN arrived since the grid was subscribed to last */
    UInt32 m_snapshotSeq;               /**< deltas have to be newer: that of the snapshot, moved on by AgeSequences() */
    UInt32 m_ageSeq;                    /**< the newest delta when the sequences were aged last */
    TBufferVector m_bufferedDeltas;
    UInt32 m_bufferedCount;
    UInt32 m_bufferedBytes;
    UInt32 m_frontCommitNumber;         /**< what the application of a replica reads */
    UInt64 m_frontCommitTime;
    UInt64 m_deltasReceived;
    UInt32 m_resyncCount;
    bool m_resyncDue;                   /**< the whole state is needed and asked for at m_nextResyncTime */
    UInt64 m_nextResyncTime;            /**< not asked for again before */
    UInt64 m_resyncDelay;
    bool m_refusesKeys;                 /**< a key was not taken, and that was logged */
    bool m_hasState;                    /**< the whole state arrived once */
    TDRNKeyIndexVector m_frontPending;
    UInt32 m_updateTick;
    CDRNGridUpdatedEventData m_updatedEventData;
    CORE::CVariant m_rxScratch;
    TDRNKeyIndexVector m_rxChanged;
    CORE::TDataTableLogicalType m_readType;     /**< of the values in deltas with DeltaFlagRuns, as the publisher named it */
    CORE::CVariant m_rxKey;

    // writes and votes
    UInt64 m_nextRefusalLogTime;
    UInt32 m_refusalCount;              /**< values of members that were refused for their type since the last warning */
    UInt32 m_nextProposalId;
    UInt32 m_nextVoteId;
    TVoteVector m_votes;
    TNumberSet m_openProposals;         /**< with a leader election: of this member, not answered yet */
    TNumberSet m_openVotes;             /**< the same for the votes this member was told of */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNDATAGRID_H ? */
