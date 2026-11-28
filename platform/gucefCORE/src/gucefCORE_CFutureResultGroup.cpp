/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "gucefCORE_CFutureResultGroup.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** How long the waiting functions sleep between looks, in milliseconds: the same order as CTask::WaitForTaskToFinish() */
static const UInt32 PollIntervalInMs = 5;

/*-------------------------------------------------------------------------*/

/** The status of a future that is ready; false when it is not ready (end states do not change) */
bool
TryGetEndStatus( const CFutureResult& future, TTaskStatus& status )
{GUCEF_TRACE;

    if ( !future.IsReady() )
        return false;

    CTaskPtr task = future.GetResult( 1 );
    status = task.IsNULL() ? TASKSTATUS_UNDEFINED : task->GetTaskStatus();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
IsCancelledStatus( TTaskStatus status )
{GUCEF_TRACE;

    return TASKSTATUS_CANCELLED == status || TASKSTATUS_STOPPED == status || TASKSTATUS_KILLED == status;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFutureResultGroup::CFutureResultGroup( void )
    : m_futures()
    , m_lock()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFutureResultGroup::CFutureResultGroup( const CFutureResultGroup& src )
    : m_futures()
    , m_lock()
{GUCEF_TRACE;

    src.Snapshot( m_futures );
}

/*-------------------------------------------------------------------------*/

CFutureResultGroup&
CFutureResultGroup::operator=( const CFutureResultGroup& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        // take the copy first: no lock of the other group is held while this one is locked
        CFutureResult::TFutureResultVector copy;
        src.Snapshot( copy );

        MT::CScopeMutex lock( m_lock );
        m_futures.swap( copy );
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CFutureResultGroup::~CFutureResultGroup()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CFutureResultGroup::Snapshot( CFutureResult::TFutureResultVector& futures ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    futures = m_futures;
}

/*-------------------------------------------------------------------------*/

void
CFutureResultGroup::Add( const CFutureResult& future )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_futures.push_back( future );
}

/*-------------------------------------------------------------------------*/

UInt32
CFutureResultGroup::GetCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_futures.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CFutureResultGroup::GetReadyCount( void ) const
{GUCEF_TRACE;

    CFutureResult::TFutureResultVector futures;
    Snapshot( futures );

    UInt32 count = 0;
    for ( CFutureResult::TFutureResultVector::size_type i=0; i<futures.size(); ++i )
        if ( futures[ i ].IsReady() )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CFutureResultGroup::GetPendingCount( void ) const
{GUCEF_TRACE;

    CFutureResult::TFutureResultVector futures;
    Snapshot( futures );

    UInt32 count = 0;
    for ( CFutureResult::TFutureResultVector::size_type i=0; i<futures.size(); ++i )
        if ( !futures[ i ].IsReady() )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CFutureResultGroup::GetSucceededCount( void ) const
{GUCEF_TRACE;

    CFutureResult::TFutureResultVector futures;
    Snapshot( futures );

    UInt32 count = 0;
    TTaskStatus status = TASKSTATUS_UNDEFINED;
    for ( CFutureResult::TFutureResultVector::size_type i=0; i<futures.size(); ++i )
        if ( TryGetEndStatus( futures[ i ], status ) && TASKSTATUS_FINISHED == status )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CFutureResultGroup::GetFailedCount( void ) const
{GUCEF_TRACE;

    CFutureResult::TFutureResultVector futures;
    Snapshot( futures );

    UInt32 count = 0;
    TTaskStatus status = TASKSTATUS_UNDEFINED;
    for ( CFutureResult::TFutureResultVector::size_type i=0; i<futures.size(); ++i )
        if ( TryGetEndStatus( futures[ i ], status ) && TaskStatusIsAnError( status ) )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CFutureResultGroup::GetCancelledCount( void ) const
{GUCEF_TRACE;

    CFutureResult::TFutureResultVector futures;
    Snapshot( futures );

    UInt32 count = 0;
    TTaskStatus status = TASKSTATUS_UNDEFINED;
    for ( CFutureResult::TFutureResultVector::size_type i=0; i<futures.size(); ++i )
        if ( TryGetEndStatus( futures[ i ], status ) && IsCancelledStatus( status ) )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CFutureResultGroup::IsAllReady( void ) const
{GUCEF_TRACE;

    CFutureResult::TFutureResultVector futures;
    Snapshot( futures );

    for ( CFutureResult::TFutureResultVector::size_type i=0; i<futures.size(); ++i )
        if ( !futures[ i ].IsReady() )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFutureResultGroup::IsAnyReady( void ) const
{GUCEF_TRACE;

    CFutureResult::TFutureResultVector futures;
    Snapshot( futures );

    for ( CFutureResult::TFutureResultVector::size_type i=0; i<futures.size(); ++i )
        if ( futures[ i ].IsReady() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CFutureResultGroup::IsAllSucceeded( void ) const
{GUCEF_TRACE;

    CFutureResult::TFutureResultVector futures;
    Snapshot( futures );

    TTaskStatus status = TASKSTATUS_UNDEFINED;
    for ( CFutureResult::TFutureResultVector::size_type i=0; i<futures.size(); ++i )
        if ( !TryGetEndStatus( futures[ i ], status ) || TASKSTATUS_FINISHED != status )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

Float32
CFutureResultGroup::GetReadyFraction( void ) const
{GUCEF_TRACE;

    CFutureResult::TFutureResultVector futures;
    Snapshot( futures );

    if ( futures.empty() )
        return 1.0f;

    UInt32 ready = 0;
    for ( CFutureResult::TFutureResultVector::size_type i=0; i<futures.size(); ++i )
        if ( futures[ i ].IsReady() )
            ++ready;
    return (Float32) ready / (Float32) futures.size();
}

/*-------------------------------------------------------------------------*/

TTaskStatus
CFutureResultGroup::GetFirstErrorStatus( void ) const
{GUCEF_TRACE;

    CFutureResult::TFutureResultVector futures;
    Snapshot( futures );

    TTaskStatus status = TASKSTATUS_UNDEFINED;
    for ( CFutureResult::TFutureResultVector::size_type i=0; i<futures.size(); ++i )
        if ( TryGetEndStatus( futures[ i ], status ) && TaskStatusIsAnError( status ) )
            return status;
    return TASKSTATUS_UNDEFINED;
}

/*-------------------------------------------------------------------------*/

bool
CFutureResultGroup::AwaitAll( Int32 timeoutInMs ) const
{GUCEF_TRACE;

    UInt64 startTicks = MT::PrecisionTickCount();
    for (;;)
    {
        if ( IsAllReady() )
            return true;
        if ( 0 == timeoutInMs )
            return false;

        // the other threads of an exiting process are gone on Windows: tasks on them never end
        if ( IsProcessExiting() )
            return false;

        if ( timeoutInMs > 0 )
            if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks ) >= (UInt64) timeoutInMs )
                return false;

        MT::PrecisionDelay( PollIntervalInMs );
    }
}

/*-------------------------------------------------------------------------*/

bool
CFutureResultGroup::AwaitAny( Int32 timeoutInMs, UInt32* readyIndex ) const
{GUCEF_TRACE;

    UInt64 startTicks = MT::PrecisionTickCount();
    for (;;)
    {
        CFutureResult::TFutureResultVector futures;
        Snapshot( futures );

        if ( futures.empty() )
            return false;

        for ( CFutureResult::TFutureResultVector::size_type i=0; i<futures.size(); ++i )
        {
            if ( futures[ i ].IsReady() )
            {
                if ( GUCEF_NULL != readyIndex )
                    *readyIndex = (UInt32) i;
                return true;
            }
        }

        if ( 0 == timeoutInMs )
            return false;
        if ( IsProcessExiting() )
            return false;

        if ( timeoutInMs > 0 )
            if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks ) >= (UInt64) timeoutInMs )
                return false;

        MT::PrecisionDelay( PollIntervalInMs );
    }
}

/*-------------------------------------------------------------------------*/

bool
CFutureResultGroup::RequestCancellation( void ) const
{GUCEF_TRACE;

    CFutureResult::TFutureResultVector futures;
    Snapshot( futures );

    bool allAccepted = true;
    for ( CFutureResult::TFutureResultVector::size_type i=0; i<futures.size(); ++i )
        if ( !futures[ i ].IsReady() )
            if ( !futures[ i ].RequestCancellation() )
                allAccepted = false;
    return allAccepted;
}

/*-------------------------------------------------------------------------*/

CFutureResult
CFutureResultGroup::GetFuture( UInt32 index ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( index < m_futures.size() )
        return m_futures[ index ];
    return CFutureResult( TASKSTATUS_INVALID_STATUS );
}

/*-------------------------------------------------------------------------*/

UInt32
CFutureResultGroup::RemoveReady( CFutureResult::TFutureResultVector* removed )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );

    CFutureResult::TFutureResultVector kept;
    UInt32 removedCount = 0;
    for ( CFutureResult::TFutureResultVector::size_type i=0; i<m_futures.size(); ++i )
    {
        if ( m_futures[ i ].IsReady() )
        {
            if ( GUCEF_NULL != removed )
                removed->push_back( m_futures[ i ] );
            ++removedCount;
        }
        else
        {
            kept.push_back( m_futures[ i ] );
        }
    }
    m_futures.swap( kept );
    return removedCount;
}

/*-------------------------------------------------------------------------*/

void
CFutureResultGroup::Clear( void )
{GUCEF_TRACE;

    CFutureResult::TFutureResultVector discarded;

    MT::CScopeMutex lock( m_lock );
    // the futures are released after the lock is gone, outside of it
    m_futures.swap( discarded );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
