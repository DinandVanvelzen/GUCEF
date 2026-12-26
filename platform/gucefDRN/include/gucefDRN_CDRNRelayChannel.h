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

#ifndef GUCEF_DRN_CDRNRELAYCHANNEL_H
#define GUCEF_DRN_CDRNRELAYCHANNEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CIDRNCHANNEL_H
#include "gucefDRN_CIDRNChannel.h"
#define GUCEF_DRN_CIDRNCHANNEL_H
#endif /* GUCEF_DRN_CIDRNCHANNEL_H ? */

#ifndef GUCEF_DRN_CDRNCONNECTOR_H
#include "gucefDRN_CDRNConnector.h"
#define GUCEF_DRN_CDRNCONNECTOR_H
#endif /* GUCEF_DRN_CDRNCONNECTOR_H ? */

#ifndef GUCEF_DRN_CDRNENDPOINTLIST_H
#include "gucefDRN_CDRNEndpointList.h"
#define GUCEF_DRN_CDRNENDPOINTLIST_H
#endif /* GUCEF_DRN_CDRNENDPOINTLIST_H ? */

#ifndef GUCEF_DRN_CDRNRELAYPATHINFO_H
#include "gucefDRN_CDRNRelayPathInfo.h"
#define GUCEF_DRN_CDRNRELAYPATHINFO_H
#endif /* GUCEF_DRN_CDRNRELAYPATHINFO_H ? */

#ifndef GUCEF_DRN_CDRNRELAYROUTE_H
#include "gucefDRN_CDRNRelayRoute.h"
#define GUCEF_DRN_CDRNRELAYROUTE_H
#endif /* GUCEF_DRN_CDRNRELAYROUTE_H ? */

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

class CDRNNode;
class CDRNRelayClient;
class CDRNRelayBinding;

/**
 *  A channel whose packets travel as FORWARD messages over a link to a relay service. To the peer link on top of it
 *  it is a datagram channel like any other: the link does its own reliability end to end.
 *  Endpoint: relay://<relay host>:<relay port>/<realm>/<peer id>?via=<channel type to the relay, default udp>, with
 *  relayPolicy (the relay's policy hash: the link to the relay runs under it) and relayKey (pins the relay's key).
 *  Made by the node for relay endpoints (the channel needs the node's relay client), not by the channel factory.
 *
 *  Once the link on top of it is operational the channel has a path over every relay that both ends are bound at in the
 *  realm. The ends tell each other their ids and pings there (DRN_LINK_RELAY_PATHS), the end that made the link chooses
 *  (CDRNRelayRoute, DRN_LINK_RELAY_ROUTE). It sends over the chosen path, over all of them while the other end is silent,
 *  and takes what comes over any. It ends when it has no path left.
 */
class GUCEF_DRN_EXPORT_CPP CDRNRelayChannel : public CIDRNChannel
{
    public:

    explicit CDRNRelayChannel( CDRNRelayClient& client );

    virtual ~CDRNRelayChannel();

