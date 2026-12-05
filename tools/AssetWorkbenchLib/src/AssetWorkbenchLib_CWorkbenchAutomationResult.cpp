/*
 *  AssetWorkbenchLib: the outcome of a call of the automation of the workbench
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

#include "AssetWorkbenchLib_CWorkbenchAutomationResult.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
CWorkbenchAutomationResult::GetStatusName( EStatus status )
{GUCEF_TRACE;

    switch ( status )
    {
        case STATUS_OK: return "ok";
        case STATUS_STARTED: return "started";
        case STATUS_INVALID_ARGUMENT: return "invalid-argument";
        case STATUS_NOT_FOUND: return "not-found";
        case STATUS_NOT_POSSIBLE: return "not-possible";
        case STATUS_FAILED: return "failed";
        case STATUS_NOT_OWN_CHANGE: return "not-own-change";
        case STATUS_WRONG_THREAD: return "wrong-thread";
        case STATUS_CANCELLED: return "cancelled";
        default: return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAutomationResult::IsSuccess( EStatus status )
{GUCEF_TRACE;

    return STATUS_OK == status || STATUS_STARTED == status;
}

/*-------------------------------------------------------------------------*/

const char*
CWorkbenchAutomationResult::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::ASSETWORKBENCH::CWorkbenchAutomationResult";
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomationResult::CWorkbenchAutomationResult( void )
    : CORE::CICloneable()
    , status( STATUS_OK )
    , message()
    , values( GUCEF_DATATYPE_OBJECT )
    , picture()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomationResult::CWorkbenchAutomationResult( const CWorkbenchAutomationResult& src )
    : CORE::CICloneable( src )
    , status( src.status )
    , message( src.message )
    , values( src.values )
    , picture( src.picture )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomationResult::~CWorkbenchAutomationResult()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomationResult&
CWorkbenchAutomationResult::operator=( const CWorkbenchAutomationResult& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        CORE::CICloneable::operator=( src );
        status = src.status;
        message = src.message;
        values = src.values;
        picture = src.picture;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CWorkbenchAutomationResult::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CWorkbenchAutomationResult( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CWorkbenchAutomationResult::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

CWorkbenchAutomationResult::EStatus
CWorkbenchAutomationResult::Set( EStatus newStatus, const CORE::CString& newMessage )
{GUCEF_TRACE;

    status = newStatus;
    message = newMessage;
    return status;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
