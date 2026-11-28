/*
 *  gucefLabLink: links the machines of a home network to its k3s cluster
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

#ifndef GUCEF_LABLINK_FLEETHUB_H
#define GUCEF_LABLINK_FLEETHUB_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_PRODMAN_FLEETTYPES_H
#include "gucefPRODMAN_FleetTypes.h"
#define GUCEF_PRODMAN_FLEETTYPES_H
#endif /* GUCEF_PRODMAN_FLEETTYPES_H ? */

#ifndef GUCEF_PRODMAN_CFLEETORDER_H
#include "gucefPRODMAN_CFleetOrder.h"
#define GUCEF_PRODMAN_CFLEETORDER_H
#endif /* GUCEF_PRODMAN_CFLEETORDER_H ? */

#ifndef GUCEF_PRODMAN_CFLEETORDERSTATE_H
#include "gucefPRODMAN_CFleetOrderState.h"
#define GUCEF_PRODMAN_CFLEETORDERSTATE_H
#endif /* GUCEF_PRODMAN_CFLEETORDERSTATE_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODEINFO_H
#include "gucefPRODMAN_CFleetNodeInfo.h"
#define GUCEF_PRODMAN_CFLEETNODEINFO_H
#endif /* GUCEF_PRODMAN_CFLEETNODEINFO_H ? */

#ifndef GUCEF_COMCORE_CRPCSERVERCALL_H
#include "gucefCOMCORE_CRpcServerCall.h"
#define GUCEF_COMCORE_CRPCSERVERCALL_H
#endif /* GUCEF_COMCORE_CRPCSERVERCALL_H ? */

#include "gucefLabLink_Settings.h"
#include "gucefLabLink_Store.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
    namespace AUTH { class CFileCredentialStore; };
    namespace DRNUTILS { class CRemoteServiceHost; };
    namespace PRODMAN { class CFleetCoordinator; class CFleetHubServiceHost; class CReleaseShareDecision; class CReleaseShareProvider; };
};

namespace GUCEFLabLink {

class CNodeRegistry;
class CFleetEnrollment;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The patch endpoint of the hub: glue that puts the fleet kit of gucefPRODMAN on a remote service host of
 *  gucefDRNUTILS beside the lab endpoint, with the state of the hub. No update logic is here: the orders, the waves and
 *  the states of the nodes are CFleetCoordinator's, the protocol is CFleetHubServiceHost's.
 *
 *  - The host: session listener on the patch port, pairing listener on the pairing port (only while a window is
 *    open), DRN service "gucef.patch", session "gucef-lab", the announcement "_gucef-patch._tcp" on the local network
 *    (CServiceAdvertiser of the host: the service id and the key fingerprint the nodes look for). Its keys are kept
 *    in a credential store in fleet/keys and its device registry and bans in fleet/devices, so a restarted hub is
 *    the same hub to its nodes and knows the devices that paired.
 *  - The fleet: CFleetHubServiceHost over the host and a CFleetCoordinator; devices with the role "fleet-node" may
 *    call gucef.patch.Fleet. The state of the coordinator (nodes and orders) is written to fleet/orders.json through
 *    the VFS whenever it changed, at most once per saveIntervalMs, and restored at Start().
 *  - The repository: the directory --patch-repository, shared read only as "releases" for the role "fleet-node"
 *    (PRODMAN::CReleaseShareProvider, PRODMAN::CReleaseShareDecision); nodes mount it with vfspluginDRN.
 *  - The operator: the commands of the command line (CFleetCommands) reach it as requests (CFleetRequests) that
 *    Update() carries out with HandleRequest().
 *
 *  Threading: Start(), Stop(), Update() and HandleRequest() on the thread that drives the pulse generator given (the
 *  main loop of the program); the getters lock the coordinator and may be called from any thread.
 */
class CFleetHub
{
    public:

    static const char* ShareName;               /**< "releases": the share of the repository */
    static const char* ShareMountName;          /**< the name of the VFS mount of the shared repository */
    static const char* ShareMountPoint;         /**< its mount point */
    static const char* OrdersFile;              /**< "orders.json" in fleet/ of the state directory */

    CFleetHub( const SSettings& settings, CStore& store, const GUCEF::CORE::PulseGeneratorPtr& pulseGenerator );

    ~CFleetHub();

    /** Keys, registry, orders, the host and its listeners, the share. False with the reason; Update() tries again later */
    bool Start( GUCEF::CORE::CString& problem );

    /** Writes the orders and ends the host */
    void Stop( void );

    /** From the main loop: the fleet, the requests of the command line, the writing of the orders, a start that failed */
    void Update( void );

    bool IsRunning( void ) const;

    GUCEF::UInt16 GetSessionPort( void ) const;
    GUCEF::UInt16 GetPairingPort( void ) const;

    /** The static public key of the host, 64 hex digits, and its fingerprint; empty while it does not run */
    GUCEF::CORE::CString GetKeyHex( void ) const;
    GUCEF::CORE::CString GetKeyFingerprint( void ) const;

    /**
     *  The machines that report to the lab (not owned; outlives the hub): a node of the fleet whose name is the name of a
     *  machine in it is that machine, and the fleet document says which ("labMachineId"), so the node lists of the lab
     *  and of the fleet are one list. Before Update(); NULL for none
     */
    void SetMachineNames( const CNodeRegistry* registry );

    /** Whether the repository is shared now */
    bool IsRepositoryShared( void ) const;

    /** Reads of the share the hub allowed, and digests of files it told from their names, since the share was made */
    void GetShareCounters( GUCEF::UInt64& reads, GUCEF::UInt64& knownDigests ) const;

