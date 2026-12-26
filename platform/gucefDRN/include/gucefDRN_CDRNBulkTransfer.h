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

#ifndef GUCEF_DRN_CDRNBULKTRANSFER_H
#define GUCEF_DRN_CDRNBULKTRANSFER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <utility>

#ifndef GUCEF_CORE_CTSGNOTIFIER_H
#include "CTSGNotifier.h"
#define GUCEF_CORE_CTSGNOTIFIER_H
#endif /* GUCEF_CORE_CTSGNOTIFIER_H ? */

#ifndef GUCEF_DRN_CDRNAPPLICATIONNOTIFIER_H
#include "gucefDRN_CDRNApplicationNotifier.h"
#define GUCEF_DRN_CDRNAPPLICATIONNOTIFIER_H
#endif /* GUCEF_DRN_CDRNAPPLICATIONNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTASKCONSUMER_H
#include "gucefCORE_CTaskConsumer.h"
#define GUCEF_CORE_CTASKCONSUMER_H
#endif /* GUCEF_CORE_CTASKCONSUMER_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_DRN_CIDRNSESSIONCOMPONENT_H
#include "gucefDRN_CIDRNSessionComponent.h"
#define GUCEF_DRN_CIDRNSESSIONCOMPONENT_H
#endif /* GUCEF_DRN_CIDRNSESSIONCOMPONENT_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_DRN_CDRNBULKPARTIALFILE_H
#include "gucefDRN_CDRNBulkPartialFile.h"
#define GUCEF_DRN_CDRNBULKPARTIALFILE_H
#endif /* GUCEF_DRN_CDRNBULKPARTIALFILE_H ? */

#ifndef GUCEF_DRN_CDRNTRANSFERWINDOW_H
#include "gucefDRN_CDRNTransferWindow.h"
#define GUCEF_DRN_CDRNTRANSFERWINDOW_H
#endif /* GUCEF_DRN_CDRNTRANSFERWINDOW_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_DRN_CDRNPEERLINK_H
#include "gucefDRN_CDRNPeerLink.h"
#define GUCEF_DRN_CDRNPEERLINK_H
#endif /* GUCEF_DRN_CDRNPEERLINK_H ? */

#ifndef GUCEF_DRN_CDRNWIREREADER_H
#include "gucefDRN_CDRNWireReader.h"
#define GUCEF_DRN_CDRNWIREREADER_H
#endif /* GUCEF_DRN_CDRNWIREREADER_H ? */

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

class CDRNSession;
class CDRNBulkTransferManager;

/** What the application learns about a transfer */
class GUCEF_DRN_EXPORT_CPP CDRNBulkTransferInfo
{
    public:

    UInt32 m_peerId;              /**< the other end */
    UInt32 m_transferId;          /**< unique per sending member */
    CORE::CString m_name;
    UInt64 m_size;
    bool m_isIncoming;

    CDRNBulkTransferInfo( void );
};

typedef CORE::CTCloneableObj< CDRNBulkTransferInfo > CDRNBulkTransferEventData;

/*-------------------------------------------------------------------------*/

/** A blob that a transfer and its hash task hold together, without a copy. Nobody changes it while they do */
typedef CORE::CTSharedPtr< CORE::CDynamicBuffer, MT::CMutex > TDRNBulkDataPtr;

/*-------------------------------------------------------------------------*/

