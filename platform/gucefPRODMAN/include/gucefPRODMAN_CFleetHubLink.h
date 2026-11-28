/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CFLEETHUBLINK_H
#define GUCEF_PRODMAN_CFLEETHUBLINK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_AUTH_ICREDENTIALSTORE_H
#include "gucefAUTH_ICredentialStore.h"
#define GUCEF_AUTH_ICREDENTIALSTORE_H
#endif /* GUCEF_AUTH_ICREDENTIALSTORE_H ? */

#ifndef GUCEF_DRNUTILS_CDEVICECREDENTIALS_H
#include "gucefDRNUTILS_CDeviceCredentials.h"
#define GUCEF_DRNUTILS_CDEVICECREDENTIALS_H
#endif /* GUCEF_DRNUTILS_CDEVICECREDENTIALS_H ? */

#ifndef GUCEF_DRNUTILS_CDEVICEPAIRINGCLIENT_H
#include "gucefDRNUTILS_CDevicePairingClient.h"
#define GUCEF_DRNUTILS_CDEVICEPAIRINGCLIENT_H
#endif /* GUCEF_DRNUTILS_CDEVICEPAIRINGCLIENT_H ? */

#ifndef GUCEF_DRNUTILS_CREMOTESERVICECONNECTION_H
#include "gucefDRNUTILS_CRemoteServiceConnection.h"
#define GUCEF_DRNUTILS_CREMOTESERVICECONNECTION_H
#endif /* GUCEF_DRNUTILS_CREMOTESERVICECONNECTION_H ? */

