/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef md5_INCLUDED
#include "md5.h"
#define md5_INCLUDED
#endif /* md5_INCLUDED ? */

#ifndef GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H
#include "gucefGUPPACK_CGupPackEntryIOAccess.h"
#define GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKENTRYIOACCESS_H ? */

#include "gucefGUPPACK_CGupPackEntryDigest.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CGupPackEntryDigest::Sha256( CORE::CIOAccess& access, UInt8* digest32 )
{GUCEF_TRACE;

    CORE::CSha256 hasher;
    UInt8 buffer[ 16384 ];
    for ( ;; )
    {
        const UInt32 got = access.Read( buffer, 1, sizeof( buffer ) );
        if ( got == 0 )
            break;
        hasher.Update( buffer, got );
    }
    if ( !access.Eof() )
        return false;           // the content could not be read to its end
    hasher.Final( digest32 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackEntryDigest::Md5( CORE::CIOAccess& access, UInt8* digest16 )
{GUCEF_TRACE;

    md5_state_t state;
    md5_init( &state );
    UInt8 buffer[ 16384 ];
    for ( ;; )
    {
        const UInt32 got = access.Read( buffer, 1, sizeof( buffer ) );
        if ( got == 0 )
            break;
        md5_append( &state, buffer, (int) got );
    }
    if ( !access.Eof() )
        return false;           // the content could not be read to its end
    md5_finish( &state, digest16 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackEntryDigest::Sha256( const TGupPackReaderPtr& reader, UInt32 entryIndex, UInt8* digest32 )
{GUCEF_TRACE;

    CGupPackEntryIOAccess access( reader, entryIndex );
    return Sha256( access, digest32 );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackEntryDigest::Md5( const TGupPackReaderPtr& reader, UInt32 entryIndex, UInt8* digest16 )
{GUCEF_TRACE;

    CGupPackEntryIOAccess access( reader, entryIndex );
    return Md5( access, digest16 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
