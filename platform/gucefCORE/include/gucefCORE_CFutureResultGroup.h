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

#ifndef GUCEF_CORE_CFUTURERESULTGROUP_H
#define GUCEF_CORE_CFUTURERESULTGROUP_H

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A set of futures that is observed as one: wait for all or for any, cancel all, count how many are done and
 *  how they ended, and remove the ones that are done so that a producer can keep a bounded number in flight.
 *
 *  The group holds the futures (and with them the tasks) it is given; it does not own the work. Adding is
 *  safe from any thread while others observe. Observation is by polling, as for CFutureResult::Await(): a
 *  consumer on a pulse generator calls the Is..() functions on each pulse, a worker thread may block in
 *  AwaitAll() or AwaitAny().
 *
 *  Copies of a group share nothing: a copy holds the same futures at the moment of the copy and is then independent.
 */
class GUCEF_CORE_PUBLIC_CPP CFutureResultGroup
{
    public:

    CFutureResultGroup( void );

    CFutureResultGroup( const CFutureResultGroup& src );

    CFutureResultGroup& operator=( const CFutureResultGroup& src );

    ~CFutureResultGroup();

    /** Adds a future to the group. A future that is already ready counts as such at once */
    void Add( const CFutureResult& future );

    /** The number of futures in the group */
    UInt32 GetCount( void ) const;

    /** The futures that have reached an end state, whatever that state is */
    UInt32 GetReadyCount( void ) const;

    /** The futures that are not in an end state yet */
    UInt32 GetPendingCount( void ) const;

    /** The futures that ended as TASKSTATUS_FINISHED */
    UInt32 GetSucceededCount( void ) const;

    /** The futures that ended in an error status (TaskStatusIsAnError()) */
    UInt32 GetFailedCount( void ) const;

    /** The futures that ended as TASKSTATUS_CANCELLED, TASKSTATUS_STOPPED or TASKSTATUS_KILLED */
    UInt32 GetCancelledCount( void ) const;

    /** True when every future is in an end state. An empty group is ready */
    bool IsAllReady( void ) const;

    /** True when at least one future is in an end state */
    bool IsAnyReady( void ) const;

    /** True when every future ended as TASKSTATUS_FINISHED. An empty group counts as succeeded */
    bool IsAllSucceeded( void ) const;

    /**
     *  The fraction of the futures that is in an end state, from 0 to 1. A group of no futures is 1. It counts
     *  futures and not work: a consumer that needs bytes or percentages gets them from the work itself
     */
    Float32 GetReadyFraction( void ) const;

    /**
     *  The status of the first future in the group, in the order they were added, that ended in an error
     *  status; TASKSTATUS_UNDEFINED when none did
     */
    TTaskStatus GetFirstErrorStatus( void ) const;

    /**
     *  Blocks the calling thread until every future is in an end state.
     *
     *  @param timeoutInMs  negative: wait without limit, 0: look once and do not wait, positive: wait at most this long
     *  @return true when all futures are ready, false when the time ran out or the process is exiting. Never throws on a timeout
     */
    bool AwaitAll( Int32 timeoutInMs = -1 ) const;

    /**
     *  Blocks the calling thread until at least one future is in an end state.
     *
     *  @param timeoutInMs  as for AwaitAll()
     *  @param readyIndex   when given, receives the index of the first ready future in the order they were added
     *  @return true when a future is ready, false when the time ran out, the group is empty or the process is exiting
     */
    bool AwaitAny( Int32 timeoutInMs = -1, UInt32* readyIndex = GUCEF_NULL ) const;

    /**
     *  Asks every future that is not ready to cancel, as CFutureResult::RequestCancellation() does. Cancellation
     *  is a request, the work decides. Returns true when every request was accepted
     */
    bool RequestCancellation( void ) const;

    /** A copy of the future at the index in the order they were added. When the index is outside the group: a future in the error status TASKSTATUS_INVALID_STATUS */
    CFutureResult GetFuture( UInt32 index ) const;

    /**
     *  Removes the futures that are in an end state and returns how many were removed. The futures that were
     *  removed are put in 'removed' when given, in the order they were added. A producer that wants at most N
     *  tasks in flight calls this and then adds while GetPendingCount() is below N
     */
    UInt32 RemoveReady( CFutureResult::TFutureResultVector* removed = GUCEF_NULL );

    /** Removes all futures, ready or not. The work is not cancelled */
    void Clear( void );

    private:

    /** Copies the futures under the lock so that the observation itself runs without it */
    void Snapshot( CFutureResult::TFutureResultVector& futures ) const;

    private:

    CFutureResult::TFutureResultVector m_futures;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CFUTURERESULTGROUP_H ? */
