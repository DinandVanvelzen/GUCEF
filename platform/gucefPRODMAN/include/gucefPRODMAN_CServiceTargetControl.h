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

#ifndef GUCEF_PRODMAN_CSERVICETARGETCONTROL_H
#define GUCEF_PRODMAN_CSERVICETARGETCONTROL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CISERVICECONTROL_H
#include "gucefCORE_CIServiceControl.h"
#define GUCEF_CORE_CISERVICECONTROL_H
#endif /* GUCEF_CORE_CISERVICECONTROL_H ? */

#ifndef GUCEF_PATCHER_IUPDATETARGETCONTROL_H
#include "gucefPATCHER_IUpdateTargetControl.h"
#define GUCEF_PATCHER_IUPDATETARGETCONTROL_H
#endif /* GUCEF_PATCHER_IUPDATETARGETCONTROL_H ? */

#ifndef GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H
#include "gucefPRODMAN_CUpdateTargetSettings.h"
#define GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATETARGETSETTINGS_H ? */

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
 *  Stops and starts what runs from one target (GUPPatchingService design section 5), by the kind of the target:
 *
 *  - SERVICE: Stop() of the service control with the graceful timeout. When that fails and forceAfterTimeout is set,
 *    the main process of the service (GetMainProcessId()) is ended by force (CORE::TerminateProcessById()) and the
 *    stop is confirmed by asking the service control to stop it again, which succeeds once it is down. A service
 *    that is not installed or already stopped is no failure. Start: Start() with the start timeout.
 *  - PROCESS: every process whose image is below processImageDirectory (CORE::FindProcessesByImagePath() with
 *    PROCESSIMAGEMATCH_UNDER_DIRECTORY) is asked to stop (CORE::RequestProcessGracefulStop()) and waited for during
 *    the graceful timeout; with forceAfterTimeout the ones still there are ended by force. The stop is confirmed by
 *    looking again. StartTarget() does nothing and succeeds: a process of this kind is started by whoever owns it (a
 *    supervisor, a launcher, a user), not by the updater.
 *  - STDIO_CLIENT and NONE: nothing runs that the updater controls; both calls do nothing and succeed.
 *
 *  The order of stops and starts over targets that depend on each other is the coordinator's job, not this class's.
 *  The reasons of failures name the target, the service or the processes, for the logs and the reports.
 *
 *  Thread safety: the calls block and are made from the thread of an update job; the object keeps nothing between
 *  calls but diagnostics under a lock, so calls from several threads are safe as long as the service control is.
 *  The service control is not owned and outlives the object.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CServiceTargetControl : public PATCHER::IUpdateTargetControl
{
    public:

    /** How long the stop of a forced service is waited for */
    static const UInt32 ForcedStopConfirmTimeoutMs = 10000;

    CServiceTargetControl( const CUpdateTargetSettings& settings, CORE::CIServiceControl* serviceControl );

    virtual ~CServiceTargetControl();

    virtual bool StopTarget( CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool StartTarget( CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    /** A process that is never ended by a PROCESS stop, such as the one of the caller when it lives below the directory; 0 for none */
    void SetExcludedProcessId( CORE::TProcessId pid );

    const CUpdateTargetSettings& GetSettings( void ) const;

    /** Diagnostics: how many stops had to end a process by force */
    UInt32 GetForcedStopCount( void ) const;

    /** Diagnostics: the outcome of the latest call */
    CORE::CString GetLastOutcome( void ) const;

    private:

    bool StopService( CORE::CString& reason );
    bool StopProcesses( CORE::CString& reason );
    void SetOutcome( const CORE::CString& outcome, bool forced );

    CServiceTargetControl( const CServiceTargetControl& src );              /**< not implemented */
    CServiceTargetControl& operator=( const CServiceTargetControl& src );   /**< not implemented */

    CUpdateTargetSettings m_settings;
    CORE::CIServiceControl* m_serviceControl;
    CORE::TProcessId m_excludedPid;
    UInt32 m_forcedStops;
    CORE::CString m_lastOutcome;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CSERVICETARGETCONTROL_H ? */
