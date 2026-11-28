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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefCORE_CJobRetryPolicy.h"

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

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

CJobRetryPolicy::CJobRetryPolicy( void )
    : m_maxAttempts( 1 )
    , m_backoffInitialMs( 1000 )
    , m_backoffMaxMs( 60000 )
    , m_jitterPercent( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CJobRetryPolicy::operator==( const CJobRetryPolicy& other ) const
{GUCEF_TRACE;

    return m_maxAttempts == other.m_maxAttempts           &&
           m_backoffInitialMs == other.m_backoffInitialMs &&
           m_backoffMaxMs == other.m_backoffMaxMs         &&
           m_jitterPercent == other.m_jitterPercent;
}

/*-------------------------------------------------------------------------*/

UInt64
CJobRetryPolicy::GetBackoffMs( UInt32 attempt ) const
{GUCEF_TRACE;

    UInt64 backoffMs = m_backoffInitialMs;
    for ( UInt32 a=1; a<attempt && ( 0 == m_backoffMaxMs || backoffMs < m_backoffMaxMs ); ++a )
    {
        // doubling is bounded by the representable range as well, a policy without an upper bound does not wrap around
        if ( backoffMs > GUCEF_UINT64MAX / 2 )
        {
            backoffMs = GUCEF_UINT64MAX;
            break;
        }
        backoffMs *= 2;
    }
    if ( 0 != m_backoffMaxMs && backoffMs > m_backoffMaxMs )
        backoffMs = m_backoffMaxMs;

    const UInt32 jitterPercent = m_jitterPercent > 50 ? 50 : m_jitterPercent;
    if ( jitterPercent > 0 && backoffMs > 0 )
    {
        const UInt64 spread = backoffMs <= GUCEF_UINT64MAX / 100 ? backoffMs * jitterPercent / 100 : backoffMs / 100 * jitterPercent;
        const UInt64 range = 2 * spread > 0xFFFFFFFFULL ? 0xFFFFFFFFULL : 2 * spread;
        const UInt64 offset = (UInt64) CRandom::GetRandomUInt32( 0, (UInt32) range );
        backoffMs = backoffMs - spread + offset;
    }
    return backoffMs;
}

/*-------------------------------------------------------------------------*/

void
CJobRetryPolicy::SetMaxAttempts( UInt32 maxAttempts )
{GUCEF_TRACE;

    m_maxAttempts = maxAttempts;
}

/*-------------------------------------------------------------------------*/

UInt32
CJobRetryPolicy::GetMaxAttempts( void ) const
{GUCEF_TRACE;

    return m_maxAttempts;
}

/*-------------------------------------------------------------------------*/

void
CJobRetryPolicy::SetBackoffInitialMs( UInt64 backoffInitialMs )
{GUCEF_TRACE;

    m_backoffInitialMs = backoffInitialMs;
}

/*-------------------------------------------------------------------------*/

UInt64
CJobRetryPolicy::GetBackoffInitialMs( void ) const
{GUCEF_TRACE;

    return m_backoffInitialMs;
}

/*-------------------------------------------------------------------------*/

void
CJobRetryPolicy::SetBackoffMaxMs( UInt64 backoffMaxMs )
{GUCEF_TRACE;

    m_backoffMaxMs = backoffMaxMs;
}

/*-------------------------------------------------------------------------*/

UInt64
CJobRetryPolicy::GetBackoffMaxMs( void ) const
{GUCEF_TRACE;

    return m_backoffMaxMs;
}

/*-------------------------------------------------------------------------*/

void
CJobRetryPolicy::SetJitterPercent( UInt32 jitterPercent )
{GUCEF_TRACE;

    m_jitterPercent = jitterPercent;
}

/*-------------------------------------------------------------------------*/

UInt32
CJobRetryPolicy::GetJitterPercent( void ) const
{GUCEF_TRACE;

    return m_jitterPercent;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace CORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
