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

#ifndef GUCEF_DRN_CDRNNODE_H
#define GUCEF_DRN_CDRNNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CTSGNOTIFIER_H
#include "CTSGNotifier.h"
#define GUCEF_CORE_CTSGNOTIFIER_H
#endif /* GUCEF_CORE_CTSGNOTIFIER_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_MT_CSEMAPHORE_H
#include "gucefMT_CSemaphore.h"
#define GUCEF_MT_CSEMAPHORE_H
#endif /* GUCEF_MT_CSEMAPHORE_H ? */

#ifndef GUCEF_DRN_CDRNNODESETTINGS_H
#include "gucefDRN_CDRNNodeSettings.h"
#define GUCEF_DRN_CDRNNODESETTINGS_H
#endif /* GUCEF_DRN_CDRNNODESETTINGS_H ? */

#ifndef GUCEF_DRN_CIDRNCHANNELLISTENER_H
#include "gucefDRN_CIDRNChannelListener.h"
#define GUCEF_DRN_CIDRNCHANNELLISTENER_H
#endif /* GUCEF_DRN_CIDRNCHANNELLISTENER_H ? */

#ifndef GUCEF_DRN_CDRNPEERLINK_H
#include "gucefDRN_CDRNPeerLink.h"
#define GUCEF_DRN_CDRNPEERLINK_H
#endif /* GUCEF_DRN_CDRNPEERLINK_H ? */

#ifndef GUCEF_DRN_CDRNCONNECTOR_H
#include "gucefDRN_CDRNConnector.h"
#define GUCEF_DRN_CDRNCONNECTOR_H
#endif /* GUCEF_DRN_CDRNCONNECTOR_H ? */

#ifndef GUCEF_DRN_CIDRNWAITCONDITION_H
#include "gucefDRN_CIDRNWaitCondition.h"
#define GUCEF_DRN_CIDRNWAITCONDITION_H
#endif /* GUCEF_DRN_CIDRNWAITCONDITION_H ? */

#ifndef GUCEF_DRN_CDRNNODETASK_H
#include "gucefDRN_CDRNNodeTask.h"
#define GUCEF_DRN_CDRNNODETASK_H
#endif /* GUCEF_DRN_CDRNNODETASK_H ? */

#ifndef GUCEF_DRN_CDRNNODEPULSEDRIVER_H
#include "gucefDRN_CDRNNodePulseDriver.h"
#define GUCEF_DRN_CDRNNODEPULSEDRIVER_H
#endif /* GUCEF_DRN_CDRNNODEPULSEDRIVER_H ? */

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
class CDRNApplicationNotifier;
class CIDRNAccessPolicy;
class CIDRNBanList;
class CDRNNodeTask;
class CDRNRelayClient;
class CDRNRelayService;

/*-------------------------------------------------------------------------*/

/** Event data of the link events of the node */
class GUCEF_DRN_EXPORT_CPP CDRNNodeLinkInfo
{
    public:

    CDRNPeerLinkPtr m_link;
    CDRNLinkClosedInfo m_closedInfo;      /**< LinkClosedEvent, LinkRefusedEvent, ConnectFailedEvent */
    CDRNLatencyInfo m_latencyInfo;        /**< LatencyUpdateEvent */
    CDRNLinkAnomaly m_anomaly;            /**< PeerLimitExceededEvent, ClockAnomalyEvent, TrafficAnomalyEvent, ProtectionAnomalyEvent */

    CDRNNodeLinkInfo( void );
};

typedef CORE::CTCloneableObj< CDRNNodeLinkInfo > CDRNNodeLinkEventData;

/*-------------------------------------------------------------------------*/

/**
 *  A DRN node: owns the channel listeners, the links, the connectors and the sessions.
 *
 *  Everything runs on the pulse generator of the node, which is only ever pulsed under the node lock: by default a
 *  pulse generator of the node's own that the node pulses when the application's pulse generator (the global one by
 *  default) pulses it, or with CDRNNodeSettings::ownThread the pulse generator of a dedicated task the node sets up
 *  through the task manager on the pool CDRNNodeSettings::threadPoolName (CDRNNodeTask). The node's events
 *  (and those of its sessions) reach the application on the application's pulse generator in both cases: with
 *  a thread of its own they are mailed over, as CORE::CTSGNotifier does. The node's own objects (links,
 *  channels, connectors) send their events from the node's thread; with ownThread observe the node and the
 *  sessions instead of the links. Calls into the node and its sessions are thread-safe: they take the node lock,
 *  which the node's thread holds while it works.
 */