/**
 *  One blob or file going to one member: OFFER {id, name, size, SHA-256}, ACCEPT {resume offset},
 *  CHUNK {offset, bytes} in 16 KB chunks on lane 1, DONE {hash ok} from the receiver once it checked the hash,
 *  CANCEL from either end. Hashing runs on a thread of the pool, so a large blob does not hold up the pulse.
 *  A file is received beside its target (CDRNBulkPartialFile) and renamed over it once the hash is right: until then the
 *  target stays as it was, whatever ends the transfer or the process. A later transfer of the same content into the same
 *  target goes on from what arrived. A target that already is the offered content, size and SHA-256, completes the
 *  transfer without data: it is hashed on a thread of the pool and only read, the sender is answered once that is known.
 *  The name of a transfer is what the other member says it is: it is never used for a path here, and an application that
 *  makes a path of it has to check it.
 *  A transfer goes on when the way between the two members changes: another link, or another host that passes it on.
 *  Both ends tell where they are then, and the sender goes on from what the receiver has. Through the host a sender is
 *  never more than WindowThroughHost bytes ahead of the receiver, which tells how far it is (PROGRESS). Several transfers
 *  that go through the host share this. Transfers over the same link take turns, chunk by chunk.
 *  Owned by the session's CDRNBulkTransferManager; events reach the application as the session's do.
 */
class GUCEF_DRN_EXPORT_CPP CDRNBulkTransfer : public CDRNApplicationNotifier
{
    public:

    static const CORE::CEvent ProgressEvent;       /**< CORE::TCloneableUInt64: bytes done, at most once per tick */
    static const CORE::CEvent CompletedEvent;      /**< the receiver checked the hash */
    static const CORE::CEvent FailedEvent;         /**< CORE::TCloneableString: why */

    static void RegisterEvents( void );

    static const UInt32 ChunkSize = 16 * 1024;

    /** Longest name of a transfer and longest reason of a CANCEL, in bytes */
    static const UInt32 MaxTextLength = 1024;

    /** Bytes under way to receivers that are reached through the host: they wait there when a link to one is the slower one */
    static const UInt32 WindowThroughHost = 2 * 1024 * 1024;

    /** The least one transfer has of it, a receiver tells every ProgressInterval bytes how far it is */
    static const UInt32 LeastWindowThroughHost = 512 * 1024;
    static const UInt32 ProgressInterval = 256 * 1024;

    /** The largest transfer that can be received into memory: the largest size of a buffer */
    static const UInt32 MaxSizeInMemory = 0xFFFFFFFF;

    /**
     *  Receiver: separate parts of a transfer there can be at once. Chunks are sent in order over lanes that hold back at
     *  most DRN_RELIABLE_LANE_WINDOW messages, over two links at most, so that a sender leaves fewer gaps.
     */
    static const UInt32 MaxReceivedRanges = 2 * DRN_RELIABLE_LANE_WINDOW;

    enum TTransferState
    {
        TRANSFERSTATE_HASHING           ,   /**< sender: hashing the source before the offer */
        TRANSFERSTATE_OFFERED           ,   /**< offered, the receiver did not answer yet */
        TRANSFERSTATE_TRANSFERRING      ,
        TRANSFERSTATE_VERIFYING         ,   /**< receiver: hashing what arrived; sender: waiting for DONE */
        TRANSFERSTATE_COMPLETED         ,
        TRANSFERSTATE_FAILED
    };

    /**
     *  Receiver: takes the offer into a file, going on with what an earlier transfer of the same content left beside it
     *  @return false when another transfer is being received into the file (the offer stays), or when nothing can be
     *          written there (the transfer failed). For a target of the offered size that is only known once it was
     *          hashed and turned out to be other content: then the transfer fails later
     */
    bool Accept( const CORE::CString& targetFilePath );

    /**
     *  Receiver: takes the offer into memory, see GetReceivedData()
     *  @return false if the transfer is larger than MaxSizeInMemory: it stays offered and can go into a file or be turned down
     */
    bool Accept( void );

    /** Receiver: turns the offer down */
    void Reject( const CORE::CString& reason = CORE::CString::Empty );

    /** Either end: stops the transfer */
    void Cancel( const CORE::CString& reason = CORE::CString::Empty );

    TTransferState GetState( void ) const;
    bool IsFinished( void ) const;
    const CDRNBulkTransferInfo& GetInfo( void ) const;
    UInt64 GetBytesDone( void ) const;
    UInt64 GetResumeOffset( void ) const;
    const CORE::CString& GetFailureReason( void ) const;

