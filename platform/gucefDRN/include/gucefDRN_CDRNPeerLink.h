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

#ifndef GUCEF_DRN_CDRNPEERLINK_H
#define GUCEF_DRN_CDRNPEERLINK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_DRN_CIDRNCHANNEL_H
#include "gucefDRN_CIDRNChannel.h"
#define GUCEF_DRN_CIDRNCHANNEL_H
#endif /* GUCEF_DRN_CIDRNCHANNEL_H ? */

#ifndef GUCEF_DRN_CDRNLINKRELIABILITY_H
#include "gucefDRN_CDRNLinkReliability.h"
#define GUCEF_DRN_CDRNLINKRELIABILITY_H
#endif /* GUCEF_DRN_CDRNLINKRELIABILITY_H ? */

#ifndef GUCEF_DRN_CDRNLINKPLAN_H
#include "gucefDRN_CDRNLinkPlan.h"
#define GUCEF_DRN_CDRNLINKPLAN_H
#endif /* GUCEF_DRN_CDRNLINKPLAN_H ? */

#ifndef GUCEF_DRN_CIDRNLINKSENDER_H
#include "gucefDRN_CIDRNLinkSender.h"
#define GUCEF_DRN_CIDRNLINKSENDER_H
#endif /* GUCEF_DRN_CIDRNLINKSENDER_H ? */

#ifndef GUCEF_DRN_CIDRNLINKRECEIVER_H
#include "gucefDRN_CIDRNLinkReceiver.h"
#define GUCEF_DRN_CIDRNLINKRECEIVER_H
#endif /* GUCEF_DRN_CIDRNLINKRECEIVER_H ? */

#ifndef GUCEF_DRN_CDRNLATENCYMETER_H
#include "gucefDRN_CDRNLatencyMeter.h"
#define GUCEF_DRN_CDRNLATENCYMETER_H
#endif /* GUCEF_DRN_CDRNLATENCYMETER_H ? */

#ifndef GUCEF_DRN_CIDRNAUTHENTICATOR_H
#include "gucefDRN_CIDRNAuthenticator.h"
#define GUCEF_DRN_CIDRNAUTHENTICATOR_H
#endif /* GUCEF_DRN_CIDRNAUTHENTICATOR_H ? */

#ifndef GUCEF_DRN_CDRNLINKMONITOR_H
#include "gucefDRN_CDRNLinkMonitor.h"
#define GUCEF_DRN_CDRNLINKMONITOR_H
#endif /* GUCEF_DRN_CDRNLINKMONITOR_H ? */

#ifndef GUCEF_DRN_CDRNPACKETPROTECTION_H
#include "gucefDRN_CDRNPacketProtection.h"
#define GUCEF_DRN_CDRNPACKETPROTECTION_H
#endif /* GUCEF_DRN_CDRNPACKETPROTECTION_H ? */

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

class CIDRNBanList;
class CDRNSession;
class CDRNPeerLinkTestAccess;

/*-------------------------------------------------------------------------*/

/**
 *  The settings a link works with, filled by the node from its CDRNNodeSettings
 */
class GUCEF_DRN_EXPORT_CPP CDRNLinkSettings
{
    public:

    CORE::CString m_nodeId;
    CORE::CString m_serviceName;
    UInt32 m_handshakeTimeoutMs;          /**< per handshake step */
    UInt32 m_linkTimeoutMs;               /**< nothing received for this long closes the link */
    UInt32 m_echoIntervalMs;              /**< an ECHO goes out when nothing else was sent for this long */
    UInt32 m_latencyUpdateIntervalMs;     /**< interval of LatencyUpdateEvent */
    UInt32 m_ackDelayMs;                  /**< datagram channels: longest wait before an ack-only packet */
    UInt32 m_ackEveryPackets;             /**< datagram channels: packets after which one goes out at once, 0 = only after ackDelayMs, or 32 packets to a peer that takes no ranges */
    UInt32 m_minRetransmitTimeoutMs;      /**< datagram channels: shortest time without an acknowledgement before a reliable message goes again */
    UInt32 m_maxSendBacklogBytes;         /**< a link with more than this waiting to go out or to be acknowledged closes, 0 = no limit, as is without a limit for the size of a message; two messages of the largest size always fit */
    UInt32 m_closeGraceMs;                /**< time for the last packets (CLOSE, REFUSE) to leave before the channel closes */
    UInt32 m_firstSequence;               /**< sequence of the first packet, never 0 */
    UInt32 m_linkId;                      /**< id the accepting node gives the link, sent in WELCOME */
    CDRNPolicyLimits m_limits;            /**< of the node's security policy */
    CDRNAnomalyThresholds m_anomalies;    /**< of the node's security policy */
    CIDRNBanList* m_banList;              /**< consulted when a peer authenticated, not owned, may be NULL */
    UInt8 m_policyHash[ DRN_HANDSHAKE_HASH_SIZE ];    /**< of the node's security policy, compared in the handshake */
    bool m_requireEncryption;             /**< of the node's security policy */
    bool m_requireTokenPolicyHash;        /**< of the node's security policy */
    CORE::CString::StringVector m_ciphers;    /**< the effective ciphers of the node's security policy (GetEffectiveCiphers()), most wanted first */
    bool m_haveStaticKey;                 /**< the node has a static x25519 key: it can accept encrypted links */
    UInt8 m_staticPrivateKey[ DRN_HANDSHAKE_KEY_SIZE ];
    UInt8 m_staticPublicKey[ DRN_HANDSHAKE_KEY_SIZE ];
    UInt64 m_rekeyPackets;                /**< packet protection rekeys after this many packets, 0 = 2^31 */
    UInt64 m_rekeyBytes;                  /**< ... or bytes, 0 = 64 GB */
    bool m_allowPublicItems;              /**< of the node's security policy: MAC (and PLAIN) packets may be sent and are taken */
    TDRNPublicItemProtection m_publicItemProtection;  /**< of the node's security policy */
    UInt8 m_protocolMinor;                /**< the minor of protocol 2 announced in HELLO and CHALLENGE (CDRNNodeSettings::protocolMinor) */

    /**
     *  Names the machinery that makes the sender and the receiver of the link. Of its values the times of the
     *  acknowledgements and the repeats go before ackDelayMs, ackEveryPackets and minRetransmitTimeoutMs where the
     *  application set them (DRN_PLANORIGIN_BASE_SETTING and up); what a machinery or a preset proposes does not.
     *  linkTimeoutMs and echoIntervalMs count, not the members of the plan
     */
    CDRNLinkPlan m_plan;

    CDRNLinkSettings( void );
};

/*-------------------------------------------------------------------------*/

/** Event data of LinkClosedEvent and LinkRefusedEvent */
class GUCEF_DRN_EXPORT_CPP CDRNLinkClosedInfo
{
    public:

    TDRNLinkReason m_reason;
    CORE::CString m_text;
    bool m_wasOperational;

    CDRNLinkClosedInfo( void );
};

typedef CORE::CTCloneableObj< CDRNLinkClosedInfo > CDRNLinkClosedEventData;

/*-------------------------------------------------------------------------*/

/** Event data of MessageReceivedEvent: the payload is linked to the packet during the notification */
class GUCEF_DRN_EXPORT_CPP CDRNLinkMessage
{
    public:

    UInt8 m_lane;
    UInt8 m_msgClass;
    UInt32 m_opcode;
    UInt8 m_packetKind;                   /**< TDRNPacketKind of the packet it came in (the weakest of its fragments) */
    CORE::CDynamicBuffer m_payload;

    CDRNLinkMessage( void );
};

typedef CORE::CTCloneableObj< CDRNLinkMessage > CDRNLinkMessageEventData;

/*-------------------------------------------------------------------------*/

/**
 *  One authenticated link over one channel.
 *
 *  Handshake (every step with a timeout): HELLO, CHALLENGE, AUTH, WELCOME or REFUSE. After WELCOME the link is
 *  operational (LinkOperationalEvent) and carries messages on the four lanes. Queueing, packets, acknowledgements and,
 *  on channels whose transport is not reliable, the reliability of the reliable lanes are the work of the two halves the
 *  link gets from the machinery of its plan (CIDRNLinkSender, CIDRNLinkReceiver); the link has the handshake, the
 *  protection of the packets, its own messages and the channel. Latency is measured from the packet headers
 *  (CDRNLatencyMeter) unless the channel supplies a meter.
 *
 *  The link is driven by Tick() (the node calls it every pulse): timeouts, resends, echoes, latency events and
 *  flushing the messages queued with Send(). Events are sent from the thread that runs the node.
 *  A link is not deleted from within its own notifications.
 *
 *  The subscriptions of a link belong to that thread as well: other threads hold the node lock (CDRNNode::GetLock()) while
 *  they subscribe to a link of a node that runs a thread of its own.
 */