class GUCEF_DRN_EXPORT_CPP CDRNNode : public CORE::CTSGNotifier
{
    public:

    static const CORE::CEvent LinkOperationalEvent;        /**< CDRNNodeLinkEventData */
    static const CORE::CEvent LinkClosedEvent;             /**< CDRNNodeLinkEventData */
    static const CORE::CEvent LinkRefusedEvent;            /**< CDRNNodeLinkEventData */
    static const CORE::CEvent LatencyUpdateEvent;          /**< CDRNNodeLinkEventData */
    static const CORE::CEvent RelayBoundEvent;             /**< CORE::TCloneableString: the relay endpoint of the node */
    static const CORE::CEvent RelayBindingLostEvent;       /**< CORE::TCloneableString: why */
    static const CORE::CEvent PeerLimitExceededEvent;      /**< CDRNNodeLinkEventData: see CDRNPeerLink */
    static const CORE::CEvent ClockAnomalyEvent;           /**< CDRNNodeLinkEventData: see CDRNPeerLink */
    static const CORE::CEvent TrafficAnomalyEvent;         /**< CDRNNodeLinkEventData: see CDRNPeerLink */
    static const CORE::CEvent ProtectionAnomalyEvent;      /**< CDRNNodeLinkEventData: see CDRNPeerLink */

    static void RegisterEvents( void );

    typedef GUCEF::vector< CDRNSession* > TSessionVector;

    /** A node delivering its events on the global pulse generator */
    CDRNNode( void );

    /** A node delivering its events on the given pulse generator */
    explicit CDRNNode( const CORE::PulseGeneratorPtr& appPulseGenerator );

    virtual ~CDRNNode();

    /**
     *  Takes the settings. The threading choice can only change while the node has no listeners and no links.
     *  Fails if the authenticator is not one the security policy allows or the node id is empty.
     *
     *  The links made from then on get the machinery of the settings (CDRNNodeSettings::plan); links that exist keep
     *  theirs. Settings of which no plan can be made are taken by a node without listeners, links and connectors,
     *  which then refuses to start, to listen and to link; a node that has any of these refuses them and keeps
     *  what it had.
     */
    bool SetSettings( const CDRNNodeSettings& settings );

    const CDRNNodeSettings& GetSettings( void ) const;

    /**
     *  Listens on the listen endpoints of the settings, fails if the security policy cannot be honoured or no plan can be
     *  made of the settings. The plan is made anew, so that a machinery registered since SetSettings() is found
     */
    bool Start( void );

    /** Closes the sessions, the links and the listeners and stops the thread of the node */
    void Stop( void );

    bool Listen( const CDRNEndpoint& local );

    void StopListening( void );

    /** The endpoints the node listens on, followed by its relay endpoints */
    CDRNEndpointList GetListenEndpoints( void ) const;

    /**
     *  Binds at the relay service reached at relayService (udp://host:port for instance) in a realm, as the given id
     *  or one the relay hands out. Once bound (RelayBoundEvent) the relay endpoint is one of the node's endpoints and
     *  peers reach the node through the relay. The node's relayToken goes with the binding unless one is given; it goes to
     *  no relay the application did not name here or to Connect().
     *  The link to the relay service runs under the policy the relay advertises in parameter "policy" of the endpoint
     *  (GetPublishedEndpoints() of the relay node), so a game with a policy of its own can use any relay; the links
     *  through the relay run end to end under the game's policy. Without the parameter the node's own policy is used.
     *  A "key" parameter pins the relay's static key. Both go into the node's relay endpoints (relayPolicy,
     *  relayKey) for the peers that connect through it.
     */
    bool BindAtRelay( const CDRNEndpoint& relayService, const CORE::CString& realm, UInt32 requestedId = 0, const CORE::CString* token = GUCEF_NULL );