    virtual bool Connect( const CDRNEndpoint& remote ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsConnected( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SendPacket( const void* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;
    virtual const CDRNChannelCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CDRNEndpoint GetRemoteEndpoint( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::CString GetChannelType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE;
    virtual CORE::PulseGeneratorPtr GetPulseGenerator( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsRelayed( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnPeerMessage( UInt32 opcode, CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool TakePeerMessage( UInt32& opcode, CORE::CDynamicBuffer& payload ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetPeerLinkState( bool isInitiator, UInt64 lastReceive, UInt32 lossPermille ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetRouteNumber( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The id of the other end in the realm, at the relay in use */
    UInt32 GetRemotePeerId( void ) const;

    /** Relays over which packets can go to the other end now */
    UInt32 GetReadyPathCount( void ) const;

    /** From this end to the other one through the relay in use, 0 while it is not known */
    UInt32 GetCumulativePingUs( void ) const;

    private:

    friend class CDRNRelayClient;
    friend class CDRNRelayBinding;

    /** A relay both ends can be bound at */
    class CPath
    {
        public:

        UInt32 pathId;                  /**< for the route, from 1 */
        CDRNRelayBinding* binding;
        CORE::CString relayKey;         /**< hex of the key the relay proved, empty if it has none */
        CORE::CString relayAddress;     /**< how this end reaches it, for a relay without a key */
        UInt32 remotePeerId;            /**< the id of the other end there, 0 = not known */
        bool isPrimary;                 /**< the link was made over it: packets with that id belong here and nowhere else */
        bool isAccepted;                /**< counted by the binding as accepted */
        bool isOpenedByOther;           /**< accepted from a packet that opens a handshake, not from one left of an earlier link */
        bool isOtherKnown;              /**< the other end knows the id of this one there: it takes what comes over it */
        bool isOtherUsable;
        UInt32 otherPingUs;
        bool isTold;                    /**< the other end named the relay */
        bool awaitsUnknown;             /**< the id of this end changed: what the other end knows is the old one until it said that it knows none */
        bool saysUnknown;               /**< the id of the other end changed: to be told once that the old one is not known any more */
        bool saysUnusable;              /**< it failed for this end though the binding is there */
        bool isUnusableSent;
        UInt64 unusableSince;
        UInt64 lastArrival;             /**< of a packet from the other end over it, node time */

        // what the other end was told last
        UInt32 sentPeerId;
        UInt32 sentPingUs;
        bool isUsableSent;
        bool isKnownSent;
        bool isSent;

        CPath( void );
    };

    typedef GUCEF::vector< CPath > TPathVector;

    CDRNRelayChannel( const CDRNRelayChannel& src );
    CDRNRelayChannel& operator=( const CDRNRelayChannel& src );

    void OnBindingReady( UInt32 maxPacketSize );
    void OnBindingGone( void );
    void OnPacket( const UInt8* data, UInt32 size );
    void Tick( UInt64 now );

    /** The path over the relay a link is made through */
    CPath& AddPrimaryPath( CDRNRelayBinding& binding, UInt32 remotePeerId );
    CPath* FindPath( UInt32 pathId );
    const CPath* FindPath( UInt32 pathId ) const;
    CPath* FindPathOf( const CDRNRelayBinding& binding );

    /** A binding failed: true when the channel goes on over another relay */
    bool OnBindingLost( CDRNRelayBinding& binding );

    /** Makes the paths fit the bindings of the node, and with isNews what the other end told */
    void SyncPaths( bool isNews );
    void NameRelay( CPath& path );
    static bool IsSameRelay( const CPath& path, const CORE::CString& realm, const CDRNRelayPathInfo& info );

    /** Whether the binding hands packets of the other end to this channel, now or when one comes */
    bool IsClaimStanding( const CPath& path ) const;

    /** Whether packets can go over the path */
    bool IsPathReady( const CPath& path ) const;

    /** Whether the relay answers and the packets of the link fit */
    bool IsPathWorking( const CPath& path, UInt64 now ) const;
    bool SendOver( const CPath& path, const void* data, UInt32 size );
    void UpdateRoute( UInt64 now );
    void UpdateSilence( UInt64 now );

    /** Whether the other end is heard, though not over the path in use for so long */
    bool IsOtherHeardElsewhere( UInt64 now, UInt64 silenceTime ) const;

    void FailPathInUse( UInt64 now, const char* why );
    void UsePath( UInt32 pathId, UInt64 now );

    bool IsUsableForOther( const CPath& path, UInt64 now ) const;
    bool ArePathsDue( UInt64 now ) const;
    void WritePaths( CORE::CDynamicBuffer& payload, UInt64 now );
    void WriteRoute( CORE::CDynamicBuffer& payload );
    bool ReadPaths( CDRNWireReader& reader );
    bool ReadRoute( CDRNWireReader& reader );

    CDRNRelayClient* m_client;
    CDRNChannelCapabilities m_capabilities;
    CORE::PulseGeneratorPtr m_pulseGenerator;
    CDRNEndpoint m_remote;
    CORE::CString m_realm;
    TPathVector m_paths;
    UInt32 m_nextPathId;
    UInt32 m_pathInUse;                 /**< path id, 0 = none */
    CDRNRelayRoute m_route;
    TDRNRelayPathInfoVector m_told;     /**< what the other end told last */
    UInt32 m_seenBindings;              /**< CDRNRelayClient::m_bindingsNumber the paths fit */
    UInt32 m_routeNumber;
    UInt32 m_choiceNumber;              /**< of the last RELAY_ROUTE sent, or taken */
    bool m_isRouteDue;
    UInt32 m_pendingChoice;             /**< path id the other end chose, until it is taken */
    bool m_isLinkOperational;           /**< SetPeerLinkState() was called */
    bool m_isInitiator;
    UInt64 m_lastReceive;               /**< from the other end, as the link says */
    UInt64 m_usualGap;                  /**< smoothed time between receives, a link that seldom sends is not silent */
    bool m_isSilent;                    /**< the path in use is: what goes out goes over all paths */
    bool m_hasNoWorkingPath;            /**< no relay is known to work at both ends: the same */
    UInt64 m_lastRouteChange;
    UInt32 m_lossPermille;
    UInt64 m_lossSince;                 /**< above the limit, 0 = it is not */
    UInt64 m_lastPathsSent;
    bool m_arePathsForced;
    bool m_connected;
    bool m_announceConnected;
    bool m_announceDisconnected;
    CORE::CDynamicBuffer m_rxView;
    CDRNPacketEventData m_rxEventData;
};

/*-------------------------------------------------------------------------*/

/**
 *  A link to a relay service with a binding in one realm, and the relay channels that use it. One that is lost or did
 *  not come about is made again, after 1 s, doubling to 30 s, as long as the node offers it or a channel has a path
 *  over it.
 */
class GUCEF_DRN_EXPORT_CPP CDRNRelayBinding
{
    public:

    enum TBindingState
    {
        BINDINGSTATE_CONNECTING ,
        BINDINGSTATE_BINDING    ,
        BINDINGSTATE_BOUND      ,
        BINDINGSTATE_WAITING    ,       /**< failed, to be made again */
        BINDINGSTATE_FAILED             /**< for good: over the link of a member that is gone */
    };

    CORE::CString m_relayHost;
    UInt16 m_relayPort;
    CORE::CString m_via;              /**< channel type to the relay */
    CORE::CString m_realm;
    CORE::CString m_token;
    CORE::CString m_relayPolicy;          /**< hex of the relay's policy hash, empty: the node's policy */
    CORE::CString m_relayKey;             /**< hex of the relay's static key, empty: not pinned */
    CORE::CString m_provenKey;            /**< hex of the static key the relay proved in the handshake, empty: none */
    UInt32 m_requestedPeerId;
    UInt32 m_boundPeerId;                 /**< 0 while it is not bound */
    bool m_isOverLink;                    /**< over the link of a session, made by BindOverLink() */
    bool m_advertise;                 /**< the node offers its relay endpoint as one of its own */
    TBindingState m_state;
    CORE::CString m_failure;
    CDRNConnectorPtr m_connector;
    CDRNPeerLinkPtr m_link;
    UInt32 m_maxPacketSize;

    /** Channels accepted from peers that reach this node through the binding, at once */
    static const UInt32 MaxAcceptedChannels = 1024;

    /** The largest name of a realm in bytes */
    static const UInt32 MaxRealmNameSize = 256;

    CDRNRelayBinding( void );

    /** relay://host:port/realm/<bound peer id>?via=... */
    CDRNEndpoint GetEndpoint( void ) const;

    /** That of another peer id in the realm, without the policy and key of the relay */
    CDRNEndpoint GetEndpointOf( UInt32 peerId ) const;

    private:

    friend class CDRNRelayClient;
    friend class CDRNRelayChannel;

    typedef GUCEF::vector< CDRNRelayChannel* > TChannelVector;

    TChannelVector m_channelsByPeerId;
    TChannelVector m_waiting;           /**< connecting channels until the binding is bound */
    TChannelVector m_claims;            /**< channels whose other end said that it has an id here, without proof until a packet of it comes */
    UInt32 m_acceptedCount;             /**< accepted channels there are */
    bool m_acceptLimitReported;
    UInt64 m_stateSince;
    UInt32 m_retryDelayMs;
    UInt64 m_retryTime;
    bool m_isLossReported;              /**< RelayBindingLostEvent, once until it is bound again */
    UInt8 m_header[ 8 ];
};

/*-------------------------------------------------------------------------*/

/**
 *  The node's side of relaying: bindings at relay services, the relay channels over them. Packets that arrive for a
 *  peer id without a channel are a new connection: the client makes an accepting relay channel for it and hands it
 *  to the node as a listener would. Run by the node, on its thread.
 *
 *  An end of a link that says which ids it has at other relays only says so. A packet of such an id goes to the
 *  channel that claims it, and what opens a handshake is a new connection all the same. So who claims the id of another
 *  member keeps nobody from linking with that one.
 */
class GUCEF_DRN_EXPORT_CPP CDRNRelayClient
{
    public:

    explicit CDRNRelayClient( CDRNNode& node );

    ~CDRNRelayClient();

    /** The one a node runs, NULL when it runs none. To be used under the lock of the node */
    static CDRNRelayClient* GetClientOf( const CDRNNode& node );

    /**
     *  Binds at the relay service reached at the given endpoint (udp://host:port, tcp://...) in a realm, as the
     *  given peer id or (0) one the relay hands out. Once bound, the relay endpoint is one of the node's endpoints.
     *  False for no relay service or realm, or when the node binds at CDRNRelayRouteSettings::maxRelays in the realm
     *  already.
     */
    bool Bind( const CDRNEndpoint& relayService, const CORE::CString& realm, UInt32 requestedPeerId, const CORE::CString& token );

    /** The relay endpoints of the bindings that are bound and offered */
    void GetBoundEndpoints( CDRNEndpointList& endpoints ) const;

    bool IsBound( const CDRNEndpoint& relayService, const CORE::CString& realm ) const;

    /** A channel to a relay endpoint */
    CIDRNChannelPtr CreateChannel( const CDRNEndpoint& remote );

    /**
     *  Binds at the relay service of a node there is a link with already, over that link: a member that passes packets on
     *  for another one. The link is one of a session, and the binding gets the peer id of this node in that session. It is
     *  not one of the node's endpoints, ends with the link and is not made again. True when it is there or on its way,
     *  IsBoundOverLink() tells which.
     */
    bool BindOverLink( const CDRNPeerLinkPtr& link, const CORE::CString& realm );

    bool IsBoundOverLink( const CDRNPeerLink& link, const CORE::CString& realm ) const;

    /** Whether a link goes over the binding of BindOverLink() */
    bool IsUsedOverLink( const CDRNPeerLink& link ) const;

    /** Gives the binding of BindOverLink() up, links over it that have no other relay end */
    void UnbindOverLink( const CDRNPeerLink& link );

    /**
     *  What to connect to for a member that is bound at the same node, by its peer id in the session. Only this node can
     *  use the endpoint. False when there is no binding over the link
     */
    bool GetEndpointOverLink( const CDRNPeerLink& link, UInt32 remotePeerId, CDRNEndpoint& endpoint ) const;

    /** Whether the endpoint has the form of those of GetEndpointOverLink(), which mean nothing to another node than the one they are from */
    static bool IsOverLinkForm( const CDRNEndpoint& endpoint );

    /** Whether the endpoint is one of this node over a binding of BindOverLink() that is there */
    bool IsEndpointOverLink( const CDRNEndpoint& endpoint ) const;

    /**
     *  The relay endpoints in the order of the ping between this node and their relays, those at relays it is not bound at
     *  last; the others stay before them in the order they have
     */
    void SortByPing( CDRNEndpointList& endpoints ) const;

    /**
     *  The relay a link goes through, false for a link that does not go through one of this client.
     *  @param cumulativePingUs     from this end to the relay plus from there to the other end, 0 while it is not known
     */
    bool GetRouteOf( const CDRNPeerLink& link, CDRNEndpoint& relay, UInt32& cumulativePingUs ) const;

    /** Whether links change to another relay only when theirs fails, not for a better ping: during an election */
    void SetOnlyFailures( bool onlyFailures );

    /** RELAY messages from the links to relays, false if the link is not one of those */
    bool OnLinkMessage( CDRNPeerLink* link, const CDRNLinkMessage& message );

    void OnLinkClosed( CDRNPeerLink* link );

    void Tick( UInt64 nodeNow );

    void Shutdown( void );

    // used by the channels

    bool Forward( CDRNRelayBinding& binding, UInt32 toPeerId, const void* data, UInt32 size );
    void Detach( CDRNRelayChannel& channel );

    private:

    friend class CDRNRelayChannel;

    typedef GUCEF::vector< CDRNRelayBinding* > TBindingVector;
    typedef GUCEF::vector< CDRNRelayChannel* > TChannelVector;

    CDRNRelayClient( const CDRNRelayClient& src );
    CDRNRelayClient& operator=( const CDRNRelayClient& src );

    CDRNRelayBinding* FindBinding( const CORE::CString& host, UInt16 port, const CORE::CString& via, const CORE::CString& realm ) const;
    CDRNRelayBinding* AddBinding( const CORE::CString& host, UInt16 port, const CORE::CString& via, const CORE::CString& realm, UInt32 requestedPeerId,
                                  const CORE::CString& token, bool advertise, const CORE::CString& relayPolicy, const CORE::CString& relayKey );
    CDRNRelayBinding* FindBindingByKey( const CORE::CString& relayKey, const CORE::CString& realm ) const;
    CDRNRelayBinding* FindBindingByLink( const CDRNPeerLink* link ) const;
    void StartBinding( CDRNRelayBinding& binding );

    /**
     *  The application named the relay of a binding that was made for an endpoint of another node: it gets the token. A
     *  link to the relay that was made without the key the application gives is made again
     */
    void TrustBinding( CDRNRelayBinding& binding, const CORE::CString& token, const CORE::CString& relayPolicy, const CORE::CString& relayKey );
    void SendBind( CDRNRelayBinding& binding );
    bool OnBindReply( CDRNRelayBinding& binding, CDRNWireReader& reader );
    bool OnForward( CDRNRelayBinding& binding, CDRNWireReader& reader );
    void FailBinding( CDRNRelayBinding& binding, const CORE::CString& reason );
    void AttachChannel( CDRNRelayBinding& binding, CDRNRelayChannel& channel, UInt32 remotePeerId );
    void EndChannel( CDRNRelayChannel& channel );

    /** The channel packets of a peer id go to, NULL = none */
    static CDRNRelayChannel* GetOwner( const CDRNRelayBinding& binding, UInt32 peerId );
    static void SetOwner( CDRNRelayBinding& binding, UInt32 peerId, CDRNRelayChannel* channel );
    static void AddClaim( CDRNRelayBinding& binding, CDRNRelayChannel& channel );

    /** The binding hands nothing to the path any more */
    /** Whether links may go over the binding: a node that hides its address uses only relays it was told to bind at */
    bool MayUse( const CDRNRelayBinding& binding ) const;
    static void ReleasePath( CDRNRelayChannel& channel, CDRNRelayChannel::CPath& path );
    static void RemoveFrom( TChannelVector& channels, const CDRNRelayChannel* channel );
    void OfferToClaims( CDRNRelayBinding& binding, UInt32 fromPeerId, const TChannelVector& claims, const UInt8* packet, UInt32 packetSize );
    CDRNPeerLinkPtr FindLinkOf( const CDRNRelayChannel& channel ) const;
    bool IsUsed( const CDRNRelayBinding& binding ) const;
    static UInt32 GetPingUs( const CDRNRelayBinding& binding, UInt32& samples );

    /** Whether something came over the link to the relay lately */
    bool IsAnswering( const CDRNRelayBinding& binding, UInt64 now ) const;

    /** CDRNRelayRouteSettings::relaySilenceMs in microseconds, longer when echoes are rare */
    UInt64 GetSilenceTime( void ) const;

    CDRNNode* m_node;
    TBindingVector m_bindings;
    TChannelVector m_channels;      /**< every relay channel, for the ticks */
    bool m_onlyFailures;
    UInt32 m_bindingsNumber;        /**< rises when a binding is bound or lost */
    UInt32 m_nextOverLinkNumber;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNRELAYCHANNEL_H ? */
