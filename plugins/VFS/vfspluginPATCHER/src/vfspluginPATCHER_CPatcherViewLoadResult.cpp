/*
 *  vfspluginPATCHER: GUCEF VFS plugin presenting a release of a patcher repository as a VFS archive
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

#include "vfspluginPATCHER_CPatcherViewLoadResult.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace PATCHERVIEW {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPatcherViewLoadResult::CPatcherViewLoadResult( void )
    : code( LOADRESULT_OK )
    , reason()
    , verifyResult( ::GUCEF::PATCHER::CSignedDocument::VERIFY_OK )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewLoadResult::CPatcherViewLoadResult( TCode resultCode, const CORE::CString& resultReason )
    : code( resultCode )
    , reason( resultReason )
    , verifyResult( ::GUCEF::PATCHER::CSignedDocument::VERIFY_OK )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewLoadResult::CPatcherViewLoadResult( const CPatcherViewLoadResult& src )
    : code( src.code )
    , reason( src.reason )
    , verifyResult( src.verifyResult )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPatcherViewLoadResult&
CPatcherViewLoadResult::operator=( const CPatcherViewLoadResult& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        code = src.code;
        reason = src.reason;
        verifyResult = src.verifyResult;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CPatcherViewLoadResult::IsOk( void ) const
{GUCEF_TRACE;

    return LOADRESULT_OK == code || LOADRESULT_UNCHANGED == code;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPatcherViewLoadResult::ToString( void ) const
{GUCEF_TRACE;

    if ( reason.IsNULLOrEmpty() )
        return CodeToString( code );
    return CORE::CString( CodeToString( code ) ) + ": " + reason;
}

/*-------------------------------------------------------------------------*/

const char*
CPatcherViewLoadResult::CodeToString( TCode resultCode )
{GUCEF_TRACE;

    switch ( resultCode )
    {
        case LOADRESULT_OK:                     return "LOADRESULT_OK";
        case LOADRESULT_UNCHANGED:              return "LOADRESULT_UNCHANGED";
        case LOADRESULT_BAD_SETTINGS:           return "LOADRESULT_BAD_SETTINGS";
        case LOADRESULT_NO_TRUSTED_KEYS:        return "LOADRESULT_NO_TRUSTED_KEYS";
        case LOADRESULT_NO_CODEC:               return "LOADRESULT_NO_CODEC";
        case LOADRESULT_FETCH_FAILED:           return "LOADRESULT_FETCH_FAILED";
        case LOADRESULT_SIGNATURE_MISSING:      return "LOADRESULT_SIGNATURE_MISSING";
        case LOADRESULT_DOCUMENT_TOO_LARGE:     return "LOADRESULT_DOCUMENT_TOO_LARGE";
        case LOADRESULT_SIGNATURE_REFUSED:      return "LOADRESULT_SIGNATURE_REFUSED";
        case LOADRESULT_MALFORMED_DOCUMENT:     return "LOADRESULT_MALFORMED_DOCUMENT";
        case LOADRESULT_INVALID_DOCUMENT:       return "LOADRESULT_INVALID_DOCUMENT";
        case LOADRESULT_POINTER_MISMATCH:       return "LOADRESULT_POINTER_MISMATCH";
        case LOADRESULT_ROLLBACK:               return "LOADRESULT_ROLLBACK";
        case LOADRESULT_EXPIRED:                return "LOADRESULT_EXPIRED";
        case LOADRESULT_RESERVED_PATH:          return "LOADRESULT_RESERVED_PATH";
        case LOADRESULT_WOULD_BLOCK:            return "LOADRESULT_WOULD_BLOCK";
        case LOADRESULT_NOT_SUPPORTED:          return "LOADRESULT_NOT_SUPPORTED";
        case LOADRESULT_FAILED:                 return "LOADRESULT_FAILED";
        default:                                return "LOADRESULT_UNKNOWN";
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHERVIEW */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