    bool IsBoundAtRelay( const CDRNEndpoint& relayService, const CORE::CString& realm ) const;

    /** The relay endpoints the node is bound under */
    CDRNEndpointList GetRelayEndpoints( void ) const;

    /**
     *  Whether the node was told to bind at a relay (BindAtRelay(), once for every relay), bound or not: its own relays. A member that links
     *  through relays only (CDRNSessionSettings::relayOnly) connects to others through these and no others, as the host of
     *  a relay endpoint learns the address of who connects to it
     */
    bool HasOwnRelay( void ) const;

    /**
     *  Finds the own relay a relay endpoint goes through: the one at the same address, or one with the same pinned key that
     *  is reached at another address, in the same realm.
     *  @param resolved     the endpoint as this node reaches it: address, policy and key of the relay are those given to
     *                      BindAtRelay(), only the peer id and the public key of the other node are those of the endpoint
     *  An endpoint of a platform whose relays this process forces (SetPlatformRelay()) is resolved too: to its address and
     *  the public key of the other node, without any other parameter, as those can turn off the relays of the platform.
     *  False when it is neither, or goes through a relay that is not an own one
     */
    bool ResolveOwnRelay( const CDRNEndpoint& endpoint, CDRNEndpoint& resolved ) const;

    /**
     *  Tells DRN of a channel type whose endpoints name a user of a platform and no network address, and which has relays
     *  of its own. It holds for the whole process, as such a platform has one setting for all its links.
     *  Every member of a session with such endpoints says this, so that it passes on those of members that link through
     *  relays only.
     *  @param isAlwaysRelayed  the platform was told to relay every link of this process, and took it: only then a member
     *                          that links through relays only uses the type. To be set before Host() and Join(), and false
     *                          as soon as it is not so. DRN cannot check it before a link is made
     *  @return false for the types DRN has itself, whose endpoints are network addresses
     */
    static bool SetPlatformRelay( const CORE::CString& channelType, bool isAlwaysRelayed );

    /** Whether the type was given to SetPlatformRelay() */
    static bool IsPlatformRelay( const CORE::CString& channelType );

    /** Whether the type was given to SetPlatformRelay() with isAlwaysRelayed */
    static bool IsAlwaysRelayed( const CORE::CString& channelType );

    /** Whether there is any such type */
    static bool HasAlwaysRelayedPlatform( void );

    /** The same for one relay, given as any endpoint at it */
    static bool ResolveAtRelay( const CDRNEndpoint& endpoint, const CDRNEndpoint& relay, CDRNEndpoint& resolved );

    /** The public half of the node's static x25519 key, false when the node has none (no key agreement codec) */
    bool GetPublicKey( UInt8* publicKey ) const;

    /** The public key in hex, empty when there is none */
    CORE::CString GetPublicKeyString( void ) const;

    /**
     *  The advertised endpoints with the node's public key as parameter "key" (a peer that connects to such an
     *  endpoint refuses a node that cannot prove that key: pinning) and the hash of its security policy as "policy"
     *  (what a node binding at this node's relay service links under, see BindAtRelay())
     */
    CDRNEndpointList GetPublishedEndpoints( void ) const;

    /** What the node tells others to reach it at (CDRNReachabilityManager sets it), empty = its listen endpoints */
    void SetAdvertisedEndpoints( const CDRNEndpointList& endpoints );

    /**
     *  With true the node names only relay endpoints as its own, whatever it listens on and was given
     *  (CDRNReachabilityManager sets it by CDRNReachabilitySettings::relayOnly)
     */
    void SetAdvertisesRelaysOnly( bool relaysOnly );

    /** Another number whenever something the endpoints of this node follow from changed: listeners, relays, settings */
    UInt32 GetEndpointsVersion( void ) const;

    /** The advertised endpoints, else the listen endpoints */
    CDRNEndpointList GetAdvertisedEndpoints( void ) const;

    /** The relay service of the node, NULL unless relayEnabled or a member of a session has this node pass its packets on */
    CDRNRelayService* GetRelayService( void ) const;

