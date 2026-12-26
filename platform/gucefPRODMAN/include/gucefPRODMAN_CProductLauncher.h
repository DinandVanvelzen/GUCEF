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

#ifndef GUCEF_PRODMAN_CPRODUCTLAUNCHER_H
#define GUCEF_PRODMAN_CPRODUCTLAUNCHER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_CORE_CFUTURERESULTSOURCE_H
#include "gucefCORE_CFutureResultSource.h"
#define GUCEF_CORE_CFUTURERESULTSOURCE_H
#endif /* GUCEF_CORE_CFUTURERESULTSOURCE_H ? */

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
 *  Starts the product of a target with its launch plan (CLaunchDescriptor) as a child
 *  process (CORE::CProcess), on a thread pool of the task manager, and reports the start and, for a plan that waits for
 *  the exit, the exit as a future.
 *
 *  The plan is resolved for the platform (the entries of the platform of the plan on top of the plan) and its paths,
 *  which are relative to the content root of the install (the directory of the active release: the 'current' directory
 *  of a side by side install), are made native paths from the VFS path of that content root through the file system
 *  archive of the install mount (CVFS::GetNativePath()): the mount of the install has to be there, and the executable
 *  has to be a file of it. A plan that cannot be resolved, an executable that is not there and a process that cannot be
 *  started end the future with a failure and the reason; LaunchAsync() itself only refuses when this object is busy.
 *
 *  The future ends once the process is started, or, with waitForExit, once it ended: the exit code is in the result
 *  (a product that ends with a code other than 0 is a launch that worked; the caller judges the code). A wait that
 *  passes exitTimeoutMs ends the product and the future fails with timedOut in the result. RequestCancellation() stops
 *  waiting and ends the product the same way. A product that is not detached is ended with this object (see
 *  CORE::CProcess); a detached one lives on.
 *
 *  One launch at a time per object, as a CProcess manages one process. Threading: LaunchAsync(), the queries and
 *  RequestCancellation() are safe from any thread; the work runs on the pool.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductLauncher
{
    public:

    static const CORE::CString DefaultThreadPoolName;           /**< "gucefPRODMAN.Launch" */
    static const UInt32 WaitSliceMs = 5;                        /**< pause between two looks at the process while waiting for its end */

    /** What is started: the plan with the paths made native */
    class GUCEF_PRODMAN_PUBLIC_CPP SResolved
    {
        public:

        CORE::CString contentRoot;                  /**< the VFS path of the content root of the install */
        CORE::CString executable;                   /**< native path */
        CORE::CString::StringVector arguments;
        CORE::CString workingDirectory;             /**< native path; the directory of the content root when the plan names none */
        CORE::CString::StringMap environment;
        bool waitForExit;
        bool detach;
        UInt32 exitTimeoutMs;

        SResolved( void );
    };

    /** How a launch went */
    class GUCEF_PRODMAN_PUBLIC_CPP SResult
    {
        public:

        bool started;                               /**< the process was started */
        UInt32 processId;                           /**< 0 when it was not */
        bool exited;                                /**< waitForExit: the process ended */
        Int32 exitCode;                             /**< valid when exited; a process ended by a signal is 128 plus the signal number */
        bool timedOut;                              /**< waitForExit: exitTimeoutMs passed and the process was ended */
        bool cancelled;
        CORE::CString executable;                   /**< native path */
        CORE::CString error;                        /**< why the launch did not work, empty when it did */

        SResult( void );
    };
    typedef CORE::CTCloneableObj< SResult > TResultData;

    explicit CProductLauncher( const CORE::CString& threadPoolName = DefaultThreadPoolName );

    /** Cancels a wait and waits for the pool task; a process that is not detached is ended */
    ~CProductLauncher();

    /**
     *  The plan of the target made ready for the given platform and architecture, without starting anything: false with
     *  the reason when the plan is empty or invalid, names no executable for the platform, the install has no file system
     *  mount to take native paths from, or the executable is not a file there
     */
    static bool Resolve( const CUpdateTargetSettings& target       ,
                         const CORE::CString& platform             ,
                         const CORE::CString& architecture         ,
                         SResolved& resolved                       ,
                         CORE::CString& error                      );

    /** The same for the platform this code runs on */
    static bool Resolve( const CUpdateTargetSettings& target, SResolved& resolved, CORE::CString& error );

    /**
     *  Resolves and starts, see the class description. The future ends as described there; an end that is not a failure
     *  has the result as its data (TResultData), GetLastResult() has it in every case.
     *  @param reason   receives why when the launch is refused: GUCEF_NULL, or a launch runs
     *  @param detachUnlessWaiting  a product that is not waited for is started detached whatever the plan says: for a
     *                              caller that ends before the product does
     */
    CORE::CFutureResult LaunchAsync( const CUpdateTargetSettings& target, CORE::CString* reason = GUCEF_NULL, bool detachUnlessWaiting = false );

    /** Whether the task of a launch runs (resolving, starting, or waiting for the exit) */
    bool IsBusy( void ) const;

    /** Whether the process that was started runs; also reaps it when it ended */
    bool IsRunning( void );

    /** The process id of the latest started process, 0 for none */
    UInt32 GetProcessId( void ) const;

    /** The result of the latest launch, as far as it is known; false before the first launch */
    bool GetLastResult( SResult& result ) const;

    /** Stops waiting for the exit and ends the process; a task that is not waiting is not affected */
    void RequestCancellation( void );

    /** Ends the process that was started (gracefully, then by force after the grace period); true when none runs after */
    bool Terminate( bool graceful = true, UInt32 gracePeriodInMs = 5000 );

    /** Waits for the task of the launch, up to the time given (milliseconds, -1 for no limit); true when none runs */
    bool Await( Int32 timeoutMs );

    private:

    bool RunLaunch( void );
    void Finish( const SResult& result, bool success );

    CProductLauncher( const CProductLauncher& src );                /**< not implemented */
    CProductLauncher& operator=( const CProductLauncher& src );     /**< not implemented */

    CORE::CString m_threadPoolName;
    CORE::CProcess m_process;
    mutable MT::CMutex m_processLock;               /**< a CProcess is used from one thread at a time */
    mutable MT::CMutex m_lock;
    CORE::CFutureResultSource m_source;
    CORE::CFutureResult m_future;
    SResolved m_resolved;
    SResult m_result;
    bool m_hasResult;
    bool m_busy;
    bool m_cancel;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTLAUNCHER_H ? */
