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

#include <string.h>

#include "gucefCORE_CIServiceControl.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIServiceControl::CIServiceControl( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIServiceControl::~CIServiceControl()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIServiceControl::Restart( const CString& serviceName, UInt32 timeoutInMs )
{GUCEF_TRACE;

    if ( !Stop( serviceName, timeoutInMs ) )
        return false;
    return Start( serviceName, timeoutInMs );
}

/*-------------------------------------------------------------------------*/

const char*
CIServiceControl::StateToString( TServiceState state )
{GUCEF_TRACE;

    switch ( state )
    {
        case SERVICESTATE_NOT_INSTALLED : return "NotInstalled";
        case SERVICESTATE_STOPPED       : return "Stopped";
        case SERVICESTATE_START_PENDING : return "StartPending";
        case SERVICESTATE_RUNNING       : return "Running";
        case SERVICESTATE_STOP_PENDING  : return "StopPending";
        case SERVICESTATE_PAUSED        : return "Paused";
        case SERVICESTATE_FAILED        : return "Failed";
        default                         : return "Unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CIServiceControl::IsValidServiceName( const CString& serviceName )
{GUCEF_TRACE;

    // bytes, not code points (CString::Length() counts code points): every byte of the name is looked at
    const char* chars = serviceName.C_String();
    const UInt32 length = GUCEF_NULL == chars ? 0 : (UInt32) ::strlen( chars );
    if ( 0 == length || length > 256 )
        return false;

    for ( UInt32 i=0; i<length; ++i )
    {
        const char c = chars[ i ];
        const bool isAlphaNumeric = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' );
        if ( !isAlphaNumeric && '_' != c && '.' != c && '@' != c && ':' != c && '-' != c )
            return false;
    }
    return '-' != chars[ 0 ];
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