    /** A channel to the endpoint: of the channel factory, or a relay channel for relay endpoints */
    CIDRNChannelPtr CreateChannel( const CDRNEndpoint& remote );

    /**
     *  Connects through a connector, the node's authenticator settings are used if credentials are not given.
     *  The relays of relay endpoints given here are ones the application trusts: they get the relayToken of the node, now
     *  and when another node names them. For endpoints another node told of there is ConnectToNamedEndpoints()
     */
    CDRNConnectorPtr Connect( const CDRNEndpointList& remote, const CDRNAuthSettings* credentials = GUCEF_NULL );

    /**
     *  Connects to endpoints that another node named. A relay the application named too (BindAtRelay(), Connect()) gets the
     *  relayToken of the node, any other relay is used without it: the other node could have named one of its own, to
     *  collect the token. A relay that asks for a token is known from the application.
     *  @param triesAllWays     see CDRNConnector::SetTriesAllWays()
     */
    CDRNConnectorPtr ConnectToNamedEndpoints( const CDRNEndpointList& remote, bool triesAllWays = false );

    void GetLinks( TDRNPeerLinkVector& links ) const;

    UInt32 GetLinkCount( bool operationalOnly = false ) const;

    /** Sessions are owned by the node */
    CDRNSession* CreateSession( void );

    /**
     *  Closes and deletes the session. Calls of namespace clients of it that are under way on other threads are ended
     *  first; they need the node lock to leave, so this is not to be called with that lock held
     */
    void DestroySession( CDRNSession* session );

    const TSessionVector& GetSessions( void ) const;

    /** The hosted session with the given name, NULL if there is none */
    CDRNSession* FindSession( const CORE::CString& sessionName ) const;

    /** Not owned, NULL restores the default policy */
    void SetAccessPolicy( CIDRNAccessPolicy* policy );

    CIDRNAccessPolicy& GetAccessPolicy( void );

    /** Not owned, NULL for none. Consulted when a channel is accepted (address) and when a link authenticated (user id). */
    void SetBanList( CIDRNBanList* banList );

    CIDRNBanList* GetBanList( void ) const;

    /** Node counters: channels refused at accept, by reason, and the links in their handshake */
    void GetTelemetry( CORE::CDataNode& telemetry ) const;

    /** Accepted channels closed right away: policy, ban, pending handshakes, handshake rate */
    UInt32 GetRefusedAcceptCount( void ) const;

    /** Accepted links that did not finish their handshake yet */
    UInt32 GetPendingHandshakeCount( void ) const;

    /**
     *  Messages that arrived over a link and had no receiver: a message class this node does not know, or a known
     *  class without a component in the session (telemetry "unhandledMessages")
     */
    UInt32 GetUnhandledMessageCount( void ) const;

    /**
     *  The pulse generator of the thread that drives the node: the application's without a thread of its own (its pulses
     *  have the node work), the node's own with one (GetWorkPulseGenerator(), its task drives it). Code that runs next to
     *  the node runs on it, such as an RPC endpoint over the node (its protocol thread).
     */
    CORE::PulseGeneratorPtr GetPulseGenerator( void ) const;

    /**
     *  The pulse generator of the node's own, which the objects of the node run on (channels, listeners, connectors):
     *  pulsed only under the node lock (RunThreadCycle()), by the node's task with a thread of its own, else when the
     *  application's pulse generator pulses. Its driver passes on what they ask of it (CDRNNodePulseDriver, CDRNNodeTask).
     */
    CORE::PulseGeneratorPtr GetWorkPulseGenerator( void ) const;

    /** The pulse generator the application receives the events on */
    CORE::PulseGeneratorPtr GetAppPulseGenerator( void ) const;

    bool IsRunningOwnThread( void ) const;

    /**
     *  The interval the node asks its pulse generator for now: CDRNNodeSettings::pulseIntervalMs while it has links or
     *  connectors, CDRNNodeSettings::idlePulseIntervalMs without (an idle node's thread sleeps)
     */
    UInt32 GetPulseIntervalInEffect( void ) const;

    /** The node lock, held by the node's thread while it works */
    MT::CMutex& GetLock( void ) const;

