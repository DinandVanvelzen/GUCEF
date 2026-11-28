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

#ifndef GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H
#define GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#include "gucefDRNUTILS_CRemoteServiceHost.h"
#define GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#endif /* GUCEF_DRNUTILS_CREMOTESERVICEHOST_H ? */

#ifndef GUCEF_DRNUTILS_CPAIRINGWINDOWREQUEST_H
#include "gucefDRNUTILS_CPairingWindowRequest.h"
#define GUCEF_DRNUTILS_CPAIRINGWINDOWREQUEST_H
#endif /* GUCEF_DRNUTILS_CPAIRINGWINDOWREQUEST_H ? */

#ifndef GUCEF_PRODMAN_CIFLEETACCESSPOLICY_H
#include "gucefPRODMAN_CIFleetAccessPolicy.h"
#define GUCEF_PRODMAN_CIFLEETACCESSPOLICY_H
#endif /* GUCEF_PRODMAN_CIFLEETACCESSPOLICY_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCOORDINATOR_H
#include "gucefPRODMAN_CFleetCoordinator.h"
#define GUCEF_PRODMAN_CFLEETCOORDINATOR_H
#endif /* GUCEF_PRODMAN_CFLEETCOORDINATOR_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBSERVICE_H
#include "gucefPRODMAN_CFleetHubService.h"
#define GUCEF_PRODMAN_CFLEETHUBSERVICE_H
#endif /* GUCEF_PRODMAN_CFLEETHUBSERVICE_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBDISPATCHER_H
#include "gucefPRODMAN_CFleetHubDispatcher.h"
#define GUCEF_PRODMAN_CFLEETHUBDISPATCHER_H
#endif /* GUCEF_PRODMAN_CFLEETHUBDISPATCHER_H ? */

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
 *  The hub side of force push on a remote service host of gucefDRNUTILS: what a hub (gucefLabLink in the cluster role,
 *  a test) puts beside its fleet coordinator to serve the nodes that paired with the host (CFleetHubLink on the node).
 *
 *  - The access rule for the methods of gucef.patch.Fleet (pattern "gucef.patch.Fleet/" plus a star) for the node roles (default "fleet-node", CFleetHubLink::FleetNodeRole): a
 *    paired device with one of them may call the Fleet service; the registry of the host decides at every call.
 *  - CFleetHubService registered on the RPC host of the host, and a CFleetHubDispatcher over that RPC host, made at
 *    every start of the host (CRemoteServiceHost::RpcHostStartedEvent) and let go of before it stops
 *    (RpcHostStoppingEvent), so a restart of the host needs nothing of the application.
 *  - The access policy of both (CIFleetAccessPolicy), over the registry of the host: the principal "drn:<deviceId>" of
 *    a session is the machine <deviceId>; it is approved while the device is ACTIVE in the registry with a node role,
 *    so a revocation or a role taken away applies at the next call (and the link of a revoked device is closed by the
 *    host as well). The node announces its device id as its machine id, so orders address the paired device.
 *  - MakePairingWindowRequest(): the window an operator opens for a node to pair (kind "fleet-node", the node roles).
 *
 *  Pump( nowUtcMs ) from the application's pulse drives the dispatcher (and through it the coordinator), as
 *  CFleetHubDispatcher::Pump() describes; the application holds the coordinator lock for its own use of the
 *  coordinator (orders, status). Threading: Attach(), Detach() and Pump() on the thread that drives the host's pulse
 *  generator (the host's events arrive there); the policy is called from RPC handler threads too.
 *  Neither the host, nor the coordinator, nor its lock is owned; all outlive this object.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CFleetHubServiceHost : public CORE::CObserver ,
                                                      public CIFleetAccessPolicy
{
    public:

    static const char* NodeDeviceKind;      /**< "fleet-node" */

    /** The times of the dispatcher, applied to every dispatcher made */
    struct GUCEF_PRODMAN_PUBLIC_CPP SDispatcherTimes
    {
        UInt32 callTimeoutMs;
        UInt32 busyRetryMs;
        UInt32 parkTimeoutMs;
        UInt32 bindWaitMs;

        SDispatcherTimes( void );
    };

    CFleetHubServiceHost( DRNUTILS::CRemoteServiceHost& host    ,
                          CFleetCoordinator& coordinator        ,
                          MT::CMutex& coordinatorLock           );

    virtual ~CFleetHubServiceHost();

    /** The roles that make a device a node of the fleet; before Attach(). Default { "fleet-node" } */
    void SetNodeRoles( const CORE::CString::StringSet& roles );
    const CORE::CString::StringSet& GetNodeRoles( void ) const;

    void SetDispatcherTimes( const SDispatcherTimes& times );

    /** What the hub service tells nodes as their poll interval, applied now and to every start; 0 lets the nodes keep theirs */
    void SetPollIntervalSecs( UInt32 pollIntervalSecs );

    /** Follows the host and, when it runs, serves the fleet now. False with the reason when the contract cannot be built */
    bool Attach( CORE::CString& error );

    /** Stops serving the fleet on the host: the dispatcher goes, the Fleet service is unregistered */
    void Detach( void );

    /** See the class description; nothing while the host does not run */
    void Pump( UInt64 nowUtcMs );

    /** Whether the Fleet service is served and the dispatcher follows the sessions now */
    bool IsServing( void ) const;

    /** The window for nodes to pair through: kind "fleet-node", the node roles, no confirmation, 'seconds' long (0: the host's default) */
    DRNUTILS::CPairingWindowRequest MakePairingWindowRequest( UInt32 seconds = 0, UInt32 count = 1 ) const;

    CFleetHubService& GetHubService( void );
    /** The dispatcher while serving, GUCEF_NULL otherwise */
    CFleetHubDispatcher* GetDispatcher( void ) const;
    DRNUTILS::CRemoteServiceHost& GetHost( void ) const;

    // CIFleetAccessPolicy
    virtual bool GetVerifiedMachineId( const COMCORE::CRpcPrincipal& principal, CORE::CString& machineId ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsApprovedMachine( const COMCORE::CRpcPrincipal& principal, const CORE::CString& machineId ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool Serve( void );
    void StopServing( void );
    CORE::CString GetRoleList( void ) const;

    CFleetHubServiceHost( const CFleetHubServiceHost& src );                /**< not implemented */
    CFleetHubServiceHost& operator=( const CFleetHubServiceHost& src );     /**< not implemented */

    DRNUTILS::CRemoteServiceHost& m_host;
    CFleetCoordinator& m_coordinator;
    MT::CMutex& m_coordinatorLock;
    COMCORE::CRpcContractPtr m_contract;
    CFleetHubService m_hubService;
    CFleetHubDispatcher* m_dispatcher;
    SDispatcherTimes m_times;
    CORE::CString::StringSet m_nodeRoles;
    bool m_attached;
    bool m_registered;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H ? */
