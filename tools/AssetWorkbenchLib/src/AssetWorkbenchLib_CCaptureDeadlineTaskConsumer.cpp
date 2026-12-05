/*
 *  AssetWorkbenchLib: the end of a capture run that takes longer than it may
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */
#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "AssetWorkbenchLib_CCaptureDeadlineTaskConsumer.h"

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
#include <process.h>        /* _exit() */
#else
#include <unistd.h>         /* _exit() */
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

const CORE::CString CCaptureDeadlineTaskConsumer::TaskType = "AssetWorkbench.CaptureDeadline";
const CORE::CString CCaptureDeadlineTaskConsumer::ThreadPoolName = "AssetWorkbench.CaptureDeadline";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The time one cycle of the watch sleeps: what Stop() waits at most for */
const UInt32 CycleMs = 50;

MT::CMutex g_lock;
TCaptureDeadlineTaskConsumerFactory* g_factory = GUCEF_NULL;
UInt64 g_deadlineTick = 0;      /**< 0: no watch is asked for */
bool g_running = false;         /**< a task of the watch lives */

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CCaptureDeadlineTaskConsumer::Start( UInt32 milliSecondsFromNow )
{GUCEF_TRACE;

    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
    {
        MT::CScopeMutex lock( g_lock );
        g_deadlineTick = MT::PrecisionTickCount() + (UInt64) milliSecondsFromNow * MT::PrecisionTimerResolution() / 1000;
        if ( g_running )
            return true;
        if ( GUCEF_NULL == g_factory )
        {
            g_factory = GUCEF_NEW TCaptureDeadlineTaskConsumerFactory();
            taskManager.RegisterTaskConsumerFactory( TaskType, g_factory );
        }
        g_running = true;
    }
    CORE::ThreadPoolPtr threadPool = taskManager.GetOrCreateThreadPool( ThreadPoolName );
    if ( threadPool.IsNULL() || threadPool->StartTask( TaskType ).HasNoFuture() )
    {
        MT::CScopeMutex lock( g_lock );
        g_running = false;
        g_deadlineTick = 0;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CCaptureDeadlineTaskConsumer::Stop( void )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( g_lock );
        g_deadlineTick = 0;
    }
    // a task that is not picked up any more (the task manager is going down) is not waited for for ever
    for ( UInt32 i=0; i<40; ++i )
    {
        {
            MT::CScopeMutex lock( g_lock );
            if ( !g_running )
                break;
        }
        MT::ThreadDelay( CycleMs );
    }
}

/*-------------------------------------------------------------------------*/

CCaptureDeadlineTaskConsumer::CCaptureDeadlineTaskConsumer( void )
    : CORE::CTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCaptureDeadlineTaskConsumer::~CCaptureDeadlineTaskConsumer()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CCaptureDeadlineTaskConsumer::OnTaskCycle( CORE::CTaskPtr task )
{GUCEF_TRACE;

    bool passed = false;
    {
        MT::CScopeMutex lock( g_lock );
        if ( 0 == g_deadlineTick || ( !task.IsNULL() && task->IsCancellationRequested() ) )
        {
            g_running = false;
            return true;
        }
        passed = MT::PrecisionTickCount() >= g_deadlineTick;
    }
    if ( passed )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "CCaptureDeadlineTaskConsumer: The capture took longer than it may, the process ends" );
        CORE::CLogStreamScope::FlushLogs();
        ::_exit( ExitDeadlinePassed );
    }
    MT::ThreadDelay( CycleMs );
    return false;
}

/*-------------------------------------------------------------------------*/

void
CCaptureDeadlineTaskConsumer::OnTaskEnded( CORE::CTaskPtr task, bool wasForced )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_lock );
    g_running = false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CCaptureDeadlineTaskConsumer::GetType( void ) const
{GUCEF_TRACE;

    return TaskType;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