    /**
     *  Whether the calling thread works on the node right now: it pulses the node's pulse generator under the node lock
     *  (the node's own thread in a cycle, or the thread of the application's pulse generator while it pulses the node).
     *  Code of the node that would take the node lock under a lock of its own may only do so then (the node lock is held
     *  already); elsewhere it leaves the work for the node's next cycle.
     */
    bool IsWorkingOnThisThread( void ) const;

    /**
     *  Whether the calling thread is the one that pumps this node: the node has no thread of its own, the calling thread
     *  is the thread that drives the pulse generator of the application (it works the node when that pulses) and it is not
     *  inside work of the node right now (IsWorkingOnThisThread()). Such a thread may not wait for the node as another thread
     *  does, nobody else would work the node meanwhile: it lets the node work itself (PumpUntil()). Where the application's
     *  pulse generator does not know its driving thread (no driver, SetPulseDriverThreadId() not called) no thread is the pump
     */
    bool IsPumpThread( void ) const;

    /**
     *  Lets the node work once on the calling thread, which must be the pump thread of the node (IsPumpThread()): its normal
     *  work on its normal thread, the cycle the application's pulse would have made, and then yields about a millisecond so
     *  that the peer and the sockets get their turn; the yield ends sooner when another thread wakes the node
     *  (WakeOwnThread()). Does nothing for another thread
     */
    void PumpOnce( void );

    /**
     *  Works the node on the calling thread (PumpOnce()) until the condition is met or the time is up, for a thread for
     *  which IsPumpThread() is true. Returns whether the condition is met, which is checked once more at the end. The node
     *  lock is not held while the condition is checked and the calling thread holds no other lock a cycle of the node
     *  may need (the node lock is the first lock). For any other thread it only checks the condition once
     */
    bool PumpUntil( CIDRNWaitCondition& condition, UInt32 timeoutInMs );

    /**
     *  Has the node's own thread (CDRNNodeSettings::ownThread) work now instead of at its next millisecond, for work
     *  that another thread left for the node without taking the node lock. Any thread may call it, the call does not
     *  wait. Without an own thread it only makes the next cycle of an own thread started later begin at once
     */
    void WakeOwnThread( void );

    /** CDRNClock time in microseconds */
    UInt64 GetNodeTime( void ) const;

    const CDRNLinkSettings& GetLinkSettings( void ) const;

    /** Creates a link owned by the node, used by connectors */
    CDRNPeerLinkPtr CreateLink( void );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CDRNNodeTask;
    friend class CDRNApplicationNotifier;
    friend class CDRNSession;
    friend class CDRNRelayChannel;
    friend class CDRNRelayClient;
    friend class CDRNRelayService;
    friend class CDRNReachabilityManager;

    class CInternalObserver : public CORE::CObserver
    {
        public:
        CDRNNode* m_node;
        CInternalObserver( void ) : CORE::CObserver(), m_node( GUCEF_NULL ) {}
        virtual ~CInternalObserver() { SignalUpcomingObserverDestruction(); }
        protected:
        virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;
    };
    friend class CInternalObserver;

    /** Has the node work when the application's pulse generator pulses, without a thread of its own */
    class CAppPulseObserver : public CORE::CObserver
    {
        public:
        CDRNNode* m_node;
        CAppPulseObserver( void ) : CORE::CObserver(), m_node( GUCEF_NULL ) {}
        virtual ~CAppPulseObserver() { SignalUpcomingObserverDestruction(); }
        protected:
        virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;
    };
    friend class CAppPulseObserver;

    typedef GUCEF::vector< CIDRNChannelListenerPtr > TListenerVector;
    typedef GUCEF::vector< CDRNConnectorPtr > TConnectorVector;

    class CHandshakeWindow
    {
        public:
        UInt64 windowStart;
        UInt32 count;
        CHandshakeWindow( void ) : windowStart( 0 ), count( 0 ) {}
    };
    typedef GUCEF::map< CORE::CString, CHandshakeWindow > THandshakeWindowMap;

    CDRNNode( const CDRNNode& src );
    CDRNNode& operator=( const CDRNNode& src );

