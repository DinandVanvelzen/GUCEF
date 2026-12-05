/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_PATCHER_CCONTENTUPDATEOUTCOME_H
#define GUCEF_PATCHER_CCONTENTUPDATEOUTCOME_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a call of a content update strategy came to: whether it worked, which kind of refusal it was when it did not,
 *  and the words for a log or an event. The versions are the logical version digests of the kind (64 lower case hex
 *  digits) of the file that was looked at or made. Plain result data.
 */
class GUCEF_PATCHER_EXPORT_CPP CContentUpdateOutcome
{
    public:

    enum TFailure
    {
        FAILURE_NONE = 0        ,
        FAILURE_UNSUPPORTED     ,   /**< the strategy does not do this (the default of the interface) */
        FAILURE_NOT_NATIVE      ,   /**< a path is not served by a file system mount: the strategy reaches files natively */
        FAILURE_NOT_CONTENT     ,   /**< the file is not of the kind, or not in a form the strategy handles (a pack in volumes) */
        FAILURE_BASE_MISMATCH   ,   /**< the delta does not apply to the file that is installed */
        FAILURE_DELTA_REFUSED   ,   /**< the delta is not accepted: signature, trust policy, damage */
        FAILURE_RESULT_REFUSED  ,   /**< the result did not verify */
        FAILURE_IO              ,   /**< a file could not be read, written or moved */
        FAILURE_CANCELLED       ,
        FAILURE_OTHER
    };

    bool success;
    TFailure failure;
    CORE::CString detail;               /**< why it failed, or a note on what was done */
    CORE::CString fromVersion;          /**< Identify(): the version of the file; GenerateDelta(): the version of the base */
    CORE::CString toVersion;            /**< GenerateDelta(): the version of the new file; ApplyDelta(): the version made */
    UInt64 deltaBytes;                  /**< GenerateDelta(): the size of the delta file */
    UInt64 resultBytes;                 /**< ApplyDelta(): the size of the file made */

    CContentUpdateOutcome( void );
    CContentUpdateOutcome( const CContentUpdateOutcome& src );
    ~CContentUpdateOutcome();

    CContentUpdateOutcome& operator=( const CContentUpdateOutcome& src );

    void Clear( void );

    /** Sets a failure and its words; returns false so that a caller can "return outcome.Fail( ... )" */
    bool Fail( TFailure failure, const CORE::CString& detail );

    static const char* FailureToString( TFailure failure );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CCONTENTUPDATEOUTCOME_H ? */
