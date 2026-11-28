/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_CORE_CJOBREQUEST_H
#define GUCEF_CORE_CJOBREQUEST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What CJobRequestWorkSource::Request() made of a request */
enum EJobRequestAnswer
{
    JOBREQUESTANSWER_REFUSED        = 0 ,   /**< not kept: an empty or too long key, or the bound of requests is reached */
    JOBREQUESTANSWER_QUEUED         = 1 ,   /**< a new request: one run of the key is queued */
    JOBREQUESTANSWER_COALESCED      = 2 ,   /**< the key was already queued (or its run had not started yet): the reason is added, no second run */
    JOBREQUESTANSWER_AFTER_RUNNING  = 3     /**< the key runs now: exactly one run follows the one that runs */
};
typedef enum EJobRequestAnswer TJobRequestAnswer;

/** Where a request is */
enum EJobRequestState
{
    JOBREQUESTSTATE_QUEUED          = 1 ,   /**< waiting to be handed to the scheduler (or for its backoff to pass) */
    JOBREQUESTSTATE_DISPATCHED      = 2 ,   /**< a run of the key is queued or running in the scheduler */
    JOBREQUESTSTATE_PARKED          = 3     /**< every attempt failed (or the work said the failure is permanent): kept, not run, until a new request or a retry */
};
typedef enum EJobRequestState TJobRequestState;

/** What the work of a run says of its outcome (CJobRequestWorkSource::SetRunOutcome()); without it the end state of the run decides */
enum EJobRequestOutcome
{
    JOBREQUESTOUTCOME_UNSPECIFIED   = 0 ,
    JOBREQUESTOUTCOME_DONE          = 1 ,   /**< the work is done: the request ends (follow-ups are requested) */
    JOBREQUESTOUTCOME_RETRY         = 2 ,   /**< a failure that may pass: retried after the backoff, within the attempts of the retry policy */
    JOBREQUESTOUTCOME_FAILED        = 3 ,   /**< a failure that does not pass by waiting: parked at once */
    JOBREQUESTOUTCOME_INTERRUPTED   = 4     /**< the work stopped before it was done (a drain, a cancel): queued again without counting an attempt */
};
typedef enum EJobRequestOutcome TJobRequestOutcome;

GUCEF_CORE_PUBLIC_CPP const char* JobRequestAnswerToString( TJobRequestAnswer answer );
GUCEF_CORE_PUBLIC_CPP const char* JobRequestStateToString( TJobRequestState state );
GUCEF_CORE_PUBLIC_CPP TJobRequestState JobRequestStateFromString( const CString& state );
GUCEF_CORE_PUBLIC_CPP const char* JobRequestOutcomeToString( TJobRequestOutcome outcome );

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A request for a keyed piece of work (CJobRequestWorkSource::Request()): the key names the work, requests with equal keys are the same work.
 *  The run of a key is a work item of the source's job (SJobWorkItem): its lane, priority, cost, task type and payload come from the newest
 *  request of the key.
 */
struct GUCEF_CORE_PUBLIC_CPP SJobRequest
{
    static const UInt32 MaxKeyBytes = 256;
    static const UInt32 MaxReasonBytes = 128;

    CString key;                        /**< the work, for example "align:acct-1"; never empty, at most MaxKeyBytes */
    CString reason;                     /**< who or what asked, for example "tax-12"; kept with the request (at most MaxReasonBytes, longer is cut) */
    CString publicLabel;                /**< what views may show of the work item; empty = withheld */
    CString laneName;                   /**< empty = the lane of the source's job */
    UInt32 priority;                    /**< as SJobWorkItem: lower runs first */
    UInt32 estimatedCost;
    CString taskTypeName;               /**< empty = the task type of the source's job */
    CDataNode payload;                  /**< for the task data factory of the task type */

    SJobRequest( void );
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< SJobRequest > TJobRequestVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CJOBREQUEST_H ? */
