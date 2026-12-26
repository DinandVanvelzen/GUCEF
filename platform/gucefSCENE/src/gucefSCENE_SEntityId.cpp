/*
 *  gucefSCENE: GUCEF unified entity, component, hierarchy, and prefab scene model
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

#include <stdio.h>
#include <string.h>

#include "gucefSCENE_SEntityId.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
SEntityGuid::ToHexString( void ) const
{
    char buf[ 33 ];
    #if defined( _MSC_VER )
    _snprintf_s( buf, sizeof( buf ), _TRUNCATE, "%016llx%016llx",
                 static_cast< unsigned long long >( high ),
                 static_cast< unsigned long long >( low ) );
    #else
    snprintf( buf, sizeof( buf ), "%016llx%016llx",
              static_cast< unsigned long long >( high ),
              static_cast< unsigned long long >( low ) );
    #endif
    return CORE::CString( buf );
}

bool
SEntityGuid::FromHexString( const CORE::CString& hex )
{
    const char* s = hex.C_String();
    if ( GUCEF_NULL == s || strlen( s ) != 32U )
        return false;

    UInt64 parsedHigh = 0ULL;
    UInt64 parsedLow = 0ULL;
    for ( UInt32 i = 0U; i < 32U; ++i )
    {
        const char ch = s[ i ];
        UInt64 nibble = 0ULL;
        if ( ch >= '0' && ch <= '9' )      nibble = static_cast< UInt64 >( ch - '0' );
        else if ( ch >= 'a' && ch <= 'f' ) nibble = static_cast< UInt64 >( ch - 'a' + 10 );
        else if ( ch >= 'A' && ch <= 'F' ) nibble = static_cast< UInt64 >( ch - 'A' + 10 );
        else return false;

        if ( i < 16U ) parsedHigh = ( parsedHigh << 4 ) | nibble;
        else           parsedLow  = ( parsedLow << 4 ) | nibble;
    }

    high = parsedHigh;
    low = parsedLow;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */
