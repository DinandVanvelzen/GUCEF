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

#ifndef GUCEF_LABLINK_PATCHENROLLER_H
#define GUCEF_LABLINK_PATCHENROLLER_H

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

#include "gucefLabLink_EnrollSettings.h"
#include "gucefLabLink_EnrollGrant.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFLabLink {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The machine side of the automatic enrollment of the update service (see CFleetEnrollment for the hub side): it runs
 *  the programs of the update service on this machine, as tasks of a thread pool of the task manager so that the main
 *  loop never waits for them, and keeps the time of the next look.
 *
 *  - status: `GUPPatchingService status` tells whether the service holds credentials of a hub and of which hub key.
 *  - pair: `GUPPatchingService pair` with the code the hub gave, the name the hub has for this machine, the key of the
 *    hub and its session address. The code goes to the program in its environment, never on its command line, which
 *    every user of the machine could read. The program, and not this one, owns the credential store and the settings
 *    file of the service: lablink does not link the service and does not touch its files. When the pairing worked the
 *    program has enabled the section Hub of the settings with the address and the key.
 *
 *  Not thread safe: one thread (the main loop) drives it; only the job runs on the pool.
 */
class CPatchEnroller
{
    public:

    enum EPhase
    {
        PHASE_IDLE = 0  ,
        PHASE_STATUS    ,       /**< the program status runs */
        PHASE_PAIR      ,       /**< the program pair runs */
        PHASE_RESTART           /**< the service is restarted after a pairing */
    };
    typedef enum EPhase TPhase;

    static const char* ThreadPoolName;              /**< "gucefLabLink.enroll" */
    static const char* CodeEnvironmentVariable;     /**< the variable the code is given to the program in */

    CPatchEnroller( const CEnrollSettings& settings );

    /** Waits (bounded) for a job that runs */
    ~CPatchEnroller();

    /** Whether the update service is installed on this machine: its program and its settings file are there; the reason otherwise */
    bool IsServiceInstalled( GUCEF::CORE::CString& reason ) const;

    /** Collects the job that ended, if any, and moves to the next phase */
    void Poll( GUCEF::UInt64 nowInMs );

    TPhase GetPhase( void ) const;

    /** Idle, and the wait since the last look is over */
    bool IsDue( GUCEF::UInt64 nowInMs ) const;

    /** Starts `status` as a task of the pool; false with the reason when it cannot be queued */
    bool StartStatus( GUCEF::UInt64 nowInMs );

    /** `status` has answered since the last Forget(): IsPaired() and GetHubFingerprint() are valid */
    bool HasStatus( void ) const;
    bool IsPaired( void ) const;
    const GUCEF::CORE::CString& GetHubFingerprint( void ) const;

    /** What the hub gave, to the update service as a task of the pool. hubHost: the address this machine reached the hub at */
    bool StartPair( const CEnrollGrant& grant, const GUCEF::CORE::CString& hubHost, GUCEF::UInt64 nowInMs );

    /** Restarts the update service (it reads the section Hub of its settings at its start): as a task of the pool; false when not configured */
    bool StartRestart( GUCEF::UInt64 nowInMs );

    /** A restart ended: true once, with how it went */
    bool TakeRestartResult( bool& restarted, GUCEF::CORE::CString& detail );

    /** A pairing ended: true once, with its outcome */
    bool TakePairResult( bool& paired, GUCEF::CORE::CString& detail );

    /** The state of the service is read again at the next look */
    void Forget( void );

    /** The next look: after the check interval (enrolled), after a wait the hub asked for, or after a failure with a doubling wait */
    void ScheduleCheck( GUCEF::UInt64 nowInMs );
    void ScheduleWait( GUCEF::UInt64 nowInMs, GUCEF::UInt32 seconds );
    void ScheduleRetry( GUCEF::UInt64 nowInMs );

    /** The wait since the last look, in milliseconds from now; 0 when it is over */
    GUCEF::UInt64 GetWaitInMs( GUCEF::UInt64 nowInMs ) const;

    /** What the last look did, for the log and the tests */
    const GUCEF::CORE::CString& GetOutcome( void ) const;
    void SetOutcome( const GUCEF::CORE::CString& outcome );

    /** Parses the answer of the program status (any text around the JSON object): false when there is none */
    static bool ParseStatus( const GUCEF::CORE::CString& output, bool& paired, GUCEF::CORE::CString& fingerprint );

    private:

    class CProgramJob;

    CPatchEnroller( const CPatchEnroller& src );
    CPatchEnroller& operator=( const CPatchEnroller& src );

    bool Queue( CProgramJob* job );
    void Release( void );

    CEnrollSettings m_settings;
    TPhase m_phase;
    CProgramJob* m_job;
    GUCEF::CORE::CFutureResult* m_future;
    bool m_hasStatus;
    bool m_paired;
    GUCEF::CORE::CString m_hubFingerprint;
    bool m_restartResultPending;
    bool m_restartResultDone;
    GUCEF::CORE::CString m_restartResultDetail;
    bool m_pairResultPending;
    bool m_pairResultPaired;
    GUCEF::CORE::CString m_pairResultDetail;
    GUCEF::UInt64 m_nextLookInMs;
    GUCEF::UInt32 m_retrySecs;
    GUCEF::CORE::CString m_outcome;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFLabLink */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LABLINK_PATCHENROLLER_H ? */