    /** Receiver that accepted into memory: the data, once completed */
    const CORE::CDynamicBuffer& GetReceivedData( void ) const;

    const UInt8* GetSha256( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CDRNBulkTransferManager;

    /** Bytes of the transfer that arrived */
    class CReceivedRange
    {
        public:
        UInt64 begin;
        UInt64 end;                         /**< the first byte after them */
    };

    typedef GUCEF::vector< CReceivedRange > TReceivedRangeVector;

    CDRNBulkTransfer( CDRNBulkTransferManager& manager );
    virtual ~CDRNBulkTransfer();
    CDRNBulkTransfer( const CDRNBulkTransfer& src );
    CDRNBulkTransfer& operator=( const CDRNBulkTransfer& src );

    bool StartHashing( void );
    /** Receiver into a file: opens the files beside the target and asks for what is not in them */
    bool StartReceiving( void );
    /** Receiver into a file: whether the target has the size and, when asked, the time it had when the check began */
    bool IsTargetOfSize( CORE::CDateTime& modified ) const;
    void FinishTargetCheck( bool hashed, const UInt8* digest, UInt64 size );
    void Verify( bool hashed, const UInt8* digest, UInt64 size );
    /** Receiver into a file: records what is there and lets go of the files */
    void KeepReceived( void );
    bool TryTakeHash( UInt8* digest, UInt64& size, bool& ok );
    void Tick( UInt64 nodeNow );
    void OnMessage( UInt32 opcode, CDRNWireReader& reader );
    void PrepareSending( UInt32 windowThroughHost );
    bool SendChunk( void );
    void EmitProgress( void );
    void SendOffer( void );
    void SendAccept( UInt64 offset );
    void OnRouteChanged( void );

    /** Receiver: everything before this offset is there */
    UInt64 GetReceivedPrefix( void ) const;
    void SendState( void );
    void OnChunk( CDRNWireReader& reader );
    UInt64 AddReceivedRange( UInt64 begin, UInt64 end );
    void Fail( const CORE::CString& reason, bool tellPeer );
    void Complete( void );
    bool ReadSource( UInt64 offset, UInt32 size, CORE::CDynamicBuffer& dest );
    void Emit( const CORE::CEvent& eventid, CORE::CICloneable* eventData = GUCEF_NULL );

    CDRNBulkTransferManager* m_manager;
    CDRNBulkTransferInfo m_info;
    TTransferState m_state;
    bool m_toFile;                          /**< the source (sender) or the target (receiver) is a file */
    CORE::CString m_filePath;
    CORE::CFileAccess m_file;               /**< sender: the source file */
    CDRNBulkPartialFile m_partial;          /**< receiver into a file */
    bool m_isCheckingTarget;                /**< receiver into a file: the target is being hashed, nothing was asked for yet */
    CORE::CDateTime m_targetModified;       /**< of the target when that began */
    TDRNBulkDataPtr m_data;                 /**< the source or target in memory, never NULL */
    UInt8 m_sha256[ CORE::CSha256::DigestSize ];
    UInt64 m_resumeOffset;
    UInt64 m_nextOffset;                    /**< sender: the next chunk */
    UInt64 m_bytesDone;
    TReceivedRangeVector m_received;        /**< receiver: what arrived since the resume offset, in order, never touching each other */
    bool m_progressDue;
    CORE::CFutureResult m_hashFuture;
    CORE::CString m_failureReason;
    CORE::CDynamicBuffer m_chunk;
    bool m_isHandedOut;                     /**< the application got the pointer: it lets go of the transfer */
    bool m_canGoOn;                         /**< the other end knows PROGRESS and a repeated OFFER and ACCEPT */
    UInt64 m_confirmedOffset;               /**< sender: the receiver has what is before it; receiver: what was told last */
    CDRNPeerLinkPtr m_route;                /**< the link the messages of the transfer go over */
    UInt64 m_sendLimit;                     /**< sender: no chunk begins from this offset on in this tick */
    UInt64 m_allowance;                     /**< sender: of the link in this tick, see CDRNTransferWindow */
    UInt32 m_chunksLeft;                    /**< sender: in this tick */
};

/*-------------------------------------------------------------------------*/

/**
 *  The bulk transfers of a session, the session component of the BULK message class. Transfers between members
 *  that have no direct link go through the sequencer, which passes the messages on.
 */
class GUCEF_DRN_EXPORT_CPP CDRNBulkTransferManager : public CDRNApplicationNotifier ,
                                                     public CIDRNSessionComponent
{
    public:

    /** Offers of one member that are not finished here, further ones are turned down */
    static const UInt32 MaxIncomingPerMember = 256;

    /** Host: transfers of one member that are remembered as stopped */
    static const UInt32 MaxStoppedPerMember = 256;

    /** Host: bytes that are kept for a member before a transfer to it is stopped. Half of the limit of the link when that is less */
    static const UInt32 MaxForwardBacklog = 32 * 1024 * 1024;

    /** Same for packets: small messages take more memory than their bytes */
    static const UInt32 MaxForwardPackets = 32 * 1024;

    static const CORE::CEvent IncomingTransferEvent;   /**< CDRNBulkTransferEventData: Accept() or Reject() the transfer, see GetIncoming() */

    static void RegisterEvents( void );

    explicit CDRNBulkTransferManager( CDRNSession& session );
    virtual ~CDRNBulkTransferManager();

    /** Offers a file to a member */
    CDRNBulkTransfer* OfferFile( UInt32 toPeerId, const CORE::CString& name, const CORE::CString& filePath );

    /** Offers a blob to a member, the data is copied once */
    CDRNBulkTransfer* OfferData( UInt32 toPeerId, const CORE::CString& name, const CORE::CDynamicBuffer& data );

    /**
     *  Offers a blob to a member without copying it: the transfer holds the buffer, which may not change until the
     *  transfer is released. The same buffer can be offered to several members. To hand over a buffer of its own without
     *  a copy an application swaps it into a new one (CDynamicBuffer::Swap())
     */
    CDRNBulkTransfer* OfferData( UInt32 toPeerId, const CORE::CString& name, const TDRNBulkDataPtr& data );

    /**
     *  What says how much may be under way on a link, see CDRNTransferWindow
     *  @param window not owned, outlives its use here; NULL = the own one again
     */
    void SetTransferWindow( const CDRNTransferWindow* window );

    /** An incoming transfer by sender and id, as told by IncomingTransferEvent */
    CDRNBulkTransfer* GetIncoming( UInt32 fromPeerId, UInt32 transferId ) const;

    /** Lets go of a finished transfer, also in the event that tells that it is finished */
    bool Release( CDRNBulkTransfer* transfer );

    CDRNSession& GetSession( void ) const;

    /** A new run of the session: transfers end */
    void Reset( void );

    virtual UInt8 GetMessageClass( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSessionMessage( CDRNSession& session, CDRNPeerLink& link, UInt32 fromPeerId, const CDRNLinkMessage& message ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSessionTick( CDRNSession& session, UInt64 nodeNow ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberLeft( CDRNSession& session, UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnSessionClosed( CDRNSession& session ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CDRNBulkTransfer;

    typedef GUCEF::vector< CDRNBulkTransfer* > TTransferVector;

    /** An incoming transfer that completed and was released */
    class CCompletedTransfer
    {
        public:
        UInt32 peerId;
        UInt32 transferId;
    };
    typedef GUCEF::vector< CCompletedTransfer > TCompletedVector;
    typedef GUCEF::set< std::pair< UInt32, UInt32 > > TStoppedSet;          /**< sender peer id, transfer id */
    typedef GUCEF::map< UInt32, TStoppedSet > TStoppedMap;                  /**< by the member whose messages they are */

    CDRNBulkTransferManager( const CDRNBulkTransferManager& src );
    CDRNBulkTransferManager& operator=( const CDRNBulkTransferManager& src );

    CDRNBulkTransfer* AddOutgoing( UInt32 toPeerId, const CORE::CString& name );
    bool IsReceivingInto( const CORE::CString& filePath ) const;
    /** Tells a sender that everything is there, also one that did not hear where to begin */
    void SendCompleted( UInt32 toPeerId, UInt32 transferId, UInt64 size );
    UInt64 GetFileAllowance( UInt32 toPeerId ) const;
    void SendChunks( void );
    bool IsKept( const CDRNBulkTransfer* transfer ) const;
    /** @param peerId only those with this member, GUCEF_NULL = all */
    void FailAll( const UInt32* peerId, const CORE::CString& reason );
    CDRNBulkTransfer* FindTransfer( UInt32 peerId, UInt32 transferId, bool incoming ) const;
    bool Send( UInt32 toPeerId, UInt8 lane, UInt32 opcode, UInt32 senderPeerId, UInt32 transferId, const void* body, UInt32 bodySize );
    bool HasRoom( UInt32 toPeerId, UInt64 allowance ) const;

    /** The link with a member, or the one with the host that passes messages on. NULL when there is none */
    CDRNPeerLinkPtr GetRouteTo( UInt32 peerId ) const;
    bool IsThroughHost( UInt32 peerId ) const;

    static bool IsForwardFull( const CDRNPeerLink& target );
    void HandleOffer( UInt32 senderPeerId, UInt32 transferId, CDRNWireReader& reader );
    void PassOn( CDRNPeerLink& target, UInt32 fromPeerId, UInt32 toPeerId, UInt32 senderPeerId, UInt32 transferId, const CDRNLinkMessage& message );
    void SendCancel( UInt32 toPeerId, UInt32 fromPeerId, UInt32 senderPeerId, UInt32 transferId, const CORE::CString& reason );
    void Emit( const CORE::CEvent& eventid, CORE::CICloneable* eventData = GUCEF_NULL );

    CDRNSession* m_session;
    TTransferVector m_transfers;
    UInt32 m_nextToSend;                /**< the transfer whose turn it is */
    TTransferVector m_retired;          /**< transfers of an earlier membership: they go with the manager, without the node lock */
    UInt32 m_nextTransferId;
    TCompletedVector m_completed;       /**< the last ones: their sender may not have heard of it */
    TStoppedMap m_stopped;              /**< host: nothing more of these is passed on */
    CORE::CDynamicBuffer m_txBuffer;
    CDRNTransferWindow m_ownWindow;
    const CDRNTransferWindow* m_window;
};

/*-------------------------------------------------------------------------*/

/** What a hash task works on and what came of it */
class GUCEF_DRN_EXPORT_CPP CDRNHashTaskData : public CORE::CICloneable
{
    public:

    bool m_fromFile;
    CORE::CString m_filePath;
    TDRNBulkDataPtr m_data;
    bool m_sync;                  /**< a received file: hand it to storage as well, it takes the place of another one */
    UInt8 m_digest[ CORE::CSha256::DigestSize ];
    UInt64 m_size;
    bool m_succeeded;

    CDRNHashTaskData( void );
    CDRNHashTaskData( const CDRNHashTaskData& src );
    virtual ~CDRNHashTaskData();

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CDRNHashTaskData& operator=( const CDRNHashTaskData& src );
};

/*-------------------------------------------------------------------------*/

/** Hashes a file or a blob with SHA-256 on a thread of the pool */
class GUCEF_DRN_EXPORT_CPP CDRNHashTaskConsumer : public CORE::CTaskConsumer
{
    public:

    static const CORE::CString TaskType;

    CDRNHashTaskConsumer( void );
    virtual ~CDRNHashTaskConsumer() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnTaskCycle( CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnTaskEnded( CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CDRNHashTaskConsumer( const CDRNHashTaskConsumer& src );
    CDRNHashTaskConsumer& operator=( const CDRNHashTaskConsumer& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNBULKTRANSFER_H ? */