    void Construct( void );
    void OnInternalNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata );
    void OnPulse( void );
    void OnChannelAccepted( const CIDRNChannelPtr& channel );
    void OnLinkMessage( CDRNPeerLink* link, const CDRNLinkMessage& message );
    void OnUnhandledMessage( const CDRNPeerLink& link, const CDRNLinkMessage& message, const char* why );
    void OnLinkClosed( CDRNPeerLink* link, const CDRNLinkClosedInfo& info );
    void OnRelayBindingChanged( const CDRNEndpoint& endpoint, bool bound, const CORE::CString& reason );
    bool MayAccept( const CIDRNChannelPtr& channel, UInt64 nodeNow );
    bool TakeHandshakeSlot( const CORE::CString& address, UInt64 nodeNow );
    CHandshakeWindow* FindRoomForWindow( THandshakeWindowMap& windows, const CORE::CString& key, UInt64 nodeNow );
    void PurgeHandshakeWindows( UInt64 nodeNow );
    static void PurgeHandshakeWindows( THandshakeWindowMap& windows, UInt64 nodeNow );
    static bool IsCountedAsIPv6( const CDRNEndpoint& remote );
    void ForwardLinkEvent( const CORE::CEvent& nodeEvent, CDRNPeerLink* link, CORE::CICloneable* eventdata );
    /** What a peer is counted by */
    static CORE::CString GetAddressKey( const CDRNEndpoint& remote );
    static bool AreAtSameRelay( const CDRNEndpoint& endpoint, const CDRNEndpoint& other );
    static bool SplitRelayPath( const CDRNEndpoint& endpoint, CORE::CString& realm, CORE::CString& peerId );
    static CORE::CString GetRelayVia( const CDRNEndpoint& endpoint );
    static CORE::CString GetRelayKey( const CDRNEndpoint& endpoint );
    bool HasRelayOnlySession( void ) const;

    /** What the ban list is asked about: the host of the peer itself, never what it is counted by */
    static CORE::CString GetPeerHost( const CDRNEndpoint& remote );

    void UpdateLinkSettings( void );
    /** Makes the plan of the links out of the settings, m_planRefusal says why there is none */
    void UpdateLinkPlan( void );
    /** Under the node lock. False, with the reason logged, when there is no plan; logs the plan the first time */
    bool PrepareLinkPlan( const CORE::CString& action );

    /** UpdateLinkSettings(), and what of the limits of the policy a link has a setting of its own for */
    void RefreshLinkSettings( void );

    CDRNConnectorPtr StartConnector( const CDRNEndpointList& remote, const CDRNAuthSettings& credentials, bool triesAllWays );

    /** The application named the relay of a relay endpoint: it may have the relayToken */
    void AddToldRelay( const CDRNEndpoint& endpoint );

    /**
     *  Finds the relay of an endpoint among those the application named, whatever the realm: at the same address, or with the
     *  same pinned key.
     *  @param relayPolicy  as the application gave it, or that of the endpoint when it gave none
     *  @param relayKey     the same
     */
    bool IsToldRelay( const CDRNEndpoint& endpoint, CORE::CString& relayPolicy, CORE::CString& relayKey ) const;

    /** Whether the link is that of a proven member of a session with an election, and the realm that of its members */
    bool PassesOnFor( const CDRNPeerLink& link, const CORE::CString& realm ) const;

    /** Whether the link was given to a session and the other end did not prove yet that it is the member */
    bool IsUnproven( const CDRNPeerLink& link ) const;
    CDRNConnectorPtr ConnectToService( const CDRNEndpointList& remote, const UInt8* servicePolicyHash );
    bool EnsureStaticKey( void );
    bool StartOwnThread( void );
    bool StopOwnThread( void );
    void RunThreadCycle( void );
    void WaitForThreadWork( UInt32 timeoutInMs );
    void OnOwnThreadStarted( void );
    void OnAppPulse( void );
    void UpdatePulseInterval( bool force );

    /** Mails an event of an object of the node to the application (CDRNApplicationNotifier), the data is copied */
    void PostApplicationEvent( CDRNApplicationNotifier& source, const CORE::CEvent& eventid, CORE::CICloneable* eventData );

    /** Lets go of the undelivered mail of an object of the node that goes */
    void DiscardApplicationEvents( CDRNApplicationNotifier& source );

    protected:

    /** Mail of the objects of the node (PostApplicationEvent()), on the thread of the application's pulse generator */
    virtual void OnPumpedNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventid, CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CDRNNodeSettings m_settings;
    CDRNLinkSettings m_linkSettings;
    CORE::CString m_planDescription;                     /**< CDRNPlanBuilder::DescribePlan() of m_linkSettings.plan */
    CORE::CString m_planRefusal;                         /**< why the settings give no plan, empty when they do */
    bool m_planDirty;                                    /**< the settings changed since the plan was made */
    bool m_planLogged;
    CIDRNAuthenticatorPtr m_authenticator;
    CDRNChannelReaperPtr m_channelReaper;
    CORE::PulseGeneratorPtr m_appPulseGenerator;
    CORE::PulseGeneratorPtr m_pulseGenerator;           /**< the node's own, pulsed only under the node lock */
    CDRNNodePulseDriver* m_nodePulseDriver;              /**< drives m_pulseGenerator through the application's without a thread of its own */
    CDRNNodeTaskPtr m_task;                              /**< used by the thread that starts and stops the node only */
    MT::CTAtomic< UInt32 > m_hasOwnThread;               /**< whether there is an m_task, for the other threads */
    CDRNRelayClient* m_relayClient;
    CDRNRelayService* m_relayService;
    CDRNEndpointList m_advertisedEndpoints;
    CDRNEndpointList m_ownRelays;                        /**< BindAtRelay(), as relay endpoints with peer id 0 */
    CDRNEndpointList m_toldRelays;                       /**< AddToldRelay(), one endpoint for every relay */
    bool m_advertisesRelaysOnly;
    UInt32 m_endpointsVersion;
    CInternalObserver m_observer;
    CAppPulseObserver m_appPulseObserver;
    TListenerVector m_listeners;
    TDRNPeerLinkVector m_links;
    TDRNPeerLinkVector m_closedLinks;
    TConnectorVector m_connectors;
    TSessionVector m_sessions;
    CIDRNAccessPolicy* m_accessPolicy;
    CIDRNAccessPolicy* m_defaultAccessPolicy;
    UInt32 m_nextLinkId;
    bool m_stopping;
    CIDRNBanList* m_banList;
    bool m_haveStaticKey;
    UInt8 m_staticPrivateKey[ DRN_HANDSHAKE_KEY_SIZE ];
    UInt8 m_staticPublicKey[ DRN_HANDSHAKE_KEY_SIZE ];
    THandshakeWindowMap m_handshakeWindows;         /**< addresses of IPv4, and relayed peers */
    THandshakeWindowMap m_handshakeWindows6;        /**< addresses of IPv6, which cannot crowd out those of IPv4 */
    THandshakeWindowMap m_handshakeWindowsWide;     /**< the /48 of addresses of IPv6 */
    UInt64 m_nextWindowPurge;
    UInt32 m_refusedForPolicy;
    UInt32 m_refusedForBan;
    UInt32 m_refusedForPending;
    UInt32 m_refusedForRate;
    UInt32 m_unhandledMessages;
    UInt64 m_lastUnhandledLog;
    mutable MT::CMutex m_nodeLock;
    MT::CSemaphore m_threadWake;                    /**< posted by WakeOwnThread() for the own thread's wait */
    MT::CTAtomic< UInt32 > m_threadWakePending;     /**< a post that the own thread did not take yet */
    MT::CTAtomic< TThreadId > m_workingThreadId;     /**< the thread in RunThreadCycle(), 0 for none */
    GUCEF_SYSTEM_THREAD_ID_CODE( MT::CTAtomic< TSystemThreadId > m_workingSystemThreadId; )   /**< display only, recorded with m_workingThreadId */
    UInt32 m_pulseIntervalInEffectMs;               /**< what the node asked its pulse generator for (UpdatePulseInterval()), under the node lock */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNNODE_H ? */
