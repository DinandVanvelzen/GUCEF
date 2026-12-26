/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#include "gucefDRN_CDRNByteTokens.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Time that counts at most, which keeps the bytes of it within 64 bits */
static const UInt64 MaxElapsedUs = 1000000000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNByteTokens::CDRNByteTokens( void )
    : m_available( 0 )
    , m_capacity( 0 )
    , m_lastRefill( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CDRNByteTokens::Refill( UInt64 now, UInt32 bytesPerSecond, UInt32 messageBudget, UInt32 sendRateHz )
{GUCEF_TRACE;
    if ( 0 == bytesPerSecond )
        return 0;
    m_capacity = bytesPerSecond / ( sendRateHz > 0 && sendRateHz < 10 ? sendRateHz : 10 );
    if ( m_capacity < messageBudget )
        m_capacity = messageBudget;

    if ( 0 == m_lastRefill )
    {
        m_available = m_capacity;
        m_lastRefill = now;
    }
    else
    if ( now > m_lastRefill )
    {
        // the time of the part of a byte that is left over counts for the next refill
        UInt64 elapsed = now - m_lastRefill;
        if ( elapsed > MaxElapsedUs )
            m_lastRefill = now - MaxElapsedUs;
        UInt64 bytes = (UInt64) bytesPerSecond * ( now - m_lastRefill ) / 1000000;
        m_available += (Int64) bytes;
        m_lastRefill += bytes * 1000000 / bytesPerSecond;
        if ( m_available >= (Int64) m_capacity )
        {
            m_available = m_capacity;
            m_lastRefill = now;
        }
    }
    if ( m_available <= 0 )
        return 0;
    return m_available < (Int64) messageBudget ? messageBudget : (UInt32) m_available;
}

/*-------------------------------------------------------------------------*/

void
CDRNByteTokens::Take( UInt32 bytes )
{GUCEF_TRACE;
    if ( 0 == m_lastRefill )
        return;
    m_available -= (Int64) bytes;
    if ( m_available < -(Int64) m_capacity )
        m_available = -(Int64) m_capacity;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