    /** Carries out a request of the command line (see CFleetRequests); the answer always has "ok" */
    void HandleRequest( const GUCEF::CORE::CDataNode& request, GUCEF::CORE::CDataNode& answer );

    /**
     *  The fleet as the hub shows it: { "hub", "hubTimeUtcMs", "served", "sessionPort", "pairingPort",
     *  "keyFingerprint", "repositoryShared", "nodes": [ a node: the paired device ("deviceId", "deviceName", "status",
     *  "roles", "pairedUtcMs", "lastSeenUtcMs", "lastAddress") with what it announced ("announced", "name", "os",
     *  "arch", "capabilities", "connected", "paired", "labMachineId" (the machine of the lab with the name of the node, empty
     *  for none), "targets": [ { "product", "channel", "installedSequence",
     *  "installedVersion", "forcePush" } ]) and its state in every order that addresses it ("orders": [ { "orderId",
     *  "state", "detail", "wave" } ]) ], "orders": [ the state of every order ] }
     */
    void GetFleetDocument( GUCEF::CORE::CDataNode& fleet ) const;

    /** The same as JSON text; false without the JSON codec */
    bool GetFleetJson( GUCEF::CORE::CString& json ) const;

    // the coordinator, under its lock

    GUCEF::PRODMAN::TFleetAddOrderResult AddOrder( const GUCEF::PRODMAN::CFleetOrder& order, GUCEF::CORE::CString& reason );
    bool GetOrderState( const GUCEF::CORE::CString& orderId, GUCEF::PRODMAN::CFleetOrderState& state ) const;
    bool GetNodeInfo( const GUCEF::CORE::CString& machineId, GUCEF::PRODMAN::CFleetNodeInfo& node ) const;

    /**
     *  PatchEnrollment of the lab endpoint: an approved machine asks for the one-time code with which the update service of
     *  its machine pairs with this endpoint (CFleetEnrollment). Answered from Update(); RPC_HANDLER_DEFERRED, or the call
     *  is failed here. Callable from the threads of the RPC pool
     */
    GUCEF::COMCORE::TRpcHandlerResult Enroll( GUCEF::COMCORE::CRpcServerCall& call, const GUCEF::CORE::CString& peerAddress );

    /** The enrollment of the machines; NULL when switched off (--no-enroll); for the tests */
    CFleetEnrollment* GetEnrollment( void ) const;

    /** The host while the hub runs, else NULL; for the tests */
    GUCEF::DRNUTILS::CRemoteServiceHost* GetHost( void ) const;

    /**
     *  An order from an order document of the operator: the fields of CFleetOrder::Deserialize(), where "version" is
     *  1 when it is missing, "createdUtcMs" is now, "orderId" is made when it is missing ("order-<UTC ms>") and
     *  "deadlineMinutes" gives "deadlineUtcMs" from now. False with the reason when it cannot be read or is not valid
     */
    static bool OrderFromDocument( const GUCEF::CORE::CDataNode& document, GUCEF::UInt64 nowUtcMs, GUCEF::PRODMAN::CFleetOrder& order,
                                   GUCEF::CORE::CString& reason );

    private:

    CFleetHub( const CFleetHub& src );
    CFleetHub& operator=( const CFleetHub& src );

    bool MountStateDir( GUCEF::CORE::CString& problem );
    bool LoadOrders( GUCEF::CORE::CString& problem );
    void SaveOrders( bool force );
    bool ShareRepository( GUCEF::CORE::CString& problem );
    void HandleRequests( void );
    void Release( void );

    void OpenPairing( const GUCEF::CORE::CDataNode& request, GUCEF::CORE::CDataNode& answer );
    void ListDevices( GUCEF::CORE::CDataNode& answer );
    void Revoke( const GUCEF::CORE::CString& who, GUCEF::CORE::CDataNode& answer );
    void TakeOrder( const GUCEF::CORE::CDataNode& request, bool dryRun, GUCEF::CORE::CDataNode& answer );
    void OrderStatus( const GUCEF::CORE::CString& orderId, GUCEF::CORE::CDataNode& answer );
    void ControlOrder( const GUCEF::CORE::CString& command, const GUCEF::CORE::CString& orderId, GUCEF::CORE::CDataNode& answer );

    SSettings m_settings;
    CStore& m_store;
    GUCEF::CORE::PulseGeneratorPtr m_pulse;
    GUCEF::AUTH::CFileCredentialStore* m_keys;
    GUCEF::DRNUTILS::CRemoteServiceHost* m_host;
    GUCEF::PRODMAN::CFleetCoordinator* m_coordinator;
    const CNodeRegistry* m_machineNames;
    CFleetEnrollment* m_enrollment;             /**< NULL with --no-enroll */
    mutable GUCEF::MT::CMutex m_coordinatorLock;
    GUCEF::PRODMAN::CFleetHubServiceHost* m_fleet;
    GUCEF::PRODMAN::CReleaseShareDecision* m_shareDecision;
    GUCEF::PRODMAN::CReleaseShareProvider* m_shareProvider;     /**< owned by the share registration of the host; for its counters */
    GUCEF::CORE::CString m_stateMountName;
    GUCEF::CORE::CString m_stateMountPoint;
    GUCEF::CORE::CString m_savedOrders;         /**< the JSON last written, so an unchanged state is not written again */
    bool m_running;
    bool m_shared;
    bool m_shareMounted;                        /**< the repository is mounted in the VFS at ShareMountPoint */
    GUCEF::UInt64 m_nextRequestsMs;
    GUCEF::UInt64 m_nextSaveMs;
    GUCEF::UInt64 m_nextStartMs;
    GUCEF::UInt64 m_nextSweepMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LABLINK_FLEETHUB_H ? */
