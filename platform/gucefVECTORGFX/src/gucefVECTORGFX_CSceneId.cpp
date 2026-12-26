/*
 *  gucefVECTORGFX: the ids of the elements of a scene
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefVECTORGFX_CSceneId.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt64 CSceneId::None;
const UInt32 CSceneId::CounterBits;

/*-------------------------------------------------------------------------*/

UInt64
CSceneId::Make( UInt32 clientId, UInt64 counter )
{GUCEF_TRACE;

    return ( ( (UInt64) ( clientId & 0xFFFFF ) ) << CounterBits ) | ( counter & ( ( ( (UInt64) 1 ) << CounterBits ) - 1 ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneId::GetClientId( UInt64 id )
{GUCEF_TRACE;

    return (UInt32) ( id >> CounterBits );
}

/*-------------------------------------------------------------------------*/

UInt64
CSceneId::GetCounter( UInt64 id )
{GUCEF_TRACE;

    return id & ( ( ( (UInt64) 1 ) << CounterBits ) - 1 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneId::ToText( UInt64 id )
{GUCEF_TRACE;

    return CORE::UInt64ToLowerHexString( id );
}

/*-------------------------------------------------------------------------*/

bool
CSceneId::FromText( const CORE::CString& text, UInt64& id )
{GUCEF_TRACE;

    if ( !CORE::IsLowerHexDigest( text, 16 ) )
        return false;
    const char* digits = text.C_String();
    UInt64 value = 0;
    for ( UInt32 i=0; i<16; ++i )
        value = ( value << 4 ) | (UInt64) ( digits[ i ] <= '9' ? digits[ i ] - '0' : digits[ i ] - 'a' + 10 );
    id = value;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