#ifndef GUCEF_PRODMAN_CIFLEETHUBVERIFIER_H
#include "gucefPRODMAN_CIFleetHubVerifier.h"
#define GUCEF_PRODMAN_CIFLEETHUBVERIFIER_H
#endif /* GUCEF_PRODMAN_CIFLEETHUBVERIFIER_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODELINK_H
#include "gucefPRODMAN_CFleetNodeLink.h"
#define GUCEF_PRODMAN_CFLEETNODELINK_H
#endif /* GUCEF_PRODMAN_CFLEETNODELINK_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODESERVICE_H
#include "gucefPRODMAN_CFleetNodeService.h"
#define GUCEF_PRODMAN_CFLEETNODESERVICE_H
#endif /* GUCEF_PRODMAN_CFLEETNODESERVICE_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#include "gucefPRODMAN_CUpdateCoordinator.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATOR_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H
#include "gucefPRODMAN_CUpdateCoordinatorFleetHandler.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#include "gucefPRODMAN_CUpdateServiceSettings.h"
#define GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The node side of the link to a fleet hub (GUPPatchingService design 8.5 and 8.6), for any product updater built on
 *  an update coordinator. The hub is a remote service host of gucefDRNUTILS (DRNUTILS::CRemoteServiceHost) that hosts
 *  gucef.patch.Fleet; the node pairs with it once and from then on keeps one session to it, which carries both
 *  directions: the node calls Fleet (announce, reports, the pull path) and offers gucef.patch.Node for the hub to push
 *  commands over.
 *
 *  - Pairing, once: Pair() with the one-time code of a pairing window of the hub (DRNUTILS::CDevicePairingClient). The
 *    device credentials (device id and key, token, the pinned static key of the hub, the hub's endpoints and security
 *    policy) go into the credential store under the slot of the settings. The code is a secret: never logged.
 *  - The link: a DRNUTILS::CRemoteServiceConnection with the credentials, the node service (CFleetNodeService, with
 *    this link as its hub verifier: only the hub whose key was pinned at pairing may push) registered on it before it
 *    connects, and a CFleetNodeLink on its control channel for Announce, ReportStatus and GetPendingOrders. Both are
 *    plugged into the CUpdateCoordinatorFleetHandler given, which carries the orders out on the coordinator. The node
 *    announces itself with the device id of the pairing as its machine id (what the hub verifies: the subject
 *    "drn:<deviceId>" of its session) and the fleet targets of the coordinator.
 *  - Self-healing: a lost link is reconnected with the jittered backoff of the settings, and the node announces itself
 *    again after every reconnect (the node link does at every new session); a hub that is away at the start is
 *    reached once it comes. With discovery "mdns" the paired hub is also looked for on the local network (its
 *    announcement with the pinned key and its service id), in the background, while it is not reached. A hub that
 *    refuses the device for good (revoked, banned, another key) ends the connection: the link logs it and tries again
 *    only after refusedRetryMs. A hub without fleet support (gucef.patch not offered) is no fault either: the node link
 *    waits unsupportedRetryMs before it tries again. A node that is not paired checks the credential store now and
 *    then, so a pairing made while the service runs is taken without a restart. None of this stops the coordinator:
 *    the targets keep updating by their own schedules whatever the link does.
 *
 *  - Extensions over the same session: whatever else works over the session of the link (a share of the hub mounted
 *    with DRNUTILS::CRemoteShareMount, see CFleetHubShareMounts) binds to the connection of the link instead of making
 *    a connection of its own, which the hub would count as a second session of the device. The connection object
 *    is made anew after a refusal or a change of endpoints (its own reconnects keep it), so the link tells when:
 *    ConnectionStartedEvent once a connection is made and started (GetConnection() is it), ConnectionEndingEvent
 *    right before a connection is closed and destroyed (GetConnection() is still it): an observer lets go of it then.
 *
 *  Threading: Start(), Stop() and Update() run on the thread that drives the pulse generator given (the connection
 *  lives on it), and so do the events; the getters may be called from any thread. IsExpectedHub() is called on the
 *  RPC handler thread. The coordinator, the handler and the credential store are not owned and outlive the link.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetHubLink : public CORE::CNotifier     ,
                                               public CIFleetHubVerifier
{
    public:

    static const CORE::CEvent ConnectionStartedEvent;   /**< no data: a connection to the hub is made and started; GetConnection() is it */
    static const CORE::CEvent ConnectionEndingEvent;    /**< no data: the connection GetConnection() gives is closed and destroyed right after the event */

    static void RegisterEvents( void );

    static const char* FleetNodeRole;                   /**< "fleet-node": the role a hub gives the devices of its fleet (its access rule for gucef.patch.Fleet) */
    static const char* ClientKind;                      /**< "fleet-node": the client kind of the session */
    static const UInt32 CredentialsCheckIntervalMs = 10000;
    static const UInt32 DefaultPairingTimeoutMs = 20000;

    enum ELinkState
    {
        LINKSTATE_STOPPED = 0,      /**< not started, or stopped */
        LINKSTATE_UNPAIRED,         /**< no usable credentials in the store: Pair() first */
        LINKSTATE_DISCOVERING,      /**< no endpoint of the hub known yet: looking on the local network */
        LINKSTATE_CONNECTING,       /**< the first link and the session to the hub are being made */
        LINKSTATE_ANNOUNCING,       /**< connected: gucef.patch is being bound, the node announces itself */
        LINKSTATE_LINKED,           /**< the hub took the announcement: reports, polls and pushed commands go */
        LINKSTATE_RECONNECTING,     /**< the link was lost or the hub is not there: attempts with backoff */
        LINKSTATE_UNSUPPORTED,      /**< connected to a hub without fleet support: tried again after unsupportedRetryMs */
        LINKSTATE_REFUSED           /**< the hub refused the device for good: tried again after refusedRetryMs */
    };
    typedef enum ELinkState TLinkState;

    /** "stopped", "unpaired", "discovering", "connecting", "announcing", "linked", "reconnecting", "unsupported", "refused" */
    static const char* LinkStateToString( TLinkState state );

    /** What a pairing needs besides the settings */
    struct GUCEF_PRODMAN_PUBLIC_CPP SPairRequest
    {
        CORE::CString hub;              /**< "host:port" of the hub's pairing listener; empty or "discover": looked for on the local network */
        CORE::CString code;             /**< the one-time code as typed (K7QM-3XRD-9HTV-W2PA); a secret, never logged */
        CORE::CString deviceName;       /**< empty: the name of the settings, else the host name */
        CORE::CString platform;
        CORE::CString appVersion;
        UInt32 connectTimeoutMs;        /**< default DefaultPairingTimeoutMs */
        UInt32 confirmationTimeoutMs;   /**< the wait for the hub owner's confirmation, when the window asks for it; default 300000 */

        SPairRequest( void );
    };

    CFleetHubLink( const CORE::PulseGeneratorPtr& pulseGenerator   ,
                   CUpdateCoordinator& coordinator                 ,
                   CUpdateCoordinatorFleetHandler& handler         );

    virtual ~CFleetHubLink();

    /** The settings of the section Hub; before Start(). False with the reason when they are not valid */
    bool SetSettings( const CUpdateServiceSettings::SHub& settings, CORE::CString& error );
    const CUpdateServiceSettings::SHub& GetSettings( void ) const;

    /** Where the device credentials are; not owned. Before Start() */
    void SetCredentialStore( AUTH::ICredentialStore* store );

    /**
     *  What the node announces besides its machine id and targets; the name defaults as the settings say. The operating
     *  system and the architecture default to CORE::GetPlatformName() and CORE::GetArchitectureName(). Before Start()
     */
    void SetNodeIdentity( const CORE::CString& os, const CORE::CString& arch, const CORE::CString::StringVector& capabilities );
    void SetAgentVersion( const CORE::CString& agentVersion );

    /**
     *  A link that only carries the shares of the hub (CFleetHubShareMounts), for a program that runs for a moment, such
     *  as a one-shot verb of the updater: the connection is made as usual, but the node service is not offered, the node
     *  does not announce itself, poll or report, and the handler is not plugged in. The hub takes no command to such a
     *  session and shows the node as it was. LINKSTATE_LINKED then means that the session to the hub is up. Before Start()
     */
    void SetShareOnly( bool shareOnly );
    bool IsShareOnly( void ) const;

    /** How often a node that is not paired looks in the credential store again; default CredentialsCheckIntervalMs */
    void SetCredentialsCheckIntervalMs( UInt32 intervalMs );

    /**
     *  Plugs the node link into the handler, reads the credentials and starts connecting when the node is paired. False
     *  only when the link cannot work at all (no credential store, the contract cannot be built); not being paired or a
     *  hub that is away is not a reason to fail
     */
    bool Start( CORE::CString& error );

    /** Ends the session to the hub (Goodbye) and unplugs the node link; blocking for at most timeoutMs */
    void Stop( UInt32 timeoutMs = 2000 );

    /** From the application's pulse, after the coordinator's and the handler's Update(); nowMs is a monotonic clock */
    void Update( UInt64 nowMs );

    TLinkState GetState( void ) const;
    CORE::CString GetLastError( void ) const;
    bool IsRunning( void ) const;
    bool IsPaired( void ) const;
    /** The device id of the pairing, the machine id the node announces; empty when not paired */
    CORE::CString GetDeviceId( void ) const;
    /** The static key of the hub pinned at pairing, 64 hex digits; empty when not paired */
    CORE::CString GetHubKeyHex( void ) const;
    /** How many connections were started: the first and one per attempt after a refusal (not the reconnects of one connection) */
    UInt32 GetConnectionStartCount( void ) const;
    /** How many times the hub refused the device for good */
    UInt32 GetRefusalCount( void ) const;
    /** Reconnect attempts of the current connection */
    UInt32 GetReconnectAttemptCount( void ) const;

    /** For a status page: enabled, state, paired, deviceId, hubKeyFingerprint, lastError, nodeLink (its state and outcome) */
    void GetStatus( CORE::CDataNode& status ) const;

    CFleetNodeLink& GetNodeLink( void );
    const CFleetNodeService& GetNodeService( void ) const;
    /** The connection while there is one (tests, telemetry); valid until the next Update() or Stop() */
    DRNUTILS::CRemoteServiceConnection* GetConnection( void ) const;

    /** CIFleetHubVerifier: the principal is authenticated by the pinned key and its key is the one of the pairing */
    virtual bool IsExpectedHub( const COMCORE::CRpcPrincipal& principal ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Pairs the node with a hub (see the class description) and keeps the credentials in the store under the slot of
     *  the settings, replacing what was there. With a key in the settings the hub must prove that key, else nothing is
     *  kept. Blocking for at most the timeouts of the request; runs a pulse generator of its own. False with the reason;
     *  'failure' (may be GUCEF_NULL) receives which kind
     */
    static bool Pair( const CUpdateServiceSettings::SHub& settings                      ,
                      AUTH::ICredentialStore& store                                     ,
                      const SPairRequest& request                                       ,
                      DRNUTILS::CDeviceCredentials& credentials                         ,
                      CORE::CString& error                                              ,
                      DRNUTILS::CDevicePairingClient::TPairingFailure* failure = GUCEF_NULL );

    /**
     *  The credentials of the store for the settings: false when there are none, they are not complete, or they pin
     *  another key than the settings name (the reason says which)
     */
    static bool LoadCredentials( const CUpdateServiceSettings::SHub& settings  ,
                                 AUTH::ICredentialStore& store                 ,
                                 DRNUTILS::CDeviceCredentials& credentials     ,
                                 CORE::CString& error                          );

    /** The name the node announces and pairs with: the setting, else the host name; empty when neither is known */
    static CORE::CString GetDefaultNodeName( const CUpdateServiceSettings::SHub& settings );

    private:

    void SetState( TLinkState state, const CORE::CString& why );
    void SetError( const CORE::CString& error );
    bool TryLoadCredentials( void );
    void BeginConnect( UInt64 nowMs );
    void EndConnection( bool goodbye, UInt32 timeoutMs );
    void StartDiscovery( UInt64 nowMs );
    void CollectDiscovery( UInt64 nowMs );
    void UpdateConnection( UInt64 nowMs );
    void DeriveState( void );
    DRNUTILS::CDeviceCredentials MakeConnectCredentials( CORE::CString& hostOverride ) const;
    DRNUTILS::CRemoteServiceConnectionSettings MakeConnectionSettings( void ) const;

    CFleetHubLink( const CFleetHubLink& src );              /**< not implemented */
    CFleetHubLink& operator=( const CFleetHubLink& src );   /**< not implemented */

    CORE::PulseGeneratorPtr m_pulse;
    CUpdateCoordinator& m_coordinator;
    CUpdateCoordinatorFleetHandler& m_handler;
    CUpdateServiceSettings::SHub m_settings;
    AUTH::ICredentialStore* m_store;
    CFleetNodeLink m_nodeLink;
    CFleetNodeService m_nodeService;
    COMCORE::CRpcContractPtr m_contract;
    DRNUTILS::CRemoteServiceConnection* m_connection;
    DRNUTILS::CDeviceCredentials m_credentials;     /**< as read from the store; holds secrets, never logged */
    CORE::CString m_os;
    CORE::CString m_arch;
    CORE::CString::StringVector m_capabilities;
    CORE::CString m_agentVersion;
    CORE::CString::StringVector m_foundEndpoints;   /**< endpoints of the hub found on the local network */
    CORE::CFutureResult m_discovery;
    bool m_discovering;
    UInt64 m_lastDiscoveryMs;
    bool m_running;
    bool m_shareOnly;
    bool m_paired;
    UInt64 m_nextCredentialsCheckMs;
    UInt32 m_credentialsCheckIntervalMs;
    UInt64 m_nextAttemptMs;
    bool m_waitForAttempt;                          /**< no connection: the next one starts at m_nextAttemptMs */

    mutable MT::CMutex m_lock;                      /**< a leaf: what the getters and IsExpectedHub() read */
    TLinkState m_state;
    CORE::CString m_lastError;
    CORE::CString m_deviceId;
    CORE::CString m_hubKeyHex;
    UInt32 m_connectionStarts;
    UInt32 m_refusals;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETHUBLINK_H ? */
