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

#ifndef GUCEF_LABLINK_FLEETENROLLMENT_H
#define GUCEF_LABLINK_FLEETENROLLMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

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
    namespace DRNUTILS { class CRemoteServiceHost; class CDeviceRecord; };
    namespace PRODMAN { class CFleetHubServiceHost; };
};

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The hub side of the automatic enrollment of the update service of a machine (PatchEnrollment of gucef.lab 1.3): an
 *  approved machine asks over its link to the lab endpoint and is given a one-time pairing code of the patch endpoint,
 *  bound to it, so nobody enters a code per PC. The trust reasoning is section 8.6 of the design of GUPPatchingService.
 *
 *  - Who: only a token of an approval (not a token of the lab secret, whose machine id the machine chose itself), and
 *    only while the machine is approved in the approvals file at the moment of the answer.
 *  - The code: one pairing window of the patch endpoint, for one pairing, kind and roles of a fleet node, the length of
 *    the setting; one window at a time, so a second machine is told to wait (busy) and a window an operator opened
 *    (--fleet-pair) is never closed. The code is in the answer to the machine and nowhere else: not in the log, not on
 *    disk.
 *  - The name: the window is made for the name the hub has for the machine (its approval), not for a name in the
 *    request. When the window closed, the device that paired through it is bound to the machine if it has that name; a
 *    device with another name is revoked at once.
 *  - The machine: the enrolled device is the machine's; a machine that is not approved any more has its device
 *    revoked (within reconcileIntervalMs), and a new approval starts anew. A new enrollment replaces the device of the
 *    machine that was there (a node that lost its credentials asks again).
 *  - The records (machine id, name, device id, state) are in fleet/enrollments of the state directory.
 *
 *  Threading: Request() runs on the threads of the RPC pool and only queues; everything else, Update() included, on the
 *  thread that drives the pulse generator of the hub (the host of the patch endpoint lives there).
 */
class CFleetEnrollment
{
    public:

    static const char* RecordsFile;                 /**< "fleet/enrollments" in the state directory */
    static const char* StateActive;                 /**< the record of a machine whose device is paired */
    static const char* StatePending;                /**< a code is out for the machine, its device is not known yet */
    static const char* StateMachineRevoked;         /**< the machine is not approved any more; its device is revoked */

    CFleetEnrollment( const SSettings& settings, CStore& store );

    /** Fails the requests that wait */
    ~CFleetEnrollment();

    /**
     *  The call of PatchEnrollment of a machine: refused here (PERMISSION_DENIED) unless its token is one of an approval,
     *  else kept for Update(), which answers it; the answer of a call that was kept is RPC_HANDLER_DEFERRED
     */
    GUCEF::COMCORE::TRpcHandlerResult Request( GUCEF::COMCORE::CRpcServerCall& call, const GUCEF::CORE::CString& peerAddress );

    /** From the main loop: the requests, the window that was open, the approvals against the devices. host and fleet are NULL while the patch endpoint does not run */
    void Update( GUCEF::UInt64 nowInMs, GUCEF::DRNUTILS::CRemoteServiceHost* host, GUCEF::PRODMAN::CFleetHubServiceHost* fleet );

    /** The records as lines "machine id, name, device id, state"; for the tests and the log */
    void GetRecordLines( GUCEF::CORE::CString::StringVector& lines ) const;

    /** Whether a code is out for a machine now */
    bool HasOpenGrant( void ) const;

    /** Requests that wait for Update() */
    GUCEF::UInt32 GetQueuedCount( void ) const;

    private:

    class CRecord
    {
        public:
        GUCEF::CORE::CString machineId;
        GUCEF::CORE::CString name;
        GUCEF::CORE::CString deviceId;
        GUCEF::CORE::CString state;
        GUCEF::UInt64 changedUtcMs;
        CRecord( void ) : machineId(), name(), deviceId(), state(), changedUtcMs( 0 ) {}
    };
    typedef GUCEF::vector< CRecord > TRecordVector;

    class CPending
    {
        public:
        GUCEF::COMCORE::CRpcServerCallPtr call;
        GUCEF::CORE::CString machineId;
        GUCEF::CORE::CString address;
        bool paired;
        GUCEF::CORE::CString fingerprint;
        CPending( void ) : call(), machineId(), address(), paired( false ), fingerprint() {}
    };
    typedef GUCEF::vector< CPending > TPendingVector;

    class CGrant
    {
        public:
        bool active;
        GUCEF::CORE::CString machineId;
        GUCEF::CORE::CString name;
        GUCEF::CORE::CString windowId;
        GUCEF::UInt64 expiresMs;
        GUCEF::CORE::CString::StringSet devicesBefore;
        CGrant( void ) : active( false ), machineId(), name(), windowId(), expiresMs( 0 ), devicesBefore() {}
    };

    CFleetEnrollment( const CFleetEnrollment& src );
    CFleetEnrollment& operator=( const CFleetEnrollment& src );

    void Load( void );
    void Save( void );
    CRecord* FindRecord( const GUCEF::CORE::CString& machineId );
    void RemoveRecord( const GUCEF::CORE::CString& machineId );
    void Answer( CPending& pending, GUCEF::DRNUTILS::CRemoteServiceHost* host, GUCEF::PRODMAN::CFleetHubServiceHost* fleet, GUCEF::UInt64 nowInMs );
    void CompleteGrant( GUCEF::DRNUTILS::CRemoteServiceHost& host, GUCEF::UInt64 nowInMs );
    void Reconcile( GUCEF::DRNUTILS::CRemoteServiceHost& host );
    void RevokeDevice( GUCEF::DRNUTILS::CRemoteServiceHost& host, const GUCEF::CORE::CString& deviceId, const GUCEF::CORE::CString& reason );
    static bool IsOurWindowOpen( const GUCEF::DRNUTILS::CRemoteServiceHost& host, const CGrant& grant );

    SSettings m_settings;
    CStore& m_store;
    mutable GUCEF::MT::CMutex m_lock;           /**< the queue */
    TPendingVector m_queue;
    TRecordVector m_records;
    CGrant m_grant;
    bool m_loaded;
    GUCEF::UInt64 m_nextReconcileInMs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LABLINK_FLEETENROLLMENT_H ? */
