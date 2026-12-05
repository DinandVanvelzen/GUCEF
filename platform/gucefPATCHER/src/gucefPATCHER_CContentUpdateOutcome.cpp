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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefPATCHER_CContentUpdateOutcome.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CContentUpdateOutcome::CContentUpdateOutcome( void )
    : success( false )
    , failure( FAILURE_NONE )
    , detail()
    , fromVersion()
    , toVersion()
    , deltaBytes( 0 )
    , resultBytes( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentUpdateOutcome::CContentUpdateOutcome( const CContentUpdateOutcome& src )
    : success( src.success )
    , failure( src.failure )
    , detail( src.detail )
    , fromVersion( src.fromVersion )
    , toVersion( src.toVersion )
    , deltaBytes( src.deltaBytes )
    , resultBytes( src.resultBytes )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentUpdateOutcome::~CContentUpdateOutcome()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentUpdateOutcome&
CContentUpdateOutcome::operator=( const CContentUpdateOutcome& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        success = src.success;
        failure = src.failure;
        detail = src.detail;
        fromVersion = src.fromVersion;
        toVersion = src.toVersion;
        deltaBytes = src.deltaBytes;
        resultBytes = src.resultBytes;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CContentUpdateOutcome::Clear( void )
{GUCEF_TRACE;

    *this = CContentUpdateOutcome();
}

/*-------------------------------------------------------------------------*/

bool
CContentUpdateOutcome::Fail( TFailure newFailure, const CORE::CString& newDetail )
{GUCEF_TRACE;

    success = false;
    failure = newFailure;
    detail = newDetail;
    return false;
}

/*-------------------------------------------------------------------------*/

const char*
CContentUpdateOutcome::FailureToString( TFailure failure )
{GUCEF_TRACE;

    switch ( failure )
    {
        case FAILURE_NONE:              return "none";
        case FAILURE_UNSUPPORTED:       return "unsupported";
        case FAILURE_NOT_NATIVE:        return "not on a file system mount";
        case FAILURE_NOT_CONTENT:       return "not content of the kind";
        case FAILURE_BASE_MISMATCH:     return "delta does not fit the installed file";
        case FAILURE_DELTA_REFUSED:     return "delta refused";
        case FAILURE_RESULT_REFUSED:    return "result refused";
        case FAILURE_IO:                return "file error";
        case FAILURE_CANCELLED:         return "cancelled";
        case FAILURE_OTHER:             return "failed";
        default:                        return "unknown";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
