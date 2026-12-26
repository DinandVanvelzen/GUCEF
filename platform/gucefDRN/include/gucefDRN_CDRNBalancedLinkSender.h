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

#ifndef GUCEF_DRN_CDRNBALANCEDLINKSENDER_H
#define GUCEF_DRN_CDRNBALANCEDLINKSENDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CIDRNLINKSENDER_H
#include "gucefDRN_CIDRNLinkSender.h"
#define GUCEF_DRN_CIDRNLINKSENDER_H
#endif /* GUCEF_DRN_CIDRNLINKSENDER_H ? */

#ifndef GUCEF_DRN_CDRNLOSSRECOVERY_H
#include "gucefDRN_CDRNLossRecovery.h"
#define GUCEF_DRN_CDRNLOSSRECOVERY_H
#endif /* GUCEF_DRN_CDRNLOSSRECOVERY_H ? */

#ifndef GUCEF_DRN_CDRNPACER_H
#include "gucefDRN_CDRNPacer.h"
#define GUCEF_DRN_CDRNPACER_H
#endif /* GUCEF_DRN_CDRNPACER_H ? */

#ifndef GUCEF_DRN_CDRNSENDGROUPS_H
#include "gucefDRN_CDRNSendGroups.h"
#define GUCEF_DRN_CDRNSENDGROUPS_H
#endif /* GUCEF_DRN_CDRNSENDGROUPS_H ? */

#ifndef GUCEF_DRN_CDRNSENDSCHEDULER_H
#include "gucefDRN_CDRNSendScheduler.h"
#define GUCEF_DRN_CDRNSENDSCHEDULER_H
#endif /* GUCEF_DRN_CDRNSENDSCHEDULER_H ? */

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

/**
 *  The sending half of a link of the machinery "balanced". A message has to fit one packet, packets go out as soon as
 *  there is credit, and what is lost goes again in the place of its send class before new messages.
 *  Messages of kind PLAIN leave as MAC. GroupLane is not taken.
 */
class GUCEF_DRN_EXPORT_CPP CDRNBalancedLinkSender : public CIDRNLinkSender
{
    public:

    CDRNBalancedLinkSender( void );

    virtual ~CDRNBalancedLinkSender();

    virtual bool Reset( UInt64 now, UInt64 linkEpoch, const CDRNLinkPlan& plan, CIDRNLinkReceiver& receiver ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void ApplyPlan( const CDRNLinkPlan& plan ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetPathBudget( CDRNPathBudget* budget, UInt32 connection ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetMaxSendRate( UInt64 maxBytesPerSecond ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnTransportQueue( UInt64 now, UInt32 queuedBytes ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool QueueMessage( UInt64 now, const CDRNOutgoingMessage& message ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetMaxPayload( UInt8 lane ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetMaxUnfragmentedPayload( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void Commit( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool HasQueuedOutput( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetQueuedBytes( UInt32 sendClass ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetSendAllowance( UInt64 now, UInt32 sendClass ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Tick( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool BuildPacket( UInt64 now, bool force, const UInt8*& packet, UInt32& packetSize, UInt8& packetKind ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnAcknowledged( UInt64 now, const CDRNAckRanges& ranges ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPathChanged( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetMaxPacketSize( UInt32 maxPacketSize ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetNextTime( UInt64 now ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetNextSequence( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetUnackedCount( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetBytesInFlight( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetSendRate( UInt64 now ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetSmoothedRtt( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void AddStats( CDRNLinkStats& stats ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    class CMessage
    {
        public:
        UInt32 serial;                  /**< tells the messages apart that use this place one after the other */
        bool inUse;
        bool reliable;
        bool wantsAck;
        UInt8 lane;
        UInt8 packetKind;
        UInt8 sendClass;
        UInt32 laneSequence;
        UInt32 packetSequence;          /**< the packet that carried it last */
        CORE::CDynamicBuffer encoded;

        CMessage( void );
    };

    /** A message by its place, valid as long as the serial is the same */
    class CMessageRef
    {
        public:
        UInt32 index;
        UInt32 serial;

        CMessageRef( void );
        CMessageRef( UInt32 messageIndex, UInt32 messageSerial );
    };

    typedef GUCEF::vector< CMessageRef > TMessageRefVector;

    /** First in, first out */
    class CMessageQueue
    {
        public:
        TMessageRefVector refs;
        size_t read;

        CMessageQueue( void );
        bool IsEmpty( void ) const;
        void Push( const CMessageRef& ref );
        void Pop( void );
        void Clear( void );
    };

    class CSentPacket
    {
        public:
        UInt32 sequence;
        bool awaited;
        TMessageRefVector messages;

        CSentPacket( void );
    };

    typedef GUCEF::vector< CMessage* > TMessageVector;
    typedef GUCEF::vector< CSentPacket > TSentVector;

    void Clear( void );
    CMessage* GetMessage( const CMessageRef& ref ) const;
    CMessageQueue* GetNextQueue( UInt32 sendClass );
    void Release( const CMessageRef& ref );
    UInt32 GetBodyBudget( void ) const;
    CDRNPathBudget& GetBudget( void );
    const CDRNPathBudget& GetBudget( void ) const;
    CSentPacket& GetSentPacket( UInt32 sequence );
    bool RepairLost( UInt64 now );
    bool HasSendableOutput( void ) const;

    CDRNLinkPlan m_plan;
    CIDRNLinkReceiver* m_receiver;
    UInt64 m_linkEpoch;
    CDRNLossRecovery m_recovery;
    CDRNPacer m_pacer;
    CDRNSendScheduler m_scheduler;
    CDRNSendGroups m_groups[ 2 ];           /**< of lanes 0 and 1 */
    CDRNPathBudget m_ownBudget;
    UInt32 m_ownConnection;
    CDRNPathBudget* m_budget;               /**< not owned, NULL = m_ownBudget */
    UInt32 m_connection;
    UInt64 m_maxSendRate;

    TMessageVector m_messages;
    GUCEF::vector< UInt32 > m_freeMessages;
    UInt32 m_nextSerial;
    CMessageQueue m_fresh[ DRN_SENDCLASS_COUNT ];
    CMessageQueue m_repairs[ DRN_SENDCLASS_COUNT ];
    UInt64 m_queuedBytes[ DRN_SENDCLASS_COUNT ];
    UInt32 m_unackedCount;
    TSentVector m_sent;                     /**< by sequence, the size is a power of 2 */
    TMessageRefVector m_carried;
    UInt32 m_nextSequence;
    CORE::CDynamicBuffer m_packet;
    CORE::CDynamicBuffer m_header;
    CORE::CDynamicBuffer m_payload;
    CDRNLinkStats m_stats;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNBALANCEDLINKSENDER_H ? */
