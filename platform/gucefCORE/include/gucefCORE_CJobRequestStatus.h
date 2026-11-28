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

#ifndef GUCEF_CORE_CJOBREQUESTSTATUS_H
#define GUCEF_CORE_CJOBREQUESTSTATUS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CJOBREQUEST_H
#include "gucefCORE_CJobRequest.h"
#define GUCEF_CORE_CJOBREQUEST_H
#endif /* GUCEF_CORE_CJOBREQUEST_H ? */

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

/** One request of a CJobRequestWorkSource as the views and the owner see it (CJobRequestWorkSource::GetRequest()) */
struct GUCEF_CORE_PUBLIC_CPP SJobRequestStatus
{
    CString key;
    CString publicLabel;
    CString laneName;
    TJobRequestState state;
    CString::StringVector reasons;      /**< of the run to come (QUEUED, PARKED) or of the run under way (DISPATCHED), oldest first */
    CString::StringVector nextReasons;  /**< DISPATCHED: the requests that came while the run was under way */
    bool runAgain;                      /**< DISPATCHED: one run follows the one under way */
    UInt32 droppedReasons;              /**< reasons not kept because of the bound per request (counted, never silent) */
    UInt32 coalesced;                   /**< requests of the key that added to this one instead of queuing a run */
    UInt32 attempts;                    /**< failed attempts of this request so far */
    Int64 firstRequestedUtcMs;
    Int64 lastRequestedUtcMs;
    Int64 notBeforeUtcMs;               /**< QUEUED: the backoff after a failed attempt; 0 = none */
    UInt64 runId;                       /**< DISPATCHED: the run of the scheduler; 0 = not known */
    CString lastFailure;                /**< the note of the last failed attempt */
    CDataNode payload;                  /**< the payload of the newest request (for the owner of the source; views do not get it) */

    SJobRequestStatus( void );
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< SJobRequestStatus > TJobRequestStatusVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CORE_CJOBREQUESTSTATUS_H ? */