class GUCEF_DRN_EXPORT_CPP CDRNPeerLink : public CORE::CObservingNotifier                           ,
                                          public CORE::CTSharedObjCreator< CDRNPeerLink, MT::CMutex > ,
                                          private CIDRNLinkMessageSink
{
    public:

    static const CORE::CEvent LinkOperationalEvent;
    static const CORE::CEvent LinkClosedEvent;             /**< CDRNLinkClosedEventData */
    static const CORE::CEvent LinkRefusedEvent;            /**< CDRNLinkClosedEventData */
    static const CORE::CEvent MessageReceivedEvent;        /**< CDRNLinkMessageEventData */
    static const CORE::CEvent LatencyUpdateEvent;          /**< CDRNLatencyInfoEventData */
    static const CORE::CEvent PeerLimitExceededEvent;      /**< CDRNLinkAnomalyEventData: the peer went over a receive limit, what was over it was dropped or held back */
    static const CORE::CEvent ClockAnomalyEvent;           /**< CDRNLinkAnomalyEventData: the peer's clock runs faster or slower than ours */
    static const CORE::CEvent TrafficAnomalyEvent;         /**< CDRNLinkAnomalyEventData: silence then a burst, or a flood */
    static const CORE::CEvent ProtectionAnomalyEvent;      /**< CDRNLinkAnomalyEventData (DRN_ANOMALY_PROTECTION_DOWNGRADE): something arrived with weaker protection than allowed and was refused; at most once per second */

    static void RegisterEvents( void );

    enum TLinkState
    {
        LINKSTATE_IDLE              ,
        LINKSTATE_CONNECTING        ,   /**< connecting side: the channel is connecting */
        LINKSTATE_HELLO_SENT        ,   /**< connecting side: waiting for CHALLENGE */
        LINKSTATE_AUTH_SENT         ,   /**< connecting side: waiting for WELCOME or REFUSE */
        LINKSTATE_AWAITING_HELLO    ,   /**< accepting side */
        LINKSTATE_CHALLENGE_SENT    ,   /**< accepting side: waiting for AUTH */
        LINKSTATE_OPERATIONAL       ,
        LINKSTATE_CLOSING           ,   /**< the last packets are leaving */
        LINKSTATE_CLOSED
    };

    typedef CORE::CTSharedPtr< CDRNPeerLink, MT::CMutex > CDRNPeerLinkPtr;

    CDRNPeerLink( void );

    virtual ~CDRNPeerLink();

    /**
     *  Connecting side: connects the channel (if it is not connected yet) and starts the handshake.
     *  A link starts once. When its start fails it closes, with a reason and LinkClosedEvent before the call returns:
     *  the caller has to hold the link during the call.
     *  @return false when the start failed, or when the link started before, which changes nothing
     */
    bool StartConnect( const CIDRNChannelPtr& channel              ,
                       const CDRNEndpoint& remote                  ,
                       const CDRNLinkSettings& settings            ,
                       const CIDRNAuthenticatorPtr& authenticator  );

    /** Accepting side: waits for the HELLO of the peer on an accepted channel. A start that fails: as with StartConnect() */
    bool StartAccept( const CIDRNChannelPtr& channel              ,
                      const CDRNLinkSettings& settings            ,
                      const CIDRNAuthenticatorPtr& authenticator  );

    /**
     *  Queues a message, it goes out with the next flush.
     *  @param packetKind TDRNPacketKind for a message of a PUBLIC item or method: MAC or PLAIN where the policy allows
     *         it (allowPublicItems, publicItemProtection, PLAIN on lane 3 only), else AEAD. LINK, SESSION and APP
     *         messages always go AEAD; on a link without packet protection everything is plain as ever.
     */
    bool Send( UInt8 lane, UInt8 msgClass, UInt32 opcode, const void* payload, UInt32 payloadSize, UInt8 packetKind = DRN_PACKETKIND_AEAD );

    bool Send( UInt8 lane, UInt8 msgClass, UInt32 opcode, const CORE::CDynamicBuffer& payload, UInt8 packetKind = DRN_PACKETKIND_AEAD );

    /** Queues a message whose payload is part1 followed by part2, without joining them first */
    bool SendGather( UInt8 lane, UInt8 msgClass, UInt32 opcode, const void* part1, UInt32 size1, const void* part2, UInt32 size2, UInt8 packetKind = DRN_PACKETKIND_AEAD );

    /** The packet kind a message of this lane and class with the asked kind goes in on this link (see Send) */
    UInt8 ResolvePacketKind( UInt8 lane, UInt8 msgClass, UInt8 packetKind ) const;

    /**
     *  A message arrived in a packet of a weaker kind than its receiver allows: counted, reported with
     *  ProtectionAnomalyEvent (at most once per second), and on a stream channel the link closes. Used by the link
     *  itself and by the session components that judge per item or method.
     */
    void RefuseDowngrade( UInt8 msgClass, UInt32 opcode, UInt8 packetKind, const CORE::CString& why );

    /** Sends what is queued now */
    void Flush( void );

    /**
     *  Sends CLOSE and closes once it had time to leave, LinkClosedEvent follows. The messages that wait go before it, except for
     *  those of the send class of files (DRN_SENDCLASS_BACKGROUND): of these the peer gets what left before. Who needs all of a
     *  file there lets the peer confirm it, or calls this when GetKeptSendBytes() is 0
     */
    void Close( TDRNLinkReason reason = DRN_LINKREASON_CLOSED_BY_APP, const CORE::CString& text = CORE::CString::Empty );

    /** Timeouts, resends, echoes, latency events and the flush, nodeNow being CDRNClock time */
    void Tick( UInt64 nodeNow );

    TLinkState GetState( void ) const;
    bool IsOperational( void ) const;

    /** The DRN_FEATURE_* that both sides announced: none before the peer has authenticated */
    UInt32 GetFeatures( void ) const;

    bool IsClosed( void ) const;
    bool IsInitiator( void ) const;
    TDRNLinkReason GetCloseReason( void ) const;

    void GetLatencyInfo( CDRNLatencyInfo& info ) const;

    /**
     *  The round trip time as the ranking of leaders uses it: measured with PROBE, whose answer subtracts nothing. False
     *  while there is none. When the way of the packets changes (CIDRNChannel::GetRouteNumber()) the measurement starts
     *  again, and the figures of the old way are given until there are ProbeSamplesOfNewRoute new samples
     */
    bool GetProbeRtt( UInt32& rttUs, UInt32& varianceUs ) const;

    /** Lost of the last 256 packets the other end sent, in thousandths. A new way of the packets starts it again, at 0 */
    UInt32 GetLossPermille( void ) const;

    /** Samples of a new way of the packets before GetProbeRtt() gives its figures */
    static const UInt32 ProbeSamplesOfNewRoute = 4;

    /**
     *  How often a PROBE goes out on the operational link, 0 = never: the default. Only a peer of
     *  DRN_PROTOCOL_MINOR_LEADER_ELECTION is probed; it answers without having this set itself
     */
    void SetProbeInterval( UInt32 probeIntervalMs );

    /** An ECHO goes out when nothing else was sent for this long, in place of CDRNLinkSettings::echoIntervalMs */
    void SetEchoInterval( UInt32 echoIntervalMs );

    UInt32 GetEchoInterval( void ) const;

    /** Microseconds of the local link clock */
    UInt64 GetLinkTime( void ) const;

    /** When a packet of the peer arrived last, in microseconds of CDRNClock */
    UInt64 GetLastReceiveTime( void ) const;

    /**
     *  When the newest packet that the peer says it has was sent, in microseconds of CDRNClock: until then the way to the
     *  peer worked. The start of the link when it did not say that yet
     */
    UInt64 GetLastSentThatArrived( void ) const;

    /** The node clock time at which the local link clock started */
    UInt64 GetLocalLinkEpoch( void ) const;

    /** The peer's node clock time at which its link clock started, as it told us */
    UInt64 GetRemoteLinkEpoch( void ) const;

    /** Estimates the peer's node clock for a local node clock time, using the clock offset of the link */
    UInt64 GetEstimatedRemoteTime( UInt64 localNodeTime ) const;

    CDRNLinkStats GetStats( void ) const;

    /** The sequence the next packet will carry */
    UInt32 GetNextSequence( void ) const;

    /** Shares its path with other connections to the same member, see CIDRNLinkSender::SetPathBudget(). Only once the link started */
    void SetPathBudget( CDRNPathBudget* budget, UInt32 connection );

    /** What the node gives the link of its line, once per pass; DRN_UNLIMITED = no limit, 0 = its messages wait. See CIDRNLinkSender::SetMaxSendRate() */
    void SetMaxSendRate( UInt64 maxBytesPerSecond );

    /** Bytes per second the path allows at present, DRN_UNLIMITED = no limit or not known */
    UInt64 GetSendRate( void ) const;

    /** The payload that a message sent now may have to leave in this pass, 0 = better wait: for values that are written as late as possible */
    UInt32 GetSendAllowance( UInt8 lane, UInt8 msgClass );

    /** What was sent so far belongs together and leaves now, within the rate of the path */
    void Commit( void );

    /** The packets that the reliable messages sent and not acknowledged yet take (datagram channels) */
    UInt32 GetUnackedCount( void ) const;

    /**
     *  Bytes waiting to be sent for the first time: the queue of the link and what the channel holds (CIDRNChannel::GetQueuedSendBytes()).
     *  A sender of bulk data keeps this bounded, so that other messages do not wait behind it for long
     */
    UInt32 GetSendBacklogBytes( void ) const;

    /**
     *  All that is kept for the peer: what the channel holds and the reliable messages it did not acknowledge. Above
     *  CDRNLinkSettings::maxSendBacklogBytes the link closes (DRN_LINKREASON_LIMIT_EXCEEDED)
     */
    UInt64 GetKeptSendBytes( void ) const;

    /**
     *  A sender of files queues more as long as GetKeptSendBytes() is less than this: then the path is full until the next
     *  pulse, and nothing waits without need. It follows the bandwidth and round trip time of the path, within the window of
     *  a lane and half of the limit of what is kept. 0 = nothing controls the rate of the link, the caller has to be careful
     */
    UInt64 GetFileAllowance( void ) const;

    /** What GetKeptSendBytes() can be before the link closes, 0 = no limit */
    UInt64 GetSendBacklogLimit( void ) const;

    /**
     *  The largest message payload that goes out in one packet of the channel, without fragments: the datagram budget
     *  on datagram channels, the stream limit on stream channels: the size of a packet of the
     *  stream and the largest message of the policy
     */
    UInt32 GetMaxUnfragmentedPayload( void ) const;

    const CORE::CString& GetRemoteNodeId( void ) const;

    /** The minor of protocol 2 the peer announced (HELLO on the accepting side, CHALLENGE on the connecting side) */
    UInt8 GetRemoteProtocolMinor( void ) const;

    UInt32 GetLinkId( void ) const;

    const CDRNAuthResult& GetAuthResult( void ) const;

    CIDRNChannelPtr GetChannel( void ) const;

    CDRNEndpoint GetRemoteEndpoint( void ) const;

    /**
     *  The counters of what the peer sent, as attributes of the node: rates, arrival intervals and their jitter,
     *  drops, limit hits, anomalies, loss and round trip times
     */
    void GetTelemetry( CORE::CDataNode& telemetry ) const;

    /** The receive limits, telemetry counters and anomaly checks of the link */
    const CDRNLinkMonitor& GetMonitor( void ) const;

    /** Stream channels: packets held back because the peer went over a receive limit */
    UInt32 GetDeferredPacketCount( void ) const;

    /** The reaper that destroys the channel on the node's thread when the link goes away on another thread */
    void SetChannelReaper( const CDRNChannelReaperPtr& reaper );

    /** The handshake agreed on a cipher: packets are encrypted and authenticated (CDRNPacketProtection) */
    bool IsProtected( void ) const;

    const CDRNPacketProtection& GetProtection( void ) const;

    /** Connecting side: the static key the acceptor proved in the handshake, NULL when it did not */
    const UInt8* GetPeerStaticKey( void ) const;

    /**
     *  Connecting side: whether the endpoint pinned the acceptor's static key ("key" parameter), so that the key the
     *  acceptor proved is the one asked for. Without a pin the proved key and the node id are the acceptor's own word.
     */
    bool HasPinnedKey( void ) const;

    /** The hash over HELLO and CHALLENGE the keys and the AUTH proof are bound to */
    const UInt8* GetTranscriptHash( void ) const;

    /** Protected packets that did not authenticate, dropped */
    UInt64 GetAuthenticationFailureCount( void ) const;

    /** Plain packets dropped because the link is protected */
    UInt64 GetDroppedPlainPacketCount( void ) const;

    /** Packets of a kind the policy does not allow on this link (0xD1, or MAC / PLAIN without public items), dropped */
    UInt64 GetDowngradedPacketCount( void ) const;

    /** Messages refused because of their packet kind (link, session components, replicator) */
    UInt64 GetProtectionDowngradeCount( void ) const;

    /** The session this link belongs to and the peer id of the other end in it, set by CDRNSession */
    void SetSessionBinding( CDRNSession* session, UInt32 peerId );
    CDRNSession* GetSession( void ) const;
    UInt32 GetSessionPeerId( void ) const;

    CDRNPeerLinkPtr GetSharedPtr( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /** The standard events of the channel: its destruction */
    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventid               ,
                           CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The test seam of the receiver's enforcement (SendAsPacketKind), defined by the test application only */
    friend class CDRNPeerLinkTestAccess;

    /**
     *  Queues a message in exactly the given packet kind, without the resolution Send() applies, on an operational
     *  protected link: what a peer that does not follow the policy would send. Reached through the test seam only.
     */
    bool SendAsPacketKind( UInt8 lane, UInt8 msgClass, UInt32 opcode, const void* payload, UInt32 payloadSize, UInt8 packetKind );

    typedef CORE::CTEventHandlerFunctor< CDRNPeerLink > TEventCallback;

    void OnChannelPacketReceived( CORE::CNotifier* notifier    ,
                                  const CORE::CEvent& eventId  ,
                                  CORE::CICloneable* eventData );

    void OnChannelConnectedEvent( CORE::CNotifier* notifier    ,
                                  const CORE::CEvent& eventId  ,
                                  CORE::CICloneable* eventData );

    void OnChannelDisconnectedEvent( CORE::CNotifier* notifier    ,
                                     const CORE::CEvent& eventId  ,
                                     CORE::CICloneable* eventData );

    void OnChannelErrorEvent( CORE::CNotifier* notifier    ,
                              const CORE::CEvent& eventId  ,
                              CORE::CICloneable* eventData );

    void OnChannelLost( void );

    CDRNPeerLink( const CDRNPeerLink& src );
    CDRNPeerLink& operator=( const CDRNPeerLink& src );

    virtual bool OnLinkMessage( const CDRNMessageView& message ) GUCEF_VIRTUAL_OVERRIDE;

    bool Start( const CIDRNChannelPtr& channel, const CDRNEndpoint& remote, bool isInitiator, const CDRNLinkSettings& settings, const CIDRNAuthenticatorPtr& authenticator );
    void OnChannelConnected( void );
    void OnPacket( const CORE::CDynamicBuffer& packet );
    bool HandleLinkMessage( const CDRNMessageView& message );
    void Refuse( TDRNLinkReason reason, const CORE::CString& text );
    void CloseNow( TDRNLinkReason reason, const CORE::CString& text );
    void SetState( TLinkState state );
    bool MakePacketRoom( CORE::CDynamicBuffer& buffer, UInt32 size ) const;
    void FlushImp( bool forceAck );
    void SendPackets( bool forceAck );
    void OnSendFailure( TDRNLinkReason reason );
    void CheckPulse( UInt64 now );
    void RequestQuickPulse( bool isWanted );
    bool CreateHalves( const CDRNLinkSettings& settings, const CDRNChannelCapabilities& capabilities, CDRNLinkPlan& plan );
    bool QueueLinkMessage( UInt8 lane, UInt32 opcode, const void* payload, UInt32 payloadSize );
    void SendHello( void );
    void ProcessReceivedPacket( const UInt8* data, UInt32 size, UInt64 now, UInt8 packetKind );
    void RefuseDowngradedPacket( UInt8 packetKind, const CORE::CString& why );
    void DeferPacket( const UInt8* data, UInt32 size, bool wasProtected, UInt8 packetKind );
    void ProcessDeferredPackets( UInt64 now );
    bool EndReceivePass( UInt64 now );
    void ForgetUnprotected( UInt64 now );
    void ChargeMessages( UInt32 bytes );
    void NegotiateFeatures( UInt32 remoteFeatures );
    UInt32 GetLocalFeatures( void ) const;
    void ReportLimit( TDRNLinkAnomalyKind kind, Float64 measured, Float64 threshold, const CORE::CString& text, UInt64 now );
    void ReportAnomaly( const CORE::CEvent& eventid, const CDRNLinkAnomaly& anomaly );
    void ExchangeChannelMessages( void );
    static TDRNLinkReason ReadRefuseReason( CDRNWireReader& reader, CORE::CString& text );

    /**
     *  What the link reads a received packet from and gives its messages to the observers with. An observer can cause that
     *  another packet arrives while it has a message: that packet has a slot of its own. The slots are kept
     */
    class CReceiveSlot
    {
        public:
        CORE::CDynamicBuffer decrypted;
        CDRNLinkMessageEventData message;

        CReceiveSlot( void );
    };

    /** While it exists the link takes a packet, or what the receiver collected, in a slot of its own */
    class CReceiveScope
    {
        public:
        explicit CReceiveScope( CDRNPeerLink& link );
        ~CReceiveScope();
        private:
        CReceiveScope( const CReceiveScope& src );
        CReceiveScope& operator=( const CReceiveScope& src );

        CDRNPeerLink& m_link;
        bool m_outerProtected;
    };

    /** A PROBE under way */
    class CProbe
    {
        public:
        bool isUnderWay;
        UInt64 sendTime;                    /**< node clock */
        UInt8 random[ DRN_PROBE_SIZE ];

        CProbe( void );
    };

    static const UInt32 MaxProbesUnderWay = 16;         /**< the oldest one makes way: nobody waits for its answer any more */
    static const UInt32 MaxProbeAnswersPerPacket = 8;   /**< a peer sends one probe per interval, more in a packet are not answered */

    bool IsProbePeer( void ) const;
    void CheckRoute( void );

    /** What a datagram of the channel holds without the tag of packet protection, 0 for a stream */
    static UInt32 GetDatagramBudget( const CDRNChannelCapabilities& capabilities );
    void SendProbe( UInt64 nodeNow );
    void OnProbe( const CDRNMessageView& message );
    void OnProbeReply( const CDRNMessageView& message );
    bool CanEncrypt( void ) const;
    void ComputeTranscriptHash( void );
    bool DeriveKeys( const UInt8* sharedEphemeral, const UInt8* sharedStatic, const CORE::CString& cipher );
    void WipeHandshakeSecrets( void );

    TLinkState m_state;
    bool m_initiator;
    CIDRNChannelPtr m_channel;
    CDRNChannelReaperPtr m_channelReaper;
    CIDRNAuthenticatorPtr m_authenticator;
    CDRNLinkSettings m_settings;
    CIDRNLinkSenderPtr m_sender;        /**< NULL until the link starts, then until its end */
    CIDRNLinkReceiverPtr m_receiver;    /**< same */
    bool m_transportIsReliable;         /**< of the channel */
    CDRNLinkPlan m_plan;                /**< what the halves work with */
    UInt64 m_deliveredMessages;         /**< what the receiver handed over, that of PLAIN packets apart */
    UInt64 m_deliveredPlainMessages;
    UInt64 m_chargedMessages;           /**< of m_deliveredMessages, what counted against the receive limits */
    UInt64 m_chargedPlainMessages;
    UInt64 m_rateLimitedPackets;        /**< not given to the receiver because the peer was over a receive limit */
    CDRNLatencyMeter m_ownMeter;
    CIDRNLatencyMeter* m_meter;
    CDRNEndpoint m_remoteEndpoint;

    UInt64 m_linkEpoch;                 /**< node clock time at which the link clock started */
    UInt64 m_remoteLinkEpoch;
    UInt64 m_stateDeadline;             /**< node clock time a handshake step must be done by */
    UInt64 m_closeDeadline;
    UInt64 m_lastReceiveTime;           /**< node clock */
    UInt64 m_lastSentThatArrived;       /**< node clock */
    UInt64 m_lastSendTime;              /**< node clock */
    UInt64 m_lastLatencyEventTime;      /**< node clock */
    TDRNLinkReason m_closeReason;
    CORE::CString m_closeText;
    bool m_wasOperational;

    CORE::CString m_remoteNodeId;
    UInt8 m_remoteProtocolMinor;
    UInt32 m_linkId;
    UInt8 m_nonce[ DRN_CHALLENGE_NONCE_SIZE ];
    CDRNAuthResult m_authResult;

    CDRNSession* m_session;
    UInt32 m_sessionPeerId;

    CORE::CDynamicBuffer m_txScratch;
    GUCEF::vector< CReceiveSlot* > m_receiveSlots;
    UInt32 m_receiveDepth;                                  /**< slots in use: more than one when a packet comes from within a message of another */

    CDRNLinkMonitor m_monitor;
    CDRNLinkMonitor m_plainMonitor;                         /**< the receive limits of PLAIN packets, apart from the authenticated traffic */
    UInt64 m_plainPacketsOverLimit;
    GUCEF::vector< CORE::CDynamicBuffer > m_deferred;      /**< stream channels: packets held back for the receive limits */
    UInt32 m_deferredHead;
    UInt64 m_deferredBytes;
    CORE::CDynamicBuffer m_deferredScratch;
    GUCEF::vector< UInt8 > m_deferredProtected;
    bool m_isProcessingDeferred;                           /**< the packet in m_deferredScratch is being read */

    // handshake 2 and packet protection
    CDRNPacketProtection m_protection;
    UInt8 m_ephemeralPrivate[ DRN_HANDSHAKE_KEY_SIZE ];
    UInt8 m_ephemeralPublic[ DRN_HANDSHAKE_KEY_SIZE ];
    bool m_haveEphemeral;
    CORE::CDynamicBuffer m_helloPayload;
    CORE::CDynamicBuffer m_challengePayload;
    UInt8 m_transcriptHash[ DRN_HANDSHAKE_HASH_SIZE ];
    UInt8 m_pinnedKey[ DRN_HANDSHAKE_KEY_SIZE ];
    bool m_havePinnedKey;
    UInt8 m_peerStaticKey[ DRN_HANDSHAKE_KEY_SIZE ];
    bool m_havePeerStaticKey;
    CORE::CString::StringVector m_offeredCiphers;
    bool m_currentPacketProtected;
    bool m_isPeerProtected;                                /**< a packet with the keys of the link came in: none without them is taken anymore */
    UInt64 m_downgradedPackets;
    UInt64 m_protectionDowngrades;
    UInt64 m_lastDowngradeReport;
    CORE::CDynamicBuffer m_protectBuffer;
    UInt32 m_packetRoom;                /**< of a buffer for a packet once the link is operational, 0 = by the packets, which have no usual size on a stream */
    UInt64 m_authFailures;
    UInt64 m_droppedPlainPackets;
    bool m_isBacklogOverLimit;
    TDRNLinkReason m_sendFailure;       /**< why messages that were accepted cannot be sent, DRN_LINKREASON_NONE = they can */
    bool m_hasQuickPulse;               /**< passes that are closer together were asked for */
    UInt64 m_quickPulseTime;            /**< when they were needed last */

    // the round trip time by PROBE
    UInt32 m_probeIntervalMs;
    UInt64 m_lastProbeTime;             /**< node clock */
    CProbe m_probes[ MaxProbesUnderWay ];
    UInt32 m_nextProbe;
    UInt32 m_probeAnswers;              /**< for the packet that is being processed */
    UInt32 m_probeRoute;                /**< CIDRNChannel::GetRouteNumber() of what is measured */
    UInt32 m_probeSamples;              /**< of that route */
    UInt32 m_probeRttUs;
    UInt32 m_probeVarianceUs;
    bool m_hasGivenProbe;               /**< what GetProbeRtt() gives */
    UInt32 m_givenProbeRttUs;
    UInt32 m_givenProbeVarianceUs;
};

/*-------------------------------------------------------------------------*/

typedef CDRNPeerLink::CDRNPeerLinkPtr                   CDRNPeerLinkPtr;
typedef GUCEF::vector< CDRNPeerLinkPtr >                TDRNPeerLinkVector;
typedef CORE::CTCloneableObj< CDRNPeerLinkPtr >         CDRNPeerLinkEventData;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNPEERLINK_H ? */
